import struct
import os
R=os.environ.get('MM10_FILES','../mm10-files').rstrip('/')+'/'   # the unpacked game: mm10-game.dol, game/, maps/
dol=open(R+'mm10-game.dol','rb').read()
_o=struct.unpack('>18I',dol[0:72]);_a=struct.unpack('>18I',dol[72:144]);_s=struct.unpack('>18I',dol[144:216])
def off(a):
    for o,b,s in zip(_o,_a,_s):
        if s and b<=a<b+s:return o+a-b
    return None
def u32(a):return struct.unpack('>I',dol[off(a):off(a)+4])[0]
def mem(a,n):return dol[off(a):off(a)+n]
def arc(path):
    d=open(path,'rb').read();n=struct.unpack('>I',d[:4])[0]
    o=[x>>1 for x in struct.unpack('>%dI'%(n+1),d[4:8+4*n])]
    return [d[o[i]:o[i+1]] for i in range(n)]
def stage(i):return arc(R+'game/02_0000000d/st%02x.bin'%i)
