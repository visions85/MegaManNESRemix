# usage: python3 -I blocks32.py <this dir> -- Concrete Man's route: distinct 32x32 blocks for each way to fit 14-row rooms in MM6 pages
import sys;sys.path.insert(0,sys.argv[1])
from mm9lib import *
import numpy as np, itertools
s=stage(8);a,b,c=struct.unpack('>3I',s[0][:12])
mt=np.frombuffer(s[0][a:b],'>u2').reshape(-1,4).astype(int);at=np.frombuffer(s[0][b:c],'>u2').astype(int)&~0x200
rooms=np.frombuffer(s[0][c:c+((len(s[0])-c)//448)*448],'>u2').reshape(-1,14,16).astype(int)
m=s[6][4:];st,f,w,h=m[:4];g=np.frombuffer(m[4:4+st*h],np.uint8).reshape(h,st)
key={};uid=np.array([key.setdefault((tuple(mt[i]),at[i]),i) for i in range(len(mt))])
path=[(x,4) for x in range(2,8)]+[(7,3),(7,2)]+[(x,2) for x in range(8,12)]+[(11,3),(11,4),(12,4),(13,4),(13,3)]+[(x,2) for x in range(13,20)]
R_=lambda x,y:uid[rooms[g[y,x]]]
def page(i,shift):
    x,y=path[i];r=R_(x,y);P=np.zeros((16,16),int)
    nb=[path[j] for j in (i-1,i+1) if 0<=j<len(path)]
    if shift:
        P[1:15]=r;P[0]=R_(x,y-1)[13] if (x,y-1) in nb else r[0];P[15]=-1
    else:
        P[0:14]=r;P[14]=R_(x,y+1)[0] if (x,y+1) in nb else r[13];P[15]=-1
    return P
for shift in (1,0):
    S=set();vis=set()
    for i in range(len(path)):
        P=page(i,shift)
        for y in range(0,16,2):
            for x in range(0,16,2): S.add(tuple(P[y:y+2,x:x+2].ravel()))
    print('rooms %s: %d blocks (row 15 counted as "any")'%('one row down' if shift else 'at the top',len(S)))
    Q=set()
    for i in range(len(path)):
        P=page(i,shift);P[15]=P[14]
        for y in range(0,16,2):
            for x in range(0,16,2): Q.add(tuple(P[y:y+2,x:x+2].ravel()))
    print('   with row 15 = row 14:',len(Q),' pages alone:',[len({tuple(page(i,shift)[y:y+2,x:x+2].ravel()) for y in range(0,16,2) for x in range(0,16,2)}) for i in range(len(path))])
print('parts (page a..b inclusive):')
def cnt(shift,a,b):
    Q=set();Z=set()
    for i in range(a,b+1):
        P=page(i,shift);P[15]=P[14];Z|=set(P.ravel())
        for y in range(0,16,2):
            for x in range(0,16,2): Q.add(tuple(P[y:y+2,x:x+2].ravel()))
    return len(Q),len(Z)
for shift in (1,0):
    print('shift',shift,{(a,b):cnt(shift,a,b) for a,b in ((0,13),(0,12),(0,7),(5,23),(11,23),(12,23),(14,23),(15,23),(16,23))})
