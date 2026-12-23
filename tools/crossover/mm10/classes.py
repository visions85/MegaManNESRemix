# usage: python3 -I classes.py <this dir> [CLASS INDEX] -- MM10's object class tables (spawn switch $800952A4; an id's 2nd and 3rd bytes):
# each record's first words (init, run, end, base, ...); with CLASS INDEX (hex) that record's 24 words
import sys;sys.path.insert(0,sys.argv[1])
from mm10lib import *
TAB={}
cases=[u32(0x802f0374+4*i) for i in range(9)]
for c,a in enumerate(cases):
    hi={}
    for i in range(60):
        w=u32(a+4*i);op=w>>26;rd=w>>21&31;ra=w>>16&31;im=w&0xffff;s=im-65536 if im&32768 else im
        if op==15:hi[rd]=im<<16
        elif op==14 and ra in hi and rd==ra and c not in TAB:TAB[c]=hi[ra]+s
        elif op==18 and i and not w&1:break
if len(sys.argv)>3:
    c,i=int(sys.argv[2],16),int(sys.argv[3],16);r=u32(TAB[c]+4*i)
    print('%08x:'%r,' '.join('%08x'%u32(r+4*k) for k in range(24)))
else:
    for c,t in sorted(TAB.items()):
        print('class %d table %08x'%(c,t))
        for i in range(64):
            r=u32(t+4*i)
            if not 0x802d0000<=r<0x80690000:break
            try:print('  %d.%02x %08x  '%(c,i,r),' '.join('%08x'%u32(r+4*k) for k in range(5)))
            except Exception:break
