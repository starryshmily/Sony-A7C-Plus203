"""Replay rear control wheel events through the camera input path."""
from pathlib import Path
import runpy
globals().update({k:v for k,v in runpy.run_path(str(Path(__file__).with_name("sim.py"))).items() if not k.startswith("_")})
put(20,0x4c504b32)
put(0x28,18)
def drain():
 put(0x98,get(0x98)+17)
 u.reg_write(UC_ARM_REG_R6,get(0x98))
 run(core+0x5348,0,0,0,s,stop=core+0x5606)
def event(k):
 put(0xb104,k)
 run(core+0x6f30,0,s+0xb100,0)
def physical(code):
 event(code);event(code-1);drain()
forwarded=[]
def passthrough(u,addr,size,_):
 forwarded.append(get(0xb104))
 u.reg_write(UC_ARM_REG_PC,end|1)
u.hook_add(UC_HOOK_CODE,passthrough,begin=core+0x73ac,end=core+0x73ac)
run(B+sym['opened'])
a,b,c,d=0x1507004a,0x1507004b,0x15010092,0x150100a2
def turn(code):
 event(code);assert get(0xb104)==code
 drain();keys(dt=500)
def row():return -1 if get(0xaa00) else get(0x28)
assert row()==18 and labels[174]=='滤镜'
turn(c);assert row()==-1
turn(d);assert row()==18
turn(a);assert row()==-1
turn(a);assert row()==0
for code,expect in [(a,range(1,6)),(b,range(4,-1,-1))]:
 for target in expect:
  turn(code);assert row()==target,(row(),target)
assert not forwarded
print('PASS D2 replay: 0 -> 5 -> 0, no original camera dispatch')
for _ in range(5):event(a)
drain();keys(dt=500);assert row()==5
for _ in range(5):event(b)
drain();keys(dt=500);assert row()==0
turn(b);assert row()==-1
turn(b);assert row()==18
for j,i in enumerate([0,2,3,4,1,5]):
 physical(0x15010072)
 def val():return int.from_bytes(u.mem_read(s+0x1fc+18*8+i,1),'little',signed=True)
 v=val()
 turn(a if j==3 else b);assert val()==v+(1 if j==3 else -1),(j,v,val())
 turn(b if j==3 else a);assert val()==v and row()==18
 for _ in range(12):event(a)
 drain();keys(dt=500)
 turn(a);turn(a)
 assert val()==(10 if j==5 else 9),(j,val())
 for _ in range(3):
  for _ in range(9):event(b)
  drain();keys(dt=500)
 assert val()==(1 if j==5 else 0 if j==3 else -9)
assert not forwarded
print('PASS both directions, wrap, burst, all six axes and limits')
for k in (0x1200b001,0x120fd001,0x15070049,0x1507004c):event(k)
assert len(forwarded)==4,forwarded
put(0x1c,0)
for k in (a,b):event(k)
assert forwarded[-2:]==[a,b] and not get(0x6c)
print('PASS hidden picker and unrelated events forwarded unchanged')
