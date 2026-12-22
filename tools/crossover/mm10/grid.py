# usage: python3 -I grid.py <this dir> STAGE(hex): the room grid (room numbers; . = filler) of stNN.bin
import sys;sys.path.insert(0,sys.argv[1])
from mm10lib import *
s=stage(int(sys.argv[2],16));g=s[6];g0=struct.unpack('>I',g[:4])[0]
stride,fill,w,h=g[g0],g[g0+1],g[g0+2],g[g0+3]
print('stride',stride,'filler',fill,'w',w,'h',h)
print('    '+''.join('%3d'%x for x in range(w)))
for y in range(h):
    print('%3d '%y+''.join('  .' if g[g0+4+y*stride+x]==fill else '%3d'%g[g0+4+y*stride+x] for x in range(w)))
