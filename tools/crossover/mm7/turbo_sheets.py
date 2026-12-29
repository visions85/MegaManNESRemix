#!/usr/bin/env python3
"""turbo_sheets.py IMAGE-DIR: image/twheel_3.bmp, twheel_a_3.bmp and twheel_b_3.bmp from Rockman 7 FC's twheel, twheel_a, twheel_b and twheel_part: the robot on its tyres in one
picture, as the demake draws it ($478D3C): cells of 32 x 80, in rows with 3, 2 and 1 tyres (the part's middle picture, 14 px apart), its pictures 0-2.
firebar_i.bmp: the lower half (ice) of firebar."""
import struct,sys
D=sys.argv[1].rstrip('/')+'/'
def rd(n):
    d=open(D+n+'.bmp','rb').read(); at=struct.unpack_from('<I',d,10)[0]; w,h=struct.unpack_from('<ii',d,18); p=(w+3)&~3
    return w,h,[bytearray(d[at+(h-1-y)*p:at+(h-1-y)*p+w]) for y in range(h)],d[:at]
_,_,part,_=rd('twheel_part')
def wr(n,out,head):
    W,H=len(out[0]),len(out); hd=bytearray(head)
    struct.pack_into('<I',hd,2,len(hd)+W*H); struct.pack_into('<ii',hd,18,W,H); struct.pack_into('<I',hd,34,W*H)
    open(D+n+'.bmp','wb').write(bytes(hd)+b''.join(bytes(r) for r in reversed(out)))
_,_,fire,head=rd('firebar'); wr('firebar_i',fire[64:],head)
for n in ('twheel','twheel_a','twheel_b'):
    w,h,px,head=rd(n); W,H=96,240; out=[bytearray([255])*W for _ in range(H)]
    for r in range(3):
        for c in range(3):
            for y in range(32): out[r*80+y][c*32:c*32+32]=px[y][c*32:c*32+32]
            for k in range(3-r):
                for y in range(16):
                    for x in range(32):
                        v=part[y][32+x]
                        if v!=255: out[r*80+24+14*k+y][c*32+x]=v
    wr(n+'_3',out,head)
