"""Validate HEX checksums, memory placement, startup and IRQ vectors against ELF."""
from pathlib import Path
import sys
import os
import subprocess
import xml.etree.ElementTree as xml
from struct import unpack_from

base=Path(__file__).resolve().parents[1]
os.chdir(base)
mdk=base/'MDK-ARM'/'Buff_Arm_V1.uvprojx'
tree=xml.parse(mdk)
for f in tree.iter('FilePath'):
    p=mdk.parent / f.text.replace(chr(92),'/')
    assert p.is_file(),p
prefix=Path(sys.argv[1] if len(sys.argv)>1 else 'build/Buff_Arm_V1')
ls=subprocess.check_output([os.getenv('CROSS','arm-none-eabi-')+'nm',str(prefix)+'.elf'], text=True)
sym={a[2]:int(a[0],16) for line in ls.splitlines() if len(a:=line.split())==3}
assert not any('HAL_CAN_' in n for n in sym)
for i in range(5):
    assert 0x20000000<=sym['s_ccr'+str(i)]<sym['_ebss']<0x20020000-8192
assert sym['_estack']==0x20020000
start=0x08000000
mem={}
offset=0
done=False
for l in Path(str(prefix)+'.hex').read_text().splitlines():
    assert not done and l.startswith(':')
    r=bytes.fromhex(l[1:])
    assert len(r)==r[0]+5 and sum(r)%256==0
    addr=int.from_bytes(r[1:3],'big')
    t=r[3]
    b=r[4:-1]
    if t==0:
        for i,v in enumerate(b):
            a=offset+addr+i
            assert start<=a<start+1024*1024 and a not in mem
            mem[a]=v
    elif t==4: offset=int.from_bytes(b,'big')<<16
    elif t==2: offset=int.from_bytes(b,'big')<<4
    elif t==1: done=True
    else: assert t in (3,5)
assert done and min(mem)==start
img=bytes(mem.get(i,255) for i in range(start,max(mem)+1))
assert unpack_from('<I',img,0)[0]==0x20020000
vectors={1:'Reset_Handler',15:'SysTick_Handler'}
for num,irq in [(0,11),(2,13),(3,14),(4,15),(5,16),(7,47)]:
    vectors[16+irq]='DMA1_Stream%d_IRQHandler'%num
for i,n in vectors.items():
    pc=unpack_from('<I',img,4*i)[0]
    assert pc==sym[n]|1 and start<=pc<start+len(img) and pc!=sym['Default_Handler']|1
print('Passed:',prefix,'HEX',len(mem),'bytes, SRAM, vectors and MDK source paths.')
