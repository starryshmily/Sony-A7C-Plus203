from pathlib import Path
src=Path(__file__).with_name('sim.py').read_text()
exec(src.replace(',core+0x4b5c,core+0x3ad4','').replace('count=900000','count=6000000').replace('u.hook_add(UC_HOOK_INTR,disk)',''))
import os
z=ZipFile(os.environ['PLUS203_ZIP'])
prefix='SD卡根目录/' if 'SD卡根目录/ZVC/sony10.bin' in z.namelist() else ''
data={k[len(prefix)+4:]:z.read(k) for k in z.namelist() if k.startswith(prefix+'ZVC/')}
buf=B+0x90000
u.mem_map(buf,0x10000)
calls=[];scans=[];fault='';sent=False
def mock(u,no,_):
 global sent,name
 nr=u.reg_read(UC_ARM_REG_R7)
 a,b,c=map(reg,range(3))
 rc=0
 if nr==5:
  file=txt(a)
  assert '/dev/' not in file
  name=file.split('/')[-1]
  if b==0x4800:rc=-2 if fault=='unavailable' else 9;scans.append(file)
  elif name in data:rc=10
  else:return disk(u,no,_)
 elif nr==217:
  if not sent:
   blob=b''.join(struct.pack('<QQHB',1,0,40,8)+k.encode().ljust(21,b'\0') for k in reversed(data))
   sent=True;u.mem_write(b,blob);rc=len(blob)
 elif nr==3 and a==10:
  block=data[name][:c]
  if c>100 and fault=='corrupt':block=block[:-1]+bytes([block[-1]^1])
  u.mem_write(b,block);rc=len(block)
 elif nr==192:rc=-12 if fault=='oom' else buf
 elif nr in (6,91):pass
 else:return disk(u,no,_)
 u.reg_write(UC_ARM_REG_R0,rc&0xffffffff)
u.hook_add(UC_HOOK_INTR,mock)
def hw(u,pc,size,_):
 a,b,c=map(reg,range(3))
 if pc==core+0x407e:return ret(0xffffffff)
 if pc==core+0x526:
  calls.append((a,c))
  if fault=='verify' and c==0x102:return ret(0xfffffff0)
  if fault=='load' and a==0x7e5c:return ret(0xfffffff0)
 ret()
for off in [0x407e,0x526,0x2384,0x1c38]:
 u.hook_add(UC_HOOK_CODE,hw,begin=core+off,end=core+off)
put(0x3c,1);put(0x78,0x5c6715ff)
for mode in ['unavailable','cancel','oom','corrupt','verify','load','down','ok']:
 fault=mode;sent=False;calls.clear();scans.clear()
 put(0x294,0);put(0x90,0);put(0x28,0);put(0x84,0)
 run(B+sym['opened']);keys(-1);keys(horiz=1)
 assert not scans
 keys(ok=1) if mode!='down' else keys(1)
 assert scans and not calls and not get(0x90)
 if mode=='unavailable':assert not get(0x294) and get(0xaa10)
 else:assert get(0x294)==12 and get(0xaa0c)==1,(scans,get(0x294),labels)
 keys(menu=int(mode=='cancel'))
 if mode in ['down','ok']:
  assert get(0x90)==12 and not get(0xaa00) and (0x7e5e,0x260) in calls,(get(0x90),calls,labels)
 else:
  assert get(0x90)==0 and get(0xaa00)
  if mode=='verify':assert calls==[(0x7e5e,0x102)],calls
  elif mode=='load':assert calls[-1]==(0x7e5e,0x261)
  else:assert not calls
 print('PASS cold scan',mode)
