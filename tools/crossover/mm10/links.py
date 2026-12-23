# links.py STAGE(1-5)...: puts Mega Man at the exit of every room change of the route and holds that way; prints where he got to
import re,sys,os,struct,subprocess
from concurrent.futures import ThreadPoolExecutor
W='/home/david/code/mega-mega-man/MegaManNESRemix-mm10/'
sys.path.insert(0,W+'tools/crossover/mm10'); os.environ.setdefault('MM10_FILES','/home/david/code/mega-mega-man/mm10-files')
sys.dont_write_bytecode=True
from mm10lib import stage
src=open(W+'src/mm6_crossover9.c').read()
PLAY=2850
def route(n):
    i=src.index('[MM10 + %d] = {0x'%(7+n)); t=src[i:]; t=t[:t.index('/*') if '/*' in t else None]
    t=re.split(r'\n    \[MM10|\n};',t)[0]
    m=re.search(r'u, (\d+), (-?\d+), ',t); pages=int(m[1]); door=int(m[2])
    groups=re.findall(r'\{((?:\{\d+, \d+\},?\s*)+)\}',t)
    at=[tuple(map(int,x)) for x in re.findall(r'\{(\d+), (\d+)\}',groups[0])][:pages]
    link=[tuple(map(int,x)) for x in re.findall(r'\{(\d+), (\d+)\}',groups[1])] if len(groups)>1 else []
    gates=[int(x) for x in re.findall(r'1ull << (\d+)',t)]
    loose=re.search(r'\.loose = (\d+)',t)
    return pages,door,at,link,gates,int(loose[1]) if loose else 0
def cells(st,at):
    s0=st[0];b,a,r=struct.unpack('>3I',s0[:12]);g=st[6];g0=struct.unpack('>I',g[:4])[0]
    out=[]
    for X,Y in at:
        n=g[g0+4+Y*g[g0]+X]; rows=[]
        for y in range(14):
            row=struct.unpack('>16H',s0[r+n*448+y*32:r+n*448+y*32+32]); rows.append([(v,struct.unpack('>H',s0[a+2*v:a+2*v+2])[0]) for v in row])
        out.append(rows)
    return out
def shut(v): return 0x10<=v<=0x3b or 0x50<=v<=0x57 or 0xc0<=v<=0xc7 or 0x3c<=v<=0x3f or 0x170<=v<=0x177 or 0xb0<=v<=0xbb
def spike(c): return c[1]&0xf00==0x800
def free(c,edge=False): return c[1]&0x7fff in(0,2,3) or (edge and shut(c[0]))
def plan(n):
    pages,door,at,link,gates,loose=route(n); C=cells(stage(8+n),at); jobs=[]
    sec=[0]
    for p in range(1,pages): sec.append(sec[-1]+(at[p][1]!=at[p-1][1] or at[p][0]!=at[p-1][0]+1 or p-1 in gates or (door>=0 and p-1>=door) or (loose and p>=loose)))
    ways=list(link)
    for l in range(pages-1):
        if sec[l+1]!=sec[l] and not any(a==l or b==l+1 for a,b in link) and not(loose and l+1>=loose): ways.append((l,l+1))
    for a,b in sorted(ways):
        dx,dy=at[b][0]-at[a][0],at[b][1]-at[a][1]; A,B=C[a],C[b]; spot=None
        if dx: 
            d='RIGHT'
            for y in range(12,0,-1):
                if all(free(A[y-k][x],x==15) for k in(0,1) for x in(12,13,14,15)) and not free(A[y+1][13]) and all(free(B[y-k][x],x==0) for k in(0,1) for x in(0,1)): spot=(13*16+8,y);break
        elif dy>0:
            d='DOWN'
            for x in sorted(range(1,15),key=lambda x:abs(x-7)):
                if free(A[13][x],1) and free(B[0][x],1) and free(B[1][x]) and free(A[12][x],1):
                    y=11
                    while y>2 and not(free(A[y][x]) and free(A[y-1][x])): y-=1
                    if all(free(A[k][x],k>10) for k in range(y,14)): spot=(x*16+8,y);break
        else:
            d='UP'
            for x in range(16):
                if A[0][x][1] in(2,3) and A[1][x][1] in(2,3): spot=(x*16+8,2 if A[2][x][1]==2 else 1);break
        jobs.append((n,a,b,d,spot))
    # where the beam sets him down: floor in the room, else the nearest room before it that has some
    way={(j[1],j[2]):j for j in jobs}; out=[]
    def floor(A):                                         # some places, the beam's own first (0:0)
        r=[]
        for x in sorted(range(1,15),key=lambda x:abs(x-7.5)):
            for y in range(12,1,-1):
                if A[y+1][x][1]==1 and free(A[y][x]) and free(A[y-1][x]) and not any(spike(A[y-k][x+e]) for k in(0,1) for e in(-1,1)): r.append((x*16+8,y*16+6)); break
        return [(0,0)]+r[::max(1,len(r)//4)][:4] if r else []
    for j in jobs:
        a,s,seen=j[1],j,set()
        while s and s[4] and not floor(C[a]) and a not in seen:
            seen.add(a); s=next((w for w in way.values() if w[2]==a),None); a=s[1] if s else a
        out.append(j[:4]+((s or j)[4],a,floor(C[a])))
    return out
HEAD=open(os.path.expanduser('~/mm10-remix-test/ag/tools/head.route')).read()
def run(j):
    r=(j,'NO SPOT','')
    for land in j[6]:
        r=run1(j[:6]+(land,))
        if r[1]!='FAIL': break
    return (j,)+r[1:]
def run1(j):
    n,a,b,d,spot,at,land=j
    if not spot: return j,'NO SPOT',''
    tag='lk/%d-%d-%d-%d'%(n,a,b,land[0]); os.makedirs('lk',exist_ok=True)
    ev=HEAD+'2450 POKE 04CB EE\n%d HOLD 03E5 1B\n%d POKE 0486 %02X\n%d POKE 04CB %02X\n%d POKE 57 %02X\n%d POKE 56 00\n%d %s\n'%(PLAY-30,PLAY,spot[0],PLAY,(spot[1]+1)*16+4,PLAY,at,PLAY,PLAY+2,d if d!='DOWN' else '-')
    if d=='DOWN': ev+=''.join('%d %s\n'%(PLAY+20+i*10,k) for i,k in enumerate(['DOWN','-']*8))
    open(tag+'.route','w').write(ev)
    env=dict(os.environ,MM6_QA_BEAM='%d:%d'%land)
    R='/mnt/games/MiSTer/games/NES/1 US - G-Q';M='/home/david/code/mega-mega-man/'
    env.update(MM6_POS_LOG='1',MM6_SELECT_PAGE='6')
    o=subprocess.run(['timeout','200',W+'build/MegaManNESRemix',R+'/Mega Man 6 (USA).nes','--mm-rom-dir',R,'--mm9-dir',M+'mm9-files/game','--mm10-dir',M+'mm10-files/game','--headless','--input',tag+'.route','--mm2-stage','wily10-%d'%n,'--mm2-checkpoint','2410:%d'%at,'--frames',os.environ.get('F','3110'),'--screenshot',tag+'.png'],env=env,capture_output=True,text=True,errors='replace')
    seq=[];last=''
    for l in o.stderr.splitlines():
        m=re.match(r'\[pos\] (\d+) (\w+):(\w+) (\w+):(\w+) hp (\w+) pose (\w+)',l)
        if m and int(m[1])>=PLAY-20:
            p=int(m[2],16)
            if not seq or seq[-1]!=p: seq.append(p)
            last=l[6:55]
    return j,'ok' if b in seq else 'FAIL',str(seq)+' '+last
if __name__=='__main__':
    if sys.argv[1]=='-r':                                 # -r FILES: only the links that did not pass in those outputs
        bad={tuple(map(int,re.match(r'W(\d+) +(\d+)-> *(\d+)',l).groups())) for f in sys.argv[2:] for l in open(f) if ' ok ' not in l and l[0]=='W'}
        jobs=[j for n in sorted({b[0] for b in bad}) for j in plan(n) if j[:3] in bad]
    else: jobs=[j for n in sys.argv[1:] for j in plan(int(n))]
    with ThreadPoolExecutor(12) as ex:
        for j,r,s in ex.map(run,jobs): print('W%d %2d->%2d %-5s from %2d at %-10s %s %s'%(*j[:4],j[5],j[4],r,s))
