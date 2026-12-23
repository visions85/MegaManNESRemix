# usage: python3 -I room.py <this dir> STAGE(hex) X Y [X Y ...]: a room's 16 x 14 cells: block number, and its collision attribute
import sys;sys.path.insert(0,sys.argv[1])
from mm10lib import *
st=stage(int(sys.argv[2],16));s0=st[0];b,a,r=struct.unpack('>3I',s0[:12]);g=st[6];g0=struct.unpack('>I',g[:4])[0]
for X,Y in zip(sys.argv[3::2],sys.argv[4::2]):
    X,Y=int(X),int(Y);n=g[g0+4+Y*g[g0]+X];print('room (%d,%d) = %d'%(X,Y,n))
    for y in range(14):
        row=struct.unpack('>16H',s0[r+n*448+y*32:r+n*448+y*32+32])
        print('%2d '%y+' '.join('%3x'%v for v in row)+'   '+' '.join('%4x'%struct.unpack('>H',s0[a+2*v:a+2*v+2])[0] if 1 else '' for v in row))
