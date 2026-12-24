from simulate import session
for hz in (30,60):
 action,keys,ns=session()
 action('open');ns['scheduler']['hz']=hz
 get=ns['get'];put=ns['put']
 put(0x98,0xffffffc0)
 def check(d,dt,n):
  prev=get(0x28)
  keys(wheel=d,dt=dt)
  assert get(0x28)==prev+d
  assert get(0x47c04)==n,(d,dt,n,get(0x47c04),get(0xaa14))
 check(1,10,18)
 check(1,90,8)
 check(1,91,12)
 check(1,240,12)
 check(1,241,18)
 check(1,35,8)
 keys(dt=24)
 check(-1,12,12)
 check(-1,70,0 if hz==30 else 8) # reversal exactly cancels remaining displacement
 check(-1,35,8)
 keys(dt=1100)
 check(2,500,8)
 keys(dt=1100)
 check(1,10,18)
 keys(dt=100)
 check(1,32,12)
 keys(dt=205)
 if hz==60:assert get(0x47c04)==0
 check(1,15,12)
 keys(dt=1100)
 assert not get(0xaa14) and not get(0x47c04)
 action('close')
 print('PASS cadence boundaries, timer rollover, reversal and settled repeat at',hz,'Hz')
for delay,n in [(300,18),(150,12),(55,8)]:
 action,keys,ns=session()
 action('open');get=ns['get']
 keys(1);keys(1,dt=delay)
 assert get(0x47c04)==n
 initial=get(0xaa14)
 offsets=[initial]
 for f in range(n):
  keys(dt=((f+1)*1000+59)//60-(f*1000+59)//60)
  offsets.append(get(0xaa14))
 assert offsets[-1]==0 and len(set(offsets))==n+1 and offsets==sorted(offsets,reverse=True),offsets
 assert get(0x28)==2
 print('PASS',n,'frames',offsets)
 action('close')
