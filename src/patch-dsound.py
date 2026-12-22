import struct,sys
d=bytearray(open('dsound.orig.dll','rb').read()); o=open('fir.obj','rb').read()
p=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,p+6)[0]; oh=struct.unpack_from('<H',d,p+20)[0]; IB=struct.unpack_from('<I',d,p+24+28)[0]
sec=[struct.unpack_from('<8sIIII',d,p+24+oh+40*i) for i in range(n)]
def off(va):
    r=va-IB
    for nm,vs,rva,rs,ro in sec:
        if rva<=r<rva+max(vs,rs): return ro+r-rva
FIR=0x682e9e80
if len(sys.argv)<2: print(off(FIR)); sys.exit()
def once(old,new):
    old,new=bytes.fromhex(old),bytes.fromhex(new); assert len(old)==len(new) and d.count(old)==1; i=d.index(old); d[i:i+len(old)]=new
# mix period 27 ms -> 80 ms reserve, whatever latency the device reports
once('8b45c08b55c48945a0050f2700008955a483d200','b8b01e0400'+'31d2'+'8945a0'+'8955a4'+'90'*7)
A,Z=0x682d42e0,0x682d44cd
sz,ptr=struct.unpack_from('<II',o,20+16); code=o[ptr:ptr+sz]
# stub: call $+5; pop eax; add eax,FIR-here; push eax; push ebp; push esi; call fir; add esp,12; jmp Z
stub=b'\xe8\0\0\0\0\x58\x05'+struct.pack('<i',FIR-(A+5))+b'\x50\x55\x56'
fn=A+len(stub)+5+3+5; 
stub+=b'\xe8'+struct.pack('<i',fn-(A+len(stub)+5)); stub+=b'\x83\xc4\x0c'; stub+=b'\xe9'+struct.pack('<i',Z-(A+len(stub)+5))
assert A+len(stub)==fn; blob=stub+code; assert len(blob)<=Z-A,(len(blob),Z-A)
d[off(A):off(Z)]=blob.ljust(Z-A,b'\x90')
# disable load-time address fixups inside the replaced range
rr,rs=struct.unpack_from('<II',d,p+24+96+40); q=off(IB+rr); e=q+rs; k=0
while q<e:
    pg,bs=struct.unpack_from('<II',d,q)
    if not bs: break
    for j in range(q+8,q+bs,2):
        v=struct.unpack_from('<H',d,j)[0]; va=IB+pg+(v&0xfff)
        if v>>12==3 and A-3<=va<Z: assert va>=A and va+4<=Z; struct.pack_into('<H',d,j,0); k+=1
    q+=bs
d[0x40:0x50]=bytes(16); open(sys.argv[1],'wb').write(d); print('patched, fixups removed',k,'size',len(blob),'of',Z-A)
