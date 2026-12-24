from simulate import session
action,keys,ns=session()
action('open')
ticks=ns['native_ticks'];get=ns['get'];pos=ns['positions'];s=ns['s']
keys(1)
# Execute the firmware float helper used by FlexItemMove with the same clock.
import struct
def f32(x):return struct.unpack('<I',struct.pack('<f',x))[0]
def flex(start,end):
 ns['run'](0x5e34d10,ns['clock'],f32(start),f32(end))
 return struct.unpack('<f',struct.pack('<I',ns['reg'](0)))[0]
points=[]
for ms in range(1,301):
 keys(dt=1)
 f=ms*60//1000
 if f<18:
  expected=flex(70,0)
  assert get(0xaa14)==expected,(ms,f,expected,get(0xaa14))
 if f==len(points):points.append(get(0xaa14))
assert len(points)==19 and points[0]==70 and points[-1]==0 and len(set(points))==19,points
print('native list positions',points)
assert ns['scheduler']['frames']==18
assert not ns['scheduler']['active'] and not get(0x47c04)
assert not ticks
assert len(ns['parents'])==122 and set(ns['parents'].values())=={s+0x1638} and get(0x28)==1
j=4
def bar(i):return s+0x14000+512*i
assert ns['labels'][ns['fg'](4+j)]=='FL2'
assert pos[bar(22+j*6)]==(90,274) and pos[bar(26+j*6)]==(92,254)
assert pos[s+0x1638+512*12]==(18,260)
assert pos[s+0x1638+512*17]==(18,260)
assert pos[s+0x1638+512*7]==(18,289)
print('PASS 18 native frame advances, 300 samples, FL2 right edge/star/three stock bars')
action('close')
for hz in (30,60):
 action,keys,ns=session()
 action('open');ns['scheduler']['hz']=hz
 for d in (1,-1):
  keys(d)
  for f in range(18):
   assert ns['get'](0xaa14)==d*points[f]
   for distance in (1,8,16,35,70,98,140):
    ref=flex(distance,0)
    ns['run'](0x5e34d3e,ns['clock'],distance,0)
    assert ns['reg'](0)==ref
   keys(dt=((f+1)*1000+hz-1)//hz-(f*1000+hz-1)//hz)
  assert not ns['get'](0xaa14) and not ns['scheduler']['active']
 for i in range(12):
  keys(1,dt=45)
  assert ns['get'](0x28)==i+1
 keys(dt=1000)
 assert not ns['get'](0xaa14) and not ns['scheduler']['active']
 action('close')
 print('PASS both directions, Flex helper equivalence, 12 consecutive inputs at',hz,'Hz')
