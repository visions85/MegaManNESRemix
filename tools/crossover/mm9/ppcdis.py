import sys;sys.path.insert(0,sys.argv[1])
from mm9lib import *
from capstone import *
m=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
for x in sys.argv[2:]:
    a,n=(int(v,16) for v in x.split(':'));print('==',x)
    for i in m.disasm(mem(a,n),a):print(f'{i.address:x} {i.mnemonic} {i.op_str}')
