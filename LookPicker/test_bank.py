from simulate import session
for mirror in [0,1]:
 for gap in [17,34,180]:
  action,keys,n=session()
  s=n['s'];p=n['positions'];get=n['get']
  def panel(i):return s+0x1638+i*512
  def bar(i):return s+0x14000+i*512
  def label(i):return s+0x30000+(2*i+1)*1024
  n['put'](0x9c,mirror)
  action('open');keys(-1);keys(dt=550)
  count=len(p);parents=dict(n['parents'])
  for direction in [1,-1]:
   keys(horiz=direction)
   seen=[]
   for step in range(25):
    if not get(0xaa48):break
    f=get(0xac08);seen.append(f)
    dx=[0,1,4,9,15,22,30,39,48,58,68,77,86,94,101,107,112,115,116][f]
    for old in [0,1]:
     x=18+direction*((0 if old else 116)-dx)
     a=640-75-x if mirror else x
     head=panel(10 if old else 2)
     if x>=113 or x+80<=0:
      assert p[head][1]<0
      continue
     assert p[head]==(a,190) and p[label(6 if old else 3)]==(a,190)
     for j in range(2):
      r=j if old else j+3
      y=260+70*j
      assert p[panel(3+r)]==(a,y+29)
      assert p[label(4+r)]==(a+(16 if j and not mirror else 0),y)
      if j:assert p[s+0xc000+r*1024]==(a+(59 if mirror else 0),y)
      assert p[bar(103+r)][1]==y+4
    keys(dt=gap)
   if gap==17:assert seen==list(range(18)),seen
   assert len(seen)>=6 and not get(0xaa48) and p[panel(10)][1]<0,seen
   assert n['panels'][0]==(640,320)
   assert len(p)==count and parents==n['parents'] and get(0xac00)==1
  for j in range(60):keys(horiz=(-1 if j%2 else 1),dt=30)
  assert get(0xaa04)==0 and not n['loaded']
  keys(menu=1);action('close')
  print('PASS paired columns, no new widgets, rapid reversals, cancel',mirror,gap)
