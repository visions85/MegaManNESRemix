# usage: python3 -I motions.py SET [SET ...] -- MM10 sprite sets' motions: per motion its steps (frame:ticks), then loop / stop
import sys,os,struct;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import sets as S
for s in [int(a,16) for a in sys.argv[1:]]:
    d=S.D[s];lo,mo=struct.unpack('>II',d[:8]);M=d[4+mo:]
    n=struct.unpack('>H',M[:2])[0]//2
    print('set %x: %d motions'%(s,n))
    for i in range(n):
        off=struct.unpack('>H',M[2*i:2*i+2])[0];st=[]
        while off+2<=len(M):
            f,t=M[off],M[off+1];off+=2
            if f==0 and t in (0xfe,0xff): st.append('loop' if t==0xfe else 'stop');break
            st.append('%d:%d'%(f,t))
        print('  m%d'%i,' '.join(st))
