# usage: python3 -I render.py <this dir> OUT_DIR -- every stage as a picture (stNN.png)
import sys;sys.path.insert(0,sys.argv[1])
from mm9lib import *
import numpy as np, collections
from PIL import Image
def rgb(v):
    return ((v>>11)*255//31,(v>>6&31)*255//31,(v>>1&31)*255//31)   # RGB 5-5-5, then a 0 bit
for si in range(1,13):
    s=stage(si)
    a,b,c=struct.unpack('>3I',s[0][:12])
    mt=np.frombuffer(s[0][a:b],'>u2').reshape(-1,4); at=np.frombuffer(s[0][b:c],'>u2')
    n=(len(s[0])-c)//448; rooms=np.frombuffer(s[0][c:c+n*448],'>u2').reshape(n,14,16)
    g=s[1]; gh=struct.unpack('>5I',g[:20]); tl=(gh[1]>>16)*8; raw=np.frombuffer(g[20:20+tl],np.uint8); bp=g[20+tl:20+tl+(gh[4]>>16)]
    px=np.stack([raw&15,raw>>4],1).reshape(-1,8,8)
    p=s[2]; eo=struct.unpack('>I',p[4:8])[0]; e=p[eo:]; cnt=struct.unpack('>I',e[:4])[0]
    rec=[struct.unpack('>2I',e[4+8*i:12+8*i]) for i in range(cnt+1)]
    pal={}
    for i in range(cnt):
        x=e[rec[i][1]:rec[i+1][1]]; pal[rec[i][0]]=[struct.unpack('>H',x[k:k+2])[0] for k in range(0,len(x)//2*2,2)]
    m=s[6][struct.unpack('>I',s[6][:4])[0]:]; stride,_,w,h=m[:4]; grid=np.frombuffer(m[4:4+stride*h],np.uint8).reshape(h,stride)[:,:w]
    idx=mt>>6; low=mt&63
    print(f'st{si:02x} tiles {len(px)} hdr {[hex(v) for v in gh]} maxidx {idx.max()} low {dict(collections.Counter(low.ravel().tolist()))} maxpx {px.max()} pals { {k:len(v) for k,v in pal.items()} } npal-sets {struct.unpack(">I",p[:4])[0]} map {w}x{h} stride {stride} used rooms {len(set(grid.ravel()))} attrs {[hex(v) for v in sorted(set(at.tolist()))]}')
    P=np.zeros((16,16,3),np.uint8)
    for k,v in pal.items():
        for j,x in enumerate(v[:16]): P[k,j]=rgb(x) if j else 0
    P[:]=0
    for k in range(len(bp)//32):
        for j in range(1,16): P[k,j]=rgb(struct.unpack('>H',bp[k*32+2*j:k*32+2*j+2])[0])
    assert tl+(gh[4]>>16)+20==len(g) and idx.max()<len(px)
    sp=P[1:,4:].any(); print('  colours past index 3:',bool(sp),'max px',px.max())
    cell=np.zeros((len(mt),16,16,3),np.uint8)
    for i in range(len(mt)):
        for q in range(4):
            v=int(mt[i,q]); t=v>>6
            if t>=len(px): im=np.full((8,8),0)
            else: im=px[t]
            if v&16: im=im[:,::-1]
            if v&32: im=im[::-1]
            cell[i,(q>>1)*8:(q>>1)*8+8,(q&1)*8:(q&1)*8+8]=P[v&15][im]
    out=np.zeros((h*224,w*256,3),np.uint8)
    for y in range(h):
        for x in range(w):
            r=grid[y,x]
            if r<n: out[y*224:y*224+224,x*256:x*256+256]=cell[rooms[r]].transpose(0,2,1,3,4).reshape(224,256,3)
    Image.fromarray(out).save(f'{sys.argv[2]}/st{si:02x}.png')
