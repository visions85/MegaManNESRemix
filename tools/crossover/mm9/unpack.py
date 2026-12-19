import sys,struct,os,hashlib,glob
P=sys.argv[1]
def lz11(d):
    assert d[0]==0x11
    n=int.from_bytes(d[1:4],'little');p=4
    if n==0: n=int.from_bytes(d[4:8],'little');p=8
    o=bytearray()
    while len(o)<n:
        f=d[p];p+=1
        for b in range(8):
            if len(o)>=n:break
            if f&(0x80>>b):
                t=d[p]>>4
                if t==0: l=((d[p]&15)<<4|d[p+1]>>4)+0x11; q=(d[p+1]&15)<<8|d[p+2]; p+=3
                elif t==1: l=((d[p]&15)<<12|d[p+1]<<4|d[p+2]>>4)+0x111; q=(d[p+2]&15)<<8|d[p+3]; p+=4
                else: l=t+1; q=(d[p]&15)<<8|d[p+1]; p+=2
                for _ in range(l): o.append(o[-q-1])
            else: o.append(d[p]);p+=1
    return bytes(o[:n])
def u8(d,out):
    r=struct.unpack('>I',d[4:8])[0]; n=struct.unpack('>I',d[r+8:r+12])[0]; st=r+12*n
    stack=[(n,out)]
    for i in range(1,n):
        while i>=stack[-1][0]: stack.pop()
        a,off,sz=struct.unpack('>III',d[r+12*i:r+12*i+12]); s=st+(a&0xffffff); nm=d[s:d.index(b'\0',s)].decode('latin1')
        assert '/' not in nm and nm!='..'
        path=os.path.join(stack[-1][1],nm)
        if a>>24: os.makedirs(path,exist_ok=True); stack.append((sz,path))
        else:
            os.makedirs(os.path.dirname(path),exist_ok=True); open(path,'wb').write(d[off:off+sz]); print(f'  {os.path.relpath(path,out)} {sz} {d[off:off+12].hex()}')
for g in ('game','dlc'):
    for f in sorted(glob.glob(f'{P}/{g}/*.app')):
        d=open(f,'rb').read(); print(g,os.path.basename(f))
        if d[:4]==b'\x55\xaa\x38\x2d': u8(d,f[:-4])
        elif d[0]==0x11:
            x=lz11(d); print('  lz11',len(x),hashlib.sha1(x).hexdigest()); open(f'{P}/mm9-game.dol','wb').write(x)
