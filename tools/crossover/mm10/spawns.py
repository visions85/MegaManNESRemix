# usage: python3 -I spawns.py <this dir> STAGE(hex) -- wsc_nrm.bin: types (id, flags) then spawns (x, y, type) of a stage
import sys;sys.path.insert(0,sys.argv[1])
from mm10lib import *
a=arc(R+'game/02_0000000d/wsc_nrm.bin');d=a[int(sys.argv[2],16)]
h=struct.unpack('>4I',d[:16]);n=h[0]
ty=[struct.unpack('>IIi',d[16+i*12:28+i*12]) for i in range((h[1]-16)//12)]
print(len(ty),'types')
q=struct.unpack('>I',d[12:16])[0]
names=[d[o:d.index(b'\0',o)].decode() for o in (struct.unpack('>I',d[x:x+4])[0] for x in range(q,len(d)-7,8) if x<struct.unpack('>I',d[q:q+4])[0]) if o]
p=h[1]
while p+8<=h[2]:
    w=struct.unpack('>HHHH',d[p:p+8]);p+=8
    k=w[3];t=ty[k] if k<len(ty) else None
    print('%04x %04x %04x %04x  px(%5d,%5d) page(%d,%d)+(%d,%d) type %d %s'%(*w,w[1],w[2],w[1]>>8,w[2]//224,w[1]&255,w[2]%224,k,('%08x '%t[0]+(names[k] if k<len(names) else '')) if t else '-'))
