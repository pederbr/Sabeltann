# Translates x87 functions of SWADCmpr.x32 to C, so they can be recompiled with SSE2.
import re,sys,collections; sys.setrecursionlimit(9999)
B=int(sys.argv[3],16); SZ=int(sys.argv[4],16); FTOL=int(sys.argv[5],16)
asm,out=sys.argv[1:3]
FUN=[(int(a,16),int(b,16)) for a,b in (x.split('-') for x in sys.argv[6:])]
ins=[]
for l in open(asm):
    m=re.match(r'\s*([0-9a-f]+): ((?:[0-9a-f]{2} )+)\s*(.*)',l)
    if m: ins.append((int(m[1],16)-B,re.sub(r'\s*<[^>]*>','',m[3].replace('\t',' ')).strip()))
R32='eax ebx ecx edx esi edi ebp'.split()
starts={a for a,_ in FUN}
def argc(a,z):
    r={int(t.split()[1],16)//4 if ' ' in t else 0 for x,t in ins if a<=x<z and t.startswith('ret')}
    assert len(r)==1; return r.pop()
ARG={}
for a,z in list(FUN):
    try: ARG[a]=argc(a,z)
    except Exception: FUN.remove((a,z)); print('SKIP %x no single ret'%a)
RETF=set(); AT={}
def lift(a,z):
    body=[(x,t) for x,t in ins if a<=x<z]; idx={x:i for i,(x,_) in enumerate(body)}
    slots={}; labels=set(); code={}; state={}
    work=[(0,0,0,None,None)]  # index, esp delta, fpu depth, ebp delta, flags
    def slot(o,ty):
        slots.setdefault((o,ty),0); return 's%s%d_d'%('m' if o<0 else '',abs(o)) if ty=='d' else 's%s%d.%s'%('m' if o<0 else '',abs(o),ty)
    while work:
        i,esp,d,ebp,fl=work.pop()
        while True:
            x,t=body[i]
            if x in state:
                assert state[x][:3]==(esp,d,ebp),(hex(x),state[x],(esp,d,ebp)); 
                if state[x][3]==fl or fl is None: break
                assert state[x][3] is None or code[x] is not None; break
            state[x]=(esp,d,ebp,fl)
            op,_,rest=t.partition(' '); ops=[o.strip() for o in rest.split(',')] if rest else []
            def ea(o):
                m=re.match(r'(?:(byte|word|dword|qword) ptr )?\[(.*)\]$',o); sz=m[1]; e=m[2]
                parts=re.findall(r'([+-]?)\s*([^\s+-]+)',e); 
                k=[p for _,p in parts]
                fr=None
                if k[0]=='ebp' and ebp is not None: fr=ebp
                if k[0]=='esp': fr=esp
                off=0; ex=[]
                for s,p in parts:
                    if p.startswith('0x') or p.isdigit(): off+=(-1 if s=='-' else 1)*int(p,0)
                    elif fr is not None and p in('ebp','esp'): pass
                    else: ex.append(p.replace('*','*'))
                if fr is not None:
                    assert not ex,(hex(x),t); return sz,('slot',fr+off)
                if off>=B: ex.append('IMG'); off-=B
                return sz,('mem','+'.join(ex+[str(off)]) if off>=0 else '+'.join(ex)+str(off))
            def ival(o,w=None):
                if o in R32: return o
                if o=='ax': return '(eax&0xffff)'
                if o[0]=='[' or 'ptr' in o:
                    sz,(k,e)=ea(o); 
                    if k=='slot': assert sz in(None,'dword'),t; return slot(e,'i')
                    return {'dword':'I32','word':'I16','byte':'I8',None:'I32'}[sz]+'(%s)'%e
                v=int(o,0); 
                return '(IMG+%d)'%(v-B) if B<=v<B+SZ else '%du'%(v&0xffffffff)
            def fmem(o):
                sz,(k,e)=ea(o)
                if k=='slot': return slot(e,'d' if sz=='qword' else 'f')
                return ('F64(%s)' if sz=='qword' else 'F32(%s)')%e
            st=lambda o:'f%d'%(d-1-(int(re.search(r'\((\d)\)',o)[1]) if '(' in o else 0))
            top='f%d'%(d-1); c=''; nxt=[i+1]; nd=d; nfl=fl; nesp=esp; nebp=ebp
            SYM={'add':'+','sub':'-','mul':'*','div':'/'}
            m=re.match(r'f(add|mul|sub|div)(r?)(p?)$',op)
            if m:
                s,r,p=SYM[m[1]],m[2],m[3]
                if len(ops)==1: D,Y=top,fmem(ops[0])
                else: D,Y=st(ops[0]),st(ops[1])
                c='%s=%s;'%(D,(Y+s+D) if r else (D+s+Y)); nd-=bool(p)
            elif op in('fld','fild'):
                v='f%d'%d; nd+=1
                c=v+'='+(st(ops[0]) if ops[0].startswith('st') else ('(double)(int)'+ival(ops[0]) if op=='fild' else fmem(ops[0])))+';'
            elif op=='fldz': c='f%d=0;'%d; nd+=1
            elif op=='fxch': Y=st(ops[0]) if ops else 'f%d'%(d-2); c='{double t=%s;%s=%s;%s=t;}'%(top,top,Y,Y)
            elif op=='fabs': c='%s=__builtin_fabs(%s);'%(top,top)
            elif op=='fsqrt': c='%s=_mm_cvtsd_f64(_mm_sqrt_pd(_mm_set1_pd(%s)));'%(top,top)
            elif op=='fld1': c='f%d=1;'%d; nd+=1
            elif op=='fchs': c='%s=-%s;'%(top,top)
            elif op in('fst','fstp'):
                if ops[0].startswith('st'): c='%s=%s;'%(st(ops[0]),top)
                else:
                    D=fmem(ops[0]); c='%s=%s%s;'%(D,'(float)' if ('F32' in D or D.endswith('.f')) else '',top)
                nd-=op=='fstp'
            elif op in('fcom','fcomp'):
                Y=st(ops[0]) if ops[0].startswith('st') else fmem(ops[0]); c='ca=%s;cb=%s;'%(top,Y); nd-=op=='fcomp'
            elif op=='fucompp': c='ca=%s;cb=f%d;'%(top,d-2); nd-=2
            elif op in('fnstsw','wait'): pass
            elif op=='sahf': nfl='f'
            elif op=='push':
                nesp-=4; c='%s=%s;'%(slot(nesp,'i'),ival(ops[0]))
            elif op=='pop':
                c='%s=%s;'%(ops[0],slot(esp,'i')); nesp+=4
                if ops[0]=='ebp' : nebp=None
            elif op=='leave': nesp=ebp+4; c='ebp=%s;'%slot(ebp,'i'); nebp=None
            elif op=='mov' and ops==['ebp','esp']: nebp=esp
            elif op=='mov':
                if ops[1]=='ax': 
                    sz,(k,e)=ea(ops[0]); assert k=='mem'; c='I16(%s)=(unsigned short)eax;'%e
                else: c='%s=%s;'%(ival(ops[0]),ival(ops[1]))
            elif op=='movsx': c='%s=(U)(int)(short)%s;'%(ops[0],ival(ops[1]))
            elif op=='lea':
                sz,(k,e)=ea(ops[1]); assert k=='mem',(hex(x),t); c='%s=%s;'%(ops[0],e)
            elif op=='imul':
                if len(ops)==3: c='%s=%s*%s;'%(ops[0],ival(ops[1]),ival(ops[2]))
                else: c='%s*=%s;'%(ops[0],ival(ops[1]))
            elif op in('add','sub') and ops[0]=='esp': nesp+=int(ops[1],0)*(1 if op=='add' else -1)
            elif op in('add','sub','and','or','xor'):
                D,Y=ival(ops[0]),ival(ops[1])
                if op=='sub': c='ia=%s;ib=%s;%s=ia-ib;'%(D,Y,D)
                else: c='%s=%s%s%s;ia=%s;ib=0;'%(D,D if D!=Y or op!='xor' else '0',{'add':'+','and':'&','or':'|','xor':'^'}[op],Y if D!=Y or op!='xor' else '0',D)
                nfl='i'
            elif op in('shl','sar','shr','neg'):
                D=ival(ops[0]); n=ival(ops[1]) if len(ops)>1 and ops[1]!='cl' else ('(ecx&31)' if len(ops)>1 else '1')
                c={'shl':'%s=%s<<%s;'%(D,D,n),'shr':'%s=%s>>%s;'%(D,D,n),'sar':'%s=(U)((int)%s>>%s);'%(D,D,n),'neg':'%s=0-%s;'%(D,D)}[op]+'ia=%s;ib=0;'%D; nfl='i'
            elif op in('inc','dec'): D=ival(ops[0]); c='%s=%s%s1;ia=%s;ib=0;'%(D,D,'+' if op=='inc' else '-',D); nfl='i'
            elif op=='cmp': c='ia=%s;ib=%s;'%(ival(ops[0]),ival(ops[1])); nfl='i'
            elif op=='test' and ops[0]=='ah': nfl='h'+str(int(ops[1],0))
            elif op=='test': c='ia=%s&%s;ib=0;'%(ival(ops[0]),ival(ops[1])); nfl='i'
            elif op=='call':
                T=int(ops[0],16)-B
                if T==FTOL: c='eax=(U)(int)%s;'%top; nd-=1
                else:
                    assert T in ARG,(hex(x),t); n=ARG[T]
                    c='eax=r_%x(%s);ecx=edx=0xdeadbeef;'%(T,','.join(['ecx']+[slot(esp+4*q,'i') for q in range(n)])); nesp+=4*n
            elif op=='ret': assert d==(a in RETF) and esp==0,(hex(x),d,esp); c='return f0;' if a in RETF else 'return eax;'; nxt=[]
            elif op[0]=='j':
                T=int(ops[0],16)-B; labels.add(T)
                if op=='jmp': c='goto L%x;'%T; nxt=[idx[T]]
                else:
                    if fl and fl[0]=='h':
                        C={('h5','jp'):'!(ca<cb)',('h5','jnp'):'ca<cb',('h65','jne'):'ca<=cb',('h65','je'):'!(ca<=cb)',('h65','jp'):'!(ca<=cb)',('h65','jnp'):'ca<=cb',('h68','jp'):'ca!=cb',('h68','jnp'):'ca==cb',('h1','jne'):'ca<cb',('h1','je'):'!(ca<cb)'}[(fl,op)]
                    elif fl=='f': C={'jae':'ca>=cb','ja':'ca>cb','jb':'ca<cb','jbe':'ca<=cb','je':'ca==cb','jne':'ca!=cb'}[op]
                    else:
                        assert fl=='i',(hex(x),t)
                        q,u=op[1:],'(int)'
                        C={'e':'ia==ib','ne':'ia!=ib','l':'(int)ia<(int)ib','le':'(int)ia<=(int)ib','g':'(int)ia>(int)ib','ge':'(int)ia>=(int)ib','a':'ia>ib','ae':'ia>=ib','b':'ia<ib','be':'ia<=ib'}[q]
                    c='if(%s)goto L%x;'%(C,T); nxt=[i+1,idx[T]]
            else: raise Exception((hex(x),t))
            assert 0<=nd<=8; code[x]=c
            if not nxt: break
            for k in nxt[1:]: work.append((k,nesp,nd,nebp,nfl))
            i,esp,d,ebp,fl=nxt[0],nesp,nd,nebp,nfl
    n=ARG[a]
    # overlapping slots of different type would break the variable model
    o=sorted((k,{'i':4,'f':4,'d':8}[ty],ty) for k,ty in slots)
    for p,q in zip(o,o[1:]):
        if q[0]<p[0]+p[1] and 'd' in(p[2],q[2]): print('OVERLAP',hex(a),p,q)
    args=['s%d_i'%(4+4*q) for q in range(n)]
    if max([k for k,_ in slots]+[0])>=4+4*n: raise Exception('caller-cleaned arguments')
    s='static __forceinline %s b_%x(U ecx%s){\n U eax=0,ebx=0,edx=0,esi=0,edi=0,ebp=0,ia=0,ib=0; double ca=0,cb=0,%s;\n'%('double' if a in RETF else 'U',a,''.join(',U '+q for q in args),','.join('f%d=0'%k for k in range(8)))
    for k,ty in sorted(slots):
        if ty=='d': s+=' double %s=0;\n'%slot(k,ty)
    for k in sorted({k for k,ty in slots if ty!='d'}|{4+4*q for q in range(n)}):
        s+=' union{U i;float f;} %s={%s};\n'%('s%s%d'%('m' if k<0 else '',abs(k)),'s%d_i'%k if 4<=k<4+4*n else '0')
    for x,_ in body:
        if x in labels: s+='L%x:;\n'%x
        if code.get(x): s+=' '+code[x]+'\n'
    s+='}\n'
    p='U ecx'+''.join(',U '+q for q in args); 
    s+='__declspec(noinline) %s __thiscall r_%x(%s){return b_%x(ecx%s);}\n'%('double' if a in RETF else 'U',a,p,a,''.join(','+q for q in args))
    AT[a]=''.join('f' if (4+4*q,'f') in slots and (4+4*q,'i') not in slots else 'p' for q in range(n)) or '-'
    return s
o='''#include <emmintrin.h>
typedef unsigned U; extern char IMGBASE[];
#define IMG ((U)IMGBASE)
#define I32(a) (*(U*)(a))
#define I16(a) (*(unsigned short*)(a))
#define I8(a) (*(unsigned char*)(a))
#define F32(a) (*(float*)(a))
#define F64(a) (*(double*)(a))
int _fltused;
'''
OUT=[];ok=[]
for a,z in FUN:
    for rf in(0,1):
        if rf: RETF.add(a)
        try: OUT.append(lift(a,z)); ok.append(a); break
        except Exception as e:
            if rf: RETF.discard(a); print('SKIP %x'%a,type(e).__name__,str(e)[:110])
for a in ok: o+='%s __thiscall r_%x(U%s);\n'%('double' if a in RETF else 'U',a,',U'*ARG[a])
o+=''.join(OUT)+''.join('/*F %x %d %d %s*/\n'%(a,ARG[a],a in RETF,AT[a]) for a in ok)
open(out,'w').write(o)
