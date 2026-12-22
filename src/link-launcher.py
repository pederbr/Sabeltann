import struct,sys
o=open(sys.argv[1],'rb').read(); g=open(sys.argv[2],'rb').read()
IB=0x400000
ns,_,sp,nsy,_,_=struct.unpack_from('<HIIIHH',o,2)
st=sp+18*nsy
def name(b): 
    if b[:4]==b'\0'*4: q=st+struct.unpack('<I',b[4:])[0]; return o[q:o.index(b'\0',q)].decode()
    return b.rstrip(b'\0').decode()
img=bytearray(); rva=0x1000; base={}; secs=[]
for i in range(ns):
    h=20+40*i; nm=name(o[h:h+8]) if o[h:h+1]!=b'/' else '/' ; sz,ptr,rp,_,nr,_,ch=struct.unpack_from('<IIIIHHI',o,h+16)
    if ch&0x200 or ch&0x800 or nm.startswith('.debug') or nm.startswith('.llvm'): continue
    while len(img)%16: img.append(0)
    base[i+1]=len(img); secs.append((i+1,rp,nr)); img+= bytes(sz) if ch&0x80 else o[ptr:ptr+sz]
sy=[];i=0
while i<nsy:
    q=sp+18*i; v,sec,ty,cl,na=struct.unpack_from('<IhHBB',o,q+8); s=(name(o[q:q+8]),v,sec); sy.append(s); sy+=[None]*na; i+=1+na
imps={}
K={'MessageBoxA':'USER32.dll'}
und=sorted({s[0] for s in sy if s and s[2]==0}); print(und)
for u in und:
    assert u.startswith('__imp__'),u
    f=u[7:].split('@')[0]; imps.setdefault(K.get(f,'KERNEL32.dll'),[]).append((u,f))
while len(img)%16: img.append(0)
iat={}; imprva=rva+len(img); dsz=20*(len(imps)+1); desc=bytearray(dsz); tail=bytearray(); tb=imprva+dsz
for k,(d,fs) in enumerate(imps.items()):
    t=len(tail); tail+=bytes(4*(len(fs)+1))
    for j,(u,f) in enumerate(fs):
        if len(tail)%2: tail.append(0)
        struct.pack_into('<I',tail,t+4*j,tb+len(tail)); iat[u]=tb+t+4*j; tail+=b'\0\0'+f.encode()+b'\0'
    nmr=tb+len(tail); tail+=d.encode()+b'\0'
    while len(tail)%4: tail.append(0)
    struct.pack_into('<5I',desc,20*k,0,0,0,nmr,tb+t)
def addr(s): return iat[s[0]] if s[2]==0 else rva+base[s[2]]+s[1]
for sn,rp,nr in secs:
    for r in range(nr):
        va,si,ty=struct.unpack_from('<IIH',o,rp+10*r); at=base[sn]+va; a=struct.unpack_from('<I',img,at)[0]; t=addr(sy[si])
        v={6:lambda:IB+t+a,20:lambda:t+a-(rva+at+4)}[ty](); struct.pack_into('<I',img,at,v&0xffffffff)
entry=[addr(s) for s in sy if s and s[0].startswith('_start')][0]
img+=desc+tail; vs=len(img); raw=(vs+0xfff)&~0xfff; img+=bytes(raw-vs)
opt=struct.pack('<HBBIIIIII',0x10b,6,0,raw,0,0,entry,rva,rva)+struct.pack('<IIIHHHHHHIIIIHHIIIIII',IB,4096,4096,4,0,0,0,4,0,0,rva+raw,4096,0,2,0,0x100000,4096,0x100000,4096,0,16)
dd=[(0,0)]*16; dd[1]=(imprva,dsz); opt+=b''.join(struct.pack('<II',*x) for x in dd)
pe=b'PE\0\0'+struct.pack('<HHIIIHH',0x14c,1,0,0,0,len(opt),0x103)+opt+b'.text\0\0\0'+struct.pack('<IIIIIIHHI',vs,rva,raw,4096,0,0,0,0,0xE0000060)
dos=bytearray(64); dos[:2]=b'MZ'; struct.pack_into('<I',dos,60,64)
f=(bytes(dos)+pe).ljust(4096,b'\0')+bytes(img); assert len(f)<=0x14000
END=0xd6b1b; mv=g[0x14000:END]; assert mv[:4]==b'10JP' and mv[-4:]==struct.pack('<I',0x14000)
open(sys.argv[3],'wb').write(f.ljust(0x14000,b'\0')+mv)
