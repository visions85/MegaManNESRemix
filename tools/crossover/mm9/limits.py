# usage: python3 -I limits.py <this dir>   -- MM9 stages against NES background limits
import sys;sys.path.insert(0,sys.argv[1])
from mm9lib import *
import numpy as np
N='- Magma Hornet Galaxy Tornado Jewel Splash Plug Concrete Wily1 Wily2 Wily3 Wily4'.split()
for si in range(1,13):
    s=stage(si);a,b,c=struct.unpack('>3I',s[0][:12])
    mt=np.frombuffer(s[0][a:b],'>u2').reshape(-1,4).astype(int);n=(len(s[0])-c)//448
    at=np.frombuffer(s[0][b:c],'>u2').astype(int)
    R=np.frombuffer(s[0][c:c+n*448],'>u2').reshape(n,14,16).astype(int)
    m=s[6][struct.unpack('>I',s[6][:4])[0]:];st,_,w,h=m[:4]
    used=sorted(set(np.frombuffer(m[4:4+st*h],np.uint8).reshape(h,st)[:,:w].ravel().tolist()))
    t=(int.from_bytes(s[1][4:6],'big')*8)//32; g=np.frombuffer(s[1][20:20+t*32],np.uint8);px=np.stack([g>>4,g&15],1).reshape(-1,64)
    cells=sorted(set(R[used].ravel().tolist()))
    blank=[not px[i].any() for i in range(t)]
    def pals(k): return {v&15 for v in mt[k] if not blank[v>>6]}
    mixed=[k for k in cells if len(pals(k))>1]
    gfx={(v>>6,v>>4&3) for k in cells for v in mt[k]}
    rp=[len(set().union(*[pals(k) for k in set(R[r].ravel().tolist())])) for r in used]
    over=sum(x>4 for x in rp)
    print(f'{N[si]:9} rooms {len(used):2} blocks {len(cells):3} tiles(with flips) {len(gfx):3} mixed-palette blocks {len(mixed):2} max palettes/room {max(rp)} rooms>4 {over} tiles with >4 colours {sum(px[i].max()>3 for i in range(t))} attrs {sorted({hex(at[k]) for k in cells})}')
