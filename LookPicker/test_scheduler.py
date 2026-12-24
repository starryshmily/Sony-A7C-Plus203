from simulate import session
for hz in (30,60):
 for kind in ('step','wrap','pack','reverse','close','interrupt'):
  action,keys,ns=session()
  sched=ns['scheduler'];sched['hz']=hz
  get=ns['get'];action('open')
  if kind in ('wrap','pack'):
   keys(-1);keys(dt=600)
   if kind=='wrap':keys(-1)
   else:keys(horiz=1)
  else:keys(1)
  n={'pack':11,'wrap':26}.get(kind,18)
  assert get(0x47c04)==n and sched['active'],kind
  keys(dt=40)
  if kind=='reverse':keys(-1)
  if kind=='close':keys(menu=1);assert not sched['active']
  elif kind!='interrupt':
   for _ in range(n+1):keys(dt=(1000+hz-1)//hz)
   assert not sched['active'] and get(0x47c00)==1 and not get(0x47c04)
   assert not get(0xaa14) and not get(0xaa48)
  action('close')
  assert not sched['live'] and not sched['active']
  before=sched['frames'];ns['pump'](500);assert sched['frames']==before
 print('PASS native timing and stop, reverse, wrap, bank, interrupted teardown at',hz,'Hz')
action,keys,ns=session()
action('open');get=ns['get'];sched=ns['scheduler']
sched['stall']=True
keys(1);keys(dt=149);assert get(0xaa14)==70
keys(dt=1);assert not get(0xaa14) and not sched['active'] and get(0x47c00)==2
keys(1);keys(dt=60);assert 0<get(0xaa14)<70
keys(dt=440);assert not get(0xaa14)
action('close');assert not sched['live']
print('PASS stalled native frame safely stopped before time-based fallback')
# Compare each horizontal position against the original 185 ms curve, at
# the time represented by the frame number instead of the host key poll.
action,keys,ns=session()
action('open');keys(-1);keys(dt=500)
for direction in (1,-1):
 keys(horiz=direction)
 for f in range(12):
  t=(185*f+5)//11
  dx=((185-t)**2*116+17112)//34225
  x,y=ns['positions'][ns['s']+0x1638+512*2]
  expected=18+dx*direction
  if expected<113 and expected+75>0:
   assert (x,y)==(expected,190),(f,x,y,expected)
  else:assert y<0
  keys(dt=17)
action('close')
print('PASS both bank directions at matched native frame positions')
