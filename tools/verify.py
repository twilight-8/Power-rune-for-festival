import struct,subprocess,re
from pathlib import Path as P
for k in ['Master','P1','P2','P3','P4','P5']:
 elf='build/'+k+'.elf'
 sym={a[2]:int(a[0],16) for line in subprocess.check_output(['arm-none-eabi-nm',elf],text=True).splitlines() if len(a:=line.split())==3}
 img=bytearray()
 offset=0
 for line in P('Firmware/NY2027_'+k+'.hex').read_text().splitlines():
  r=bytes.fromhex(line[1:]);assert len(r)==r[0]+5 and sum(r)%256==0
  if r[3]==4:offset=int.from_bytes(r[4:-1],'big')<<16
  elif r[3]==0:
   assert offset+int.from_bytes(r[1:3],'big')==0x08000000+len(img)
   img+=r[4:-1]
  else:assert r[3] in (1,5)
 assert r[3]==1 and len(img)<=1048576 and struct.unpack_from('<I',img)[0]==0x20020000
 irq={1:'Reset_Handler',15:'SysTick_Handler',31:'DMA1_Stream4_IRQHandler'}
 if k=='Master': irq.update({36:'CAN1_RX0_IRQHandler',70:'TIM6_DAC_IRQHandler',80:'CAN2_RX0_IRQHandler'})
 else:
  irq.update({16+x:'DMA1_Stream%d_IRQHandler'%i for i,x in [(0,11),(2,13),(3,14),(5,16),(7,47)]})
  assert 'motor_init' not in sym
  off=sym['movie']-0x08000000
  frames=img[off:off+793800]
  assert frames==P('assets/'+k+'.bin').read_bytes()
  assert len(frames)==793800
  lines=P('assets/colors.h').read_text().splitlines()
  offsets,rgb=[list(map(int,re.findall(r'\d+',l.split('=')[1]))) for l in lines]
  assert len(offsets)==156 and max(rgb)<=32
  for name,blob in [('offsets',struct.pack('<156H',*offsets)),('rgb',bytes(rgb))]:
   start=sym[name]-0x08000000
   assert img[start:start+len(blob)]==blob
  for f in range(900):
   bank=f if f<125 else 120+f//25
   row=frames[f*882:(f+1)*882]
   assert offsets[bank]+max(row)<(offsets+[len(rgb)//3])[bank+1]
   def color(i):
    start=3*(offsets[bank]+i)
    return rgb[start:start+3]
   assert color(0)==[0,0,0]
   if f in (123,124):assert not any(row)
   if 400<=f<650:
    t=f/25;u=t-19.6;pos=(t-16)/1.2 if t<19.6 else 3+u/1.2+u*u/15.36
    if int(k[1])%5!=int(pos+.5)%5:
     assert not any(row[:262])
     assert all(color(j)==[2,1,0] for j in set(row[262:442]))
  assert any(frames[800*882:800*882+262])
  assert all(all(frames[f*882+262:f*882+442]) for f in range(775,900))
 for i,n in irq.items():assert struct.unpack_from('<I',img,4*i)[0]==(sym[n]|1) and sym[n]!=sym['Default_Handler']
 print(k,len(img),'bytes OK')
