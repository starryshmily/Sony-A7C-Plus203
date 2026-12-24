from simulate import session
action,keys,ns=session()
action('open')
get=ns['get'];s=ns['s'];pos=ns['positions']
def offset():return get(0xaa14)
def at(k):
 j=(k+2)%5
 a=s+0x30000+(2*(4+j)+1)*1024
 assert ns['labels'][ns['fg'](4+j)]==('FL'+str(k) if k<4 and k>1 else ['原片','FL','FL2','FL3','IN','PT','Pro','CC','NC','RA','NN','AC','GR+','GR-','M9','P400','G200','2383','800T'][k])
 return pos[a][1]
for _ in range(4):keys(1);keys(dt=500)
keys(1);keys(dt=50);before=at(5)
assert 190<before<260
keys(1,dt=0);assert at(5)==before and offset()>98
seq=[at(5)]
for i in range(25):
 keys(dt=20);seq.append(at(5))
assert seq==sorted(seq,reverse=True) and seq[-1]==120 and at(6)==190,seq
keys(1);keys(dt=38);p=at(6);keys(-1,dt=0)
assert at(6)==p and offset()<0
keys(dt=50);assert p<at(6)<190
keys(dt=450);assert at(6)==190
keys(wheel=2);assert at(6)==190 and offset()==140
keys(dt=40);assert at(8)>190
keys(dt=460);assert at(8)==190
keys(wheel=-2);keys(dt=500);assert at(6)==190
keys(1);keys(dt=115);v=offset();assert v==46,v
keys(dt=0);assert offset()==v
keys(dt=17);assert 0<offset()<v
keys(dt=368);assert at(7)==190 and not offset()
assert ns['scheduler']['frames'] and len(ns['parents'])==122 and set(ns['parents'].values())=={s+0x1638}
print('PASS continuity, reversal, two-detent wheel, stalled and duplicate clock',seq)
action('close')
action('open')
import random
rng=random.Random(290)
for _ in range(450):
 keys(wheel=rng.choice([-2,-1,1,2]),dt=rng.choice([5,12,17,46,120]))
 for dt in (0,17,38):
  keys(dt=dt)
  if get(0xaa00) or abs(get(0xaa18))>70:continue
  k=get(0x28)
  for j in range(5):
   panel=s+0x1638+512*(13+j)
   y=pos[panel][1]
   if y<0:continue
   num=k+round((y-190-offset())/70)
   expected=190+(num-k)*70+offset()
   expected+=(max(0,expected-330)//5-max(0,50-expected)//5)
   assert expected==y,(k,y,expected,num,offset())
   num=float(num)
   assert 0<=num<=18 and num.is_integer(),(k,j,y,offset(),num)
   num=int(num)
   assert at(num)==y
   def bar(i):return s+(0x14000+512*i if i<221 else 0x40000+512*(i-221))
   assert pos[s+0x1638+512*(8+j)]==(18,y)
   assert pos[s+0x1638+512*(3+j)]==(18,y+29)
   for idx,(x,dy) in enumerate([(90,14),(87,2),(89,0),(91,-2),(92,-6)]):
    assert pos[bar(22+6*j+idx)]==(x,y+dy),(num,j,idx,y,pos[bar(22+6*j+idx)])
    if idx:assert pos[bar(193+4*j+idx-1)]==(x-1,y+dy-1)
   assert pos[bar(273+j)]==(17,y)
   assert pos[bar(103+j)]==(18+(3 if not num else 16 if num<10 else 25),y+4)
   assert ns['inks'][ns['fg'](4+j)]==('ff7e0cff' if num==k else 'ffffffff')
   if num:
    assert ns['labels'][28+j]==str(num)
    assert pos[s+0xc000+1024*j][1]==y
 keys(dt=rng.choice([0,10,50,370]))
keys(dt=550)
assert not offset()
action('close')
print('PASS 450 randomized single/double steps, row text, numbers, tint and anchors')
