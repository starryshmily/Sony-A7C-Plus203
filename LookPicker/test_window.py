"""Verify row geometry against the fixed viewport in both directions."""
from simulate import session
action,keys,ns=session()
s,positions,panels,parents,get,scheduler=[ns[k] for k in ('s','positions','panels','parents','get','scheduler')]
ns['put'](0x28,18)
action('open')
def bar(i):return s+(0x14000+512*i if i<221 else 0x40000+512*(i-221))
def panel(i):return s+0x1638+512*i
assert positions[panel(0)]==(0,43) and panels[0]==(640,320)
assert set(parents.values())=={panel(0)},len(parents)
print('children',len(parents))
for j in range(5):
 for p in [panel(13+j),panel(8+j),panel(3+j),bar(103+j),bar(273+j),s+0xc000+j*1024,s+0x30000+(9+2*j)*1024]+[bar(22+6*j+l) for l in range(5)]+[bar(193+j*4+l) for l in range(4)]+[bar(221+6*j+l) for l in range(6)]:
  assert parents[p]==panel(0),p
for _ in range(11):keys(-1);keys(dt=600)
assert get(0x28)==7
for hz in [60,30]:
 scheduler['hz']=hz
 for direction in [-1,1]:
  j=(get(0x28)+(0 if direction==1 else 4))%5
  seq=[]
  for i in range(23):
   keys(direction if i==0 else 0,dt=round(1000/hz))
   y=positions[panel(13+j)][1]
   h=max(0,min(363,y+33)-max(43,y-7))
   seq.append(int(h))
  print(hz,direction,seq)
  assert seq[0]==seq[-1]==40 and min(seq)==0
  m=seq.index(0)
  assert seq[:m]==sorted(seq[:m],reverse=True) and seq[m:]==sorted(seq[m:])
  assert max(abs(v-u) for u,v in zip(seq,seq[1:]))<=7
print('PASS simulated viewport')
action('close')
