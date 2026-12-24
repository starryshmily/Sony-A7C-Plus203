import sys
from unicorn import *
from unicorn.arm_const import *
from zipfile import ZipFile
from pathlib import Path
import struct,json
d=Path(__file__).resolve().parent
sym={l.split()[2]:int(l.split()[0],16) for l in (d/'out/picker.sym').read_text().splitlines()}
raw=(d/'out/LookPickerNext.mod').read_bytes()[108:108+89160]
assert raw==(d/'out/picker.raw').read_bytes()
B=0x460000;core=B+20480;s=core+68680;sp=B+0x85000;end=B+0x86000
u=Uc(UC_ARCH_ARM,UC_MODE_THUMB)
u.mem_map(B,0x87000);u.mem_write(B,raw)
u.mem_map(0x5d00000,0x700000)
import hashlib
native=Path(sys.argv[1]).read_bytes()[0x123c98:0x123d58]
assert hashlib.sha256(native).hexdigest()=='32dcd7aa904ee16c3ec6c00be346503c180b36302938c5a0c1c7a638beabfdd0'
u.mem_write(0x5e23c98,native)
native_ticks=[]
def count_native(*args):native_ticks.append(1)
u.hook_add(UC_HOOK_CODE,count_native,begin=0x5e23c98,end=0x5e23c98)
u.reg_write(UC_ARM_REG_C1_C0_2,0xf00000);u.reg_write(UC_ARM_REG_FPEXC,0x40000000)
def get(a):return int.from_bytes(u.mem_read(s+a,4),'little',signed=True)
def put(a,v):u.mem_write(s+a,struct.pack('<I',v&0xffffffff))
def txt(a):return bytes(u.mem_read(a,48)).split(b'\0')[0].decode()
def reg(i):return u.reg_read(UC_ARM_REG_R0+i)
def ret(v=0):
 u.reg_write(UC_ARM_REG_R0,v);u.reg_write(UC_ARM_REG_PC,u.reg_read(UC_ARM_REG_LR))
loaded=[];applied=[];panels={};labels={};parents={}
class Scene(dict):
 def __getitem__(self,a):
  x,y=super().__getitem__(a)
  if a in parents:
   px,py=self[parents[a]]
   return x+px,y+py
  return x,y
positions=Scene();inks={};frames=[]
# Execute FW 2.03 animation control, progress and onAnimate. Model the display
# server, widget registration and the two unbound event notifications.
base=0x5d00000
anim=Path(sys.argv[1]).read_bytes()[0x134a10:0x135136]
assert hashlib.sha256(anim).hexdigest()=='d3340f348027cadb75ea646fedd429672234968b3e6827bc82c0c2f766f1fe80'
u.mem_write(base+0x134a10,anim)
clock=s+0x47800
scheduler=dict(active=False,live=False,frames=0,sub=0,hz=60,events=0,stall=False)
def animation_hook(pc):
 a=reg(0)
 if pc==base+0x134e0c:
  assert a==clock and not scheduler['live']
  scheduler.update(live=True,sub=0)
  ret(a);return True
 if pc==base+0x134a10:
  assert a==clock and scheduler['live'] and not scheduler['active']
  scheduler['live']=False;ret(a);return True
 if pc==base+0x109038:
  assert a==clock and scheduler['live']
  scheduler['active']=bool(reg(1))
  if reg(1):scheduler['sub']=0
  ret();return True
 if pc in (base+0x134ffe,base+0x134f66):
  assert a==clock and scheduler['live']
  scheduler['events']+=1
  ret();return True
 return False
def pump(ms):
 if scheduler['stall']:return
 scheduler['sub']+=ms*scheduler['hz']
 while scheduler['active'] and scheduler['sub']>=1000:
  scheduler['sub']-=1000
  scheduler['frames']+=1
  run(base+0x135058,clock)

def hook(u,pc,size,data):
 if animation_hook(pc):return
 a,b,c,t=map(reg,range(4))
 if pc==core+0x2438:applied.append(a);return ret()
 if pc in (core+0x20c0,core+0x1fb4):return ret()
 if pc==core+0x4b5c:
  put(0x294,2);u.mem_write(s+0x2e4,b'V5.bin\0');u.mem_write(s+0x320,b'bad.bin\0');return ret()
 if pc==core+0x3ad4:
  loaded.append(a)
  if a!=2:
   u.mem_write(s+0x1fc,bytes([0,0,0,0,0,10,0,0])*19)
   put(0x90,a);put(0x84,int(a>0));put(0x28,0);put(0x20,0)
  else:u.mem_write(s+0x1614,'包无效\0'.encode())
  return ret()
 if pc==0x5e1564e:u.mem_write(a+0x1f4,struct.pack('<I',b))
 if pc==0x6313a76:
  assert a not in parents and b in positions
  parents[a]=b
 if pc in (get(0x65ec-68680)&~1,get(0x6604-68680)&~1):
  assert a not in parents.values()
  parents.pop(a,None)
 if pc==0x6313750:positions[a]=struct.unpack('<ff',u.mem_read(b,8))
 if pc==0x5e1556e:labels[(a-s-0x4c38)//1024]=txt(b)
 if pc==0x6313788:inks[(a-s-0x4c38)//1024]=bytes(u.mem_read(b,4)).hex()
 if pc==0x5e646b2:panels[(a-s-0x1638)//512]=struct.unpack('<ff',struct.pack('<II',b,c))
 ret()
for pc in (core+0x20c0,core+0x2438,core+0x1fb4,core+0x4b5c,core+0x3ad4):
 u.hook_add(UC_HOOK_CODE,hook,begin=pc,end=pc)
u.hook_add(UC_HOOK_CODE,hook,begin=0x5d00000,end=0x5e23c97)
u.hook_add(UC_HOOK_CODE,hook,begin=0x5e23d58,end=0x5e34a0f)
u.hook_add(UC_HOOK_CODE,hook,begin=0x5e35136,end=0x63fffff)
for addr in [0x134a10,0x134e0c,0x134ffe,0x134f66]:
 u.hook_add(UC_HOOK_CODE,hook,begin=base+addr,end=base+addr)
def run(addr,*args,stop=end):
 u.reg_write(UC_ARM_REG_SP,sp);u.reg_write(UC_ARM_REG_LR,end|1)
 for i,v in enumerate(args):u.reg_write(UC_ARM_REG_R0+i,v)
 try:u.emu_start(addr|1,stop,count=900000)
 except:
  print(hex(u.reg_read(UC_ARM_REG_PC)-core));raise
 assert u.reg_read(UC_ARM_REG_PC)==stop,hex(u.reg_read(UC_ARM_REG_PC))
def keys(vert=0,horiz=0,ok=0,menu=0,wheel=0,dt=16):
 pump(dt)
 for i,v in [(0x48,vert),(0x4c,horiz),(0x70,ok),(0x74,menu),(0x6c,wheel),(0x98,get(0x98)+dt)]:put(i,v)
 u.reg_write(UC_ARM_REG_R6,get(0x98))
 run(core+0x5348,0,0,0,s,stop=core+0x5606)
def tap(x,y,drag=None):
 for xx,yy in [(x,y)]+([drag] if drag else []):
  u.reg_write(UC_ARM_REG_R5,xx);u.reg_write(UC_ARM_REG_R4,s)
  run(core+0x5e5c,0,yy,0,0,stop=core+0x5b34)
 u.reg_write(UC_ARM_REG_R4,s)
 run(core+0x61f8,stop=core+0x5b34)
def phys(r):
 return r if get(0xaa00) or abs(get(0xaa18))>70 else (get(0x28)+r)%5
def fg(k):return (0x30000-0x4c38)//1024+2*k+1
def frame():
 frames.append(dict(labels=dict(labels),inks=dict(inks),xy=[positions[s+0x4c38+1024*j] for j in range(22)],panels=[[*positions[s+0x1638+j*512],*panels[j]] for j in range(26)]))
for i,v in [(24,1),(28,1),(0x7c,18),(0x140,1),(0x98,100)]:put(i,v)
for i in range(19):
 u.mem_write(s+0x13b4+i*32,('原片' if not i else '索尼 FL'+str(i)).encode()+b'\0')
 u.mem_write(s+0x1fc+8*i+5,b'\x0a')
files={}
def disk(u,no,data):
 global path
 nr=u.reg_read(UC_ARM_REG_R7)
 a,b,c=map(reg,range(3))
 rc=0
 if nr==5:
  path=txt(a)
  rc=5 if b or path in files else -2
 elif nr==3:u.mem_write(b,files[path][:c]);rc=len(files[path][:c])
 elif nr==4:files[path]=bytes(u.mem_read(b,c));rc=c
 elif nr==38:files[txt(b)]=files.pop(txt(a))
 else:assert nr in [6,118],nr
 u.reg_write(UC_ARM_REG_R0,rc&0xffffffff)
u.hook_add(UC_HOOK_INTR,disk)
