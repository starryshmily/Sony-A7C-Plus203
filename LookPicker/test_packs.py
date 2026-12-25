# Execute the actual picker importer/validator. Only hardware, file I/O and log endpoints are simulated.
from pathlib import Path
src=Path(__file__).with_name('sim.py').read_text().split("run(B+sym['opened'])")[0]
exec(src.replace('0x4b5c,core+0x3ad4','0x4b5c').replace('count=900000','count=5000000'))
import os
z=ZipFile(os.environ['PLUS203_ZIP'])
prefix='SD卡根目录/' if 'SD卡根目录/ZVC/sony10.bin' in z.namelist() else ''
names=sorted(k for k in z.namelist() if k.startswith(prefix+'ZVC/'))
assert len(names)==12
buf=B+0x90000
u.mem_map(buf,0x10000)
calls=[];fault=0
def hw(u,pc,size,data):
 a,b,c=map(reg,range(3))
 if pc==core:return ret(buf)
 if pc==core+0x37ac:
  blob=z.read(names[a]);u.mem_write(b,blob);u.mem_write(c,struct.pack('<I',len(blob)))
 if pc==core+0x526:
  calls.append((a,b,c))
  if a==0x7e5e and 0x201<=c<=0x212 and fault:return ret(fault&0xffffffff)
 ret()
for off in [0,0x37ac,0x526,0x2384,0x1c38]:
 u.hook_add(UC_HOOK_CODE,hw,begin=core+off,end=core+off)
put(0x294,12);put(0x3c,1);put(0x78,0x5c6715ff)
for i,name in enumerate(names):u.mem_write(s+0x2e4+i*60,name[len(prefix)+4:].encode()+b'\0')
run(B+sym['opened'])
put(0xaa0c,1)
keys(-1)
for di in (-1,1):
 for j in range(26):keys(horiz=di);keys(dt=880)
assert not calls and get(0xaa04)==0
print('PASS 52 left/right pack previews without swap')
def switch(idx):
 assert get(0xaa00)
 while get(0xaa04)!=idx:keys(horiz=1)
 keys(ok=1)
 assert get(0x90)==idx and not get(0xaa00),(labels,calls[-4:],get(0x90))
 assert get(0x28)==0
def tune(v):
 keys(1);keys(horiz=1);keys(wheel=v);keys(horiz=-1)
 assert not get(0x5c) and get(0x28)==1 and not get(0xaa00)
def check(v):
 assert get(0x204)&255==v,(get(0x204),v,labels,files.keys())
def top():
 keys(-1);keys(-1);assert get(0xaa00)
switch(0);tune(2);top()
for idx in range(1,13):
 switch(idx);check(0)
 tune(1+idx%9);check(1+idx%9)
 keys(1);assert get(0x20c)&255==0
 keys(-1);check(1+idx%9)
 top()
assert len(files)==12,files.keys()
print('PASS actual ARM validation, names and per-filter adjustment in 12 SD banks')
switch(0);check(2);keys(-1)
for idx in range(12,0,-1):
 switch(idx);check(1+idx%9);keys(-1)
print('PASS 12 saved banks plus built-in restore without CRC alias')
for fault in [-16,-22,-12,-9]:
 keys(horiz=1);keys(ok=1)
 assert get(0x90)==1 and get(0xaa00) and '内核未加载' not in labels[15],labels
 print('PASS swap rejection',fault,labels[15])
 keys(horiz=-1)
fault=0
switch(3);check(4)
print('PASS recovery after rejected catalog')
