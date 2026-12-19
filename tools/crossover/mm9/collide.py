# usage: python3 -I collide.py <this dir> STAGE(hex) OUT.png  -- map with collision codes tinted, per-code counts, page palettes, NES colours
import sys;sys.path.insert(0,sys.argv[1])
from mm9lib import *
import numpy as np, collections
from PIL import Image
si=int(sys.argv[2],16);s=stage(si);a,b,c=struct.unpack('>3I',s[0][:12])
mt=np.frombuffer(s[0][a:b],'>u2').reshape(-1,4).astype(int);at=np.frombuffer(s[0][b:c],'>u2').astype(int);n=(len(s[0])-c)//448
rooms=np.frombuffer(s[0][c:c+n*448],'>u2').reshape(n,14,16).astype(int)
m=s[6][struct.unpack('>I',s[6][:4])[0]:];st,f,w,h=m[:4];grid=np.frombuffer(m[4:4+st*h],np.uint8).reshape(h,st)[:,:w]
print('filler room',f)
for r in grid: print(' '.join('..' if v==f else '%02x'%v for v in r))
img=np.array(Image.open(R+'maps/st%02x.png'%si)).astype(int)
col={1:(90,90,255),2:(0,255,0),3:(255,255,0),0x801:(255,0,0),0x200:(255,0,255),0x201:(0,255,255),0x1001:(255,128,0)}
cnt=collections.Counter()
for y in range(h):
    for x in range(w):
        if grid[y,x]==f: img[y*224:y*224+224,x*256:x*256+256]=40; continue
        r=rooms[grid[y,x]]
        for j in range(14):
            for i in range(16):
                v=at[r[j,i]];cnt[hex(v)]+=1
                if v: Y=y*224+j*16;X=x*256+i*16;img[Y:Y+16,X:X+16]=(img[Y:Y+16,X:X+16]+np.array(col.get(v,(255,255,255))))//2
        P=sorted({v&15 for k in set(r.ravel()) for v in mt[k] if v>>6}); print((x,y),'room %02x'%grid[y,x],'pals',P,end='; ')
print();print(cnt)
tl=struct.unpack('>H',s[1][4:6])[0]*8;bp=s[1][20+tl:]
for k in range(len(bp)//32): print('pal',k,[hex(v) for v in struct.unpack('>4H',bp[k*32:k*32+8])])
Image.fromarray(img.astype(np.uint8)).save(sys.argv[3])
