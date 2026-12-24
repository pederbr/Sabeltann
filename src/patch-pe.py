# Adds the recompiled functions to SWADCmpr.x32 as a new section and redirects the originals to them.
import struct,sys
src,obj,dst=sys.argv[1:4]; SKIN=len(sys.argv)>4
f=bytearray(open(src,'rb').read()); o=open(obj,'rb').read(); u=struct.unpack_from
pe=u('<I',f,0x3c)[0]; ns=u('<H',f,pe+6)[0]; opt=pe+24; sh=opt+u('<H',f,pe+20)[0]
base,sa,fa=u('<III',f,opt+28); secs=[u('<8sIIII',f,sh+40*i) for i in range(ns)]
assert sh+40*(ns+2)<=min(s[4] for s in secs)
al=lambda v,a:(v+a-1)//a*a
def off(r):
    for n,vs,va,rs,ro in secs:
        if va<=r<va+max(vs,rs): return r-va+ro
# object
on=u('<H',o,2)[0]; symo,nsym=u('<II',o,8); strt=symo+18*nsym
def nm(b): return b.rstrip(b'\0').decode() if b[:4]!=b'\0\0\0\0' else o[strt+u('<I',b,4)[0]:].split(b'\0')[0].decode()
S=[u('<8sIIIIIIHHI',o,20+40*i) for i in range(on)]
rva=al(max(s[2]+s[1] for s in secs),sa); blob=bytearray(); at={}
for i,s in enumerate(S):
    n=s[0].rstrip(b'\0')
    if n.startswith((b'.text',b'.rdata',b'.data')) and s[3]: blob+=bytes(-len(blob)%16); at[i+1]=len(blob); blob+=o[s[4]:s[4]+s[3]]
sym={};i=0
while i<nsym:
    b,v,sec,ty,cl,aux=u('<8sIhHBB',o,symo+18*i); sym[i]=(nm(b),v,sec); i+=1+aux
new=[]
for i,p in at.items():
    s=S[i-1]
    for k in range(s[7]):
        r,si,ty=u('<IIH',o,s[5]+10*k); n,v,sec=sym[si]; w=p+r; add=u('<I',blob,w)[0]
        t=0 if n=='_IMGBASE' else at[sec]+v+rva
        if ty==6: struct.pack_into('<I',blob,w,(add+t+base)&0xffffffff); new.append(rva+w)
        elif ty==20: struct.pack_into('<I',blob,w,(add+t-(rva+w+4))&0xffffffff)
        else: raise Exception(ty)
# old relocations
rr,rs=u('<II',f,opt+96+40); p=off(rr); e=p+rs; rel=[]
while p<e:
    pg,sz=u('<II',f,p)
    if not sz: break
    for k in range((sz-8)//2):
        w=u('<H',f,p+8+2*k)[0]
        if w>>12==3: rel.append(pg+(w&0xfff))
    p+=sz
dead=[]
if len(sys.argv)>4:  # 3D component: blank the replaced code, so the file packs smaller
    for w in sys.argv[4:]:
        a,z=(int(q,16) for q in w.split('-')); dead.append((a,z)); f[off(a):off(z)]=b'\xcc'*(z-a)
    a,z=0x6e60a,0x6e8af; dead.append((a,z)); f[off(a):off(z)]=b'\xcc'*(z-a)
    fn=[at[sec]+v+rva for n,v,sec in sym.values() if n=='_skin@24'][0]
    # push limit, out, bones, count, vertex, stream; call skin; jmp to end of loop
    c=bytes.fromhex('ff75d4 ff75e0 8b55d0 ff7254 51 50 57'.replace(' ','')); c+=b'\xe8'+struct.pack('<i',fn-(a+len(c)+5)); c+=b'\xe9'+struct.pack('<i',z-(a+len(c)+5))
    f[off(a):off(a)+len(c)]=c
    rel=[r for r in rel if not any(a-4<r<z for a,z in dead)]; f[off(rr):off(rr)+rs]=bytes(rs)
ent={int(n[3:],16):at[sec]+v+rva for n,v,sec in sym.values() if n.startswith('_r_')}
for a,t in ent.items():
    assert not [r for r in rel if a-4<r<a+5]
    f[off(a):off(a)+5]=b'\xe9'+struct.pack('<i',t-a-5)
pages={}
for r in sorted(rel+new): pages.setdefault(r&~0xfff,[]).append(0x3000|r&0xfff)
rb=b''
for pg,l in sorted(pages.items()):
    if len(l)%2: l.append(0)
    rb+=struct.pack('<II',pg,8+2*len(l))+struct.pack('<%dH'%len(l),*l)
rva2=al(rva+len(blob),sa)
for i,(n,v,d,ch) in enumerate([(b'.sse2',rva,bytes(blob),0x60000020),(b'.reloc2',rva2,rb,0x42000040)]):
    f+=bytes(-len(f)%fa); ro=len(f); d2=d+bytes(-len(d)%fa); f+=d2
    struct.pack_into('<8sIIIIIIHHI',f,sh+40*(ns+i),n,len(d),v,len(d2),ro,0,0,0,0,ch)
struct.pack_into('<H',f,pe+6,ns+2); struct.pack_into('<I',f,opt+56,al(rva2+len(rb),sa))
struct.pack_into('<II',f,opt+96+40,rva2,len(rb)); struct.pack_into('<I',f,opt+64,0)
open(dst,'wb').write(f); print('ok',{hex(k):hex(v) for k,v in ent.items()},len(f))
