// Patch6 display layer. All calls are on the existing picker UI thread.
#include <stdint.h>
typedef unsigned char U;
typedef unsigned int W;
typedef volatile U *State;
#define I(k) (*(volatile int*)(s+(k)))
#define SEL I(0x28)
#define MODE I(0x5c)
#define AXIS I(0x60)
#define TOTAL I(0x7c)
#define PACK I(0x90)
#define COUNT I(0x294)
#define NOW ((W)I(0x98))
#define TOUCH I(0xe0)
#define NAME(k) ((char*)(s+0x13b4+(k)*32))
#define BANNER ((char*)(s+0x1614))
#define TXT(i) ((char*)(s+0xa4f8+48*(i)))
#define P(i) ((void*)(s+0x1638+512*(i)))
#define L(i) ((void*)(s+0x4c38+1024*(i)))
typedef struct {int first,pack,waiting,resumeStep,err,offset,dist,lit,hit,x,y,cancel,previous,held;W lastInput;int rc,dirty,saveerr,slide,old;W stepFrames,pressed;int pressedAxis;
 int painted,mirror,edit,axis,values[6],selected,firstCached,bank,total,custom,scrolling,waitingCached,off,sliding,packCount,lastDir,browsing,pendingSave;W saveAt;int rowKind[5],rowItem[5],bankX[2];short startPx; } UI;
_Static_assert(sizeof(UI)<=0x100,"UI exceeds space before bank cache");
#define D ((volatile UI*)(s+0xaa00))
extern void panel(void*,int,int,int,int),style(void*,const U*,const U*,float);
extern void label(void*,int,int,int,int,float,float,const U*);
extern void draw(void),show(int),choose(int),adjust(int,int),tune(void),scan(void),loadpack(int),action(int),positions(void);
extern __attribute__((visibility("hidden"))) U core[];
static const U orange[]={255,126,12,255}, white[]={255,255,255,255},clear[]={0,0,0,0},black[]={0,0,0,185},dim[]={0,0,0,70},hot[]={240,72,0,255};
static const char axes[][12]={"对比度","高光","阴影","褪色","饱和度","强度"};
static const unsigned short icons[]={0x5ce,0x014,0x006,0x017,0x2ed};
static const char codes[][10]={"原片","FL","FL2","FL3","IN","PT","Pro","CC","NC","RA","NN","AC","GR+","GR-","M9","P400","G200","2383","800T"};
static int clip(int a,int l,int h){return a<l?l:a>h?h:a;}
static int wrap(int a,volatile int n){if(n<2)return 0;while(a<0)a+=n;while(a>=n)a-=n;return a;}
static int mag(int x){return x<0?-x:x;}
static int axisval(State s,int k){
 static const U which[]={0,2,3,4,1,5};
 return SEL>0&&SEL<=18?*(volatile int8_t*)(s+0x1fc+SEL*8+which[k]):(k==5?10:0);
}
static char* str(char*d,const char*p,int cols){
 for(int n=0;n<32&&*p&&cols>0;){
  U a=*p; int c=a<128?1:a<224?2:a<240?3:4;
  if((c>1&&cols<2)||n+c>32)break;
  cols-=c==1?1:2;n+=c;
  while(c--&&*p)*d++=*p++;
 }
 *d=0;return d;
}
static char* number(char*d,int v,int sign){
 if(v<0){*d++='-';v=-v;}else if(sign)*d++=v?'+':' ';
 if(v>=100){*d++='1';v-=100;*d++='0';}
 else if(v>=10)*d++='0'+v/10;
 *d++='0'+v%10;*d=0;return d;
}
static void box(State s,int i,int x,int y,int w,int h,const U*fill,const U*border){
 panel(P(i),x,y,w,h);style(P(i),fill,border,border==clear?0.0f:1.0f);
}
enum { ROW_STEP=70, ROW_CENTER=206 };
static int cursor(State s){return D->first?-1:SEL;}
// Keep the five slots centered on the visible window during a repeated step.
__attribute__((noinline)) static int lead(State s){
 if(mag(D->dist)>ROW_STEP)return 0;
 return (175-D->offset)/70-2;
}
static int item(State s,int j){
 if(mag(D->dist)>ROW_STEP)return j<3?TOTAL-2+j:j-3;
 return cursor(s)+j-2+lead(s);
}
// The bank preview and wrap animation use fixed slots. Else recycle one slot per step.
static int physical(State s,int j){
 if(D->first||mag(D->dist)>ROW_STEP)return j;
 return (SEL+j+lead(s)+5)%5;
}
static int yslot(State s,int j){
 int y=190+D->offset;
 if(mag(D->dist)>ROW_STEP){
  if(D->dist<0)y+=224;
  return j<0?y:j<3?y-224+(j-2)*ROW_STEP:y+(j-2)*ROW_STEP;
 }
 return y+ROW_STEP*(j<0?-1-cursor(s):j-2+lead(s));
}
enum { CLIP_TOP=43, CLIP_BOTTOM=363 };
static int screeny(int y){
 // Move the last few pixels beyond the viewport before recycling.
 if(y<50)y-=(50-y)/5;
 if(y>330)y+=(y-330)/5;
 return y<10||y>=370?-160:y-CLIP_TOP;
}
static const char *packname(State s,int n){
 return n>0&&n<=COUNT&&n<=12?(char*)(s+0x2e4+(n-1)*60):"内置";
}
#include "prefs.inc"
#include "native.inc"
static void text(State s,int i,int x,int y,int w,const char*t,const U*c){
 if(t!=TXT(i))str(TXT(i),t,30);
 int k=i<=14&&i!=2?i:i>=20?i-5:-1;
 #define paint(ptr,X,Y,W,H,S,R,C) do {if(k<0)label(ptr,X,Y,W,H,S,R,C);else outline(s,k,X,Y,W,H,S,R,TXT(i),C);}while(0)
 if(i==1||i==16||i==2||i==17)paint(L(i),x,y,w,46,1.12f,.892857f,c);
 else if(i==3)paint(L(i),x,y,w,32,.75f,1.33333f,c);
 else if(i==18||i==19)paint(L(i),x,y,w,24,.58f,1.72414f,c);
 else if(i>=4&&i<=8)paint(L(i),x,y,w,32,.78f,1.28205f,c);
 else if(i>=9&&i<=14)paint(L(i),x,y,w,38,.94f,1.06383f,c);
 else paint(L(i),x,y,w,34,.82f,1.21951f,c);
 #undef paint
 if(k<0)API(0x2a1c)(L(i),(W)TXT(i));
 else if(!D->painted||i>=20){label(L(i),0,-160,1,1,1,1,clear);API(0x2a1c)(L(i),(W)"");}
}

// Move existing GPU widgets. No text rasterization in intermediate frames.
static void shift(State s){
 volatile int16_t* xy=(volatile int16_t*)(s+0xa438);
 int y=screeny(yslot(s,-1));
 int moving=0;
 if(y!=xy[5]){
 moving=1;
 POINT(295)[1]=y-1;placeextra(s,295);POINT(296)[1]=y+3;placeextra(s,296);
 xy[5]=y;
 moveoutline(s,3,0,y,1);
 for(int i=22;i<=23;i++){POINT(i)[1]=y+4;placeextra(s,i);}
 }
 for(int r=0;r<5;r++){
  int j=physical(s,r),k=item(s,r);
  y=k<0||k>TOTAL?-160:screeny(yslot(s,r));
  if(xy[2*(13+j)+1]==y)continue;
  moving|=2<<j;
  xy[2*(3+j)+1]=y+29;xy[2*(13+j)+1]=y;xy[2*(8+j)+1]=y;
  moveoutline(s,4+j,0,y,1);
  POINT(j)[1]=k>0?y:-160;placeextra(s,j);

  badgepos(s,j,0,y);

 }
 if(I(0x120)){positions();return;}
 // badgepos already moved both horizontal edges. Move only changed rows.
 for(int j=0;j<6;j++)if(moving&(1<<j)){
  int p=j?7+j:2;
  moveto(P(p),xy[2*p],xy[2*p+1]);

 }
}
// Reuse existing widget geometry, font and ink while moving among like rows.
static int row(State s,int j,int k,int y,int reuse){
 int visible=k>=0&&k<=TOTAL&&k<=18, active=k==SEL&&!D->first&&D->lit;
 const U*c=active?orange:white;
 y=visible?screeny(y):-160;
 int n=k>0&&visible?(k<10?16:25):0;
 int kind=(n?n:3)+(active?32:0)+(visible?64:0);
 int prior=D->rowKind[j];
 if(!visible&&D->painted&&D->mirror==I(0x9c)&&prior==kind&&D->rowItem[j]==k)return 0;
 int fast=reuse&&(prior&~32)==(kind&~32);
 int same=fast&&D->rowItem[j]==k;
 D->rowItem[j]=k;
 if(same&&prior==kind)return 1;
 D->rowKind[j]=kind;
 char *t=TXT(4+j);
 if(!visible)*t=0;
 else if(D->waiting&&k==1)str(t,sample(s,D->pack),4);
 else if(!I(0x84)||!k)str(t,codes[k],5);
 else{
  const char*p=NAME(k),*q=p;
  for(int a=0;a<31&&p[a];a++)if(p[a]==' '&&p[a+1])q=p+a+1;
  str(t,q,4);
 }
 if(fast){
  if(prior!=kind){

   style(P(3+j),c,clear,0);style(P(13+j),c,clear,0);style(P(8+j),c,clear,0);
   for(int a=0;a<5;a++)style(BAR(22+j*6+a),c,clear,0);
   int id=FIRST+2*(4+j)+1;
   if(valid(s,id))label(widget(s,id),18+n,y,75-n,32,.78f,1.28205f,c);
  }
  if(same)return 1;
  if(n&&valid(s,j)){
   number(BUF(j),k,0);
   if(changed(s,29+j,BUF(j)))API(0x2a1c)(FX(j),(W)BUF(j));
  }

  if(changed(s,4+j,t))for(int z=0;z<2;z++){
   int id=FIRST+2*(4+j)+z;
   if(valid(s,id))API(0x2a1c)(widget(s,id),(W)t);
  }
  return 1;
 }
 badge(s,j,y,c,n?n:3);
 box(s,8+j,18,y,n?n:3,32,c,clear);
 badgefill(s,j,n,y);

 indexlabel(s,j,n?k:0,n,y);
 text(s,4+j,18+n,y,75-n,t,c);

 return 0;
}
static void outbank(State s){
 // Rebuild borrowed geometry on the next ordinary list render.
 for(int j=0;j<3;j++)D->rowKind[j]=-1;
 bar(s,105,17,-160,77,34,clear,dark);
 bar(s,275,21,-160,69,26,clear,dark);
 box(s,10,18,-160,75,32,wash,orange);
 style(P(10),wash,orange,3.0f);
 str(TXT(6),displaypack(s,D->old),5);
 text(s,6,18,-160,75,TXT(6),orange);
 for(int j=0;j<2;j++){
  int n=j?16:3;
  badge(s,j,-160,white,n);badgefill(s,j,n,-160);
  box(s,8+j,18,-160,n,32,white,clear);
  indexlabel(s,j,j,j?16:0,-160);
  str(TXT(4+j),j?sample(s,D->old):"原片",4);
  text(s,4+j,18+(j?16:0),-160,j?59:75,TXT(4+j),white);
 }
 bankframe(s,I(0xac08));
}
void render(State s){
 if(D->resumeStep==100)return; // loader redraws before preferences are restored
 initextra(s);
 int edit=MODE==1, a=clip(AXIS,0,5), k=clip(SEL,0,18);
 int x=134;
 // Invalidate after opening, flipping or changing the selected bank.
 int layout=!D->painted||D->mirror!=I(0x9c);
 int full=layout||D->bank!=PACK||D->custom!=I(0x84)||D->packCount!=COUNT;
 int bankChanged=full||D->sliding||D->slide||D->waitingCached!=D->waiting||D->first!=D->firstCached;
 int mode=full||D->edit!=edit,axis=mode||D->axis!=a;
 int list=full||D->selected!=SEL||D->first!=D->firstCached||D->total!=TOTAL||
          D->scrolling||D->dist||D->sliding||D->slide||D->waitingCached!=D->waiting;
 int indicator=axis||D->values[a]!=axisval(s,a);
 int status=mode||D->selected!=SEL||D->off!=I(0x34)||D->values[5]!=axisval(s,5);
 char *d;
 const char*title=displaypack(s,D->first?D->pack:PACK);
 if(layout||!!D->slide!=!!D->sliding)box(s,0,0,CLIP_TOP,D->slide&&!I(0x9c)?113:640,CLIP_BOTTOM-CLIP_TOP,clear,clear);
 if(layout){
 bar(s,130,113,0,1,420,black,clear);

 }
 if(list){
 int py=screeny(yslot(s,-1));
 const U*accent=D->first&&D->lit?orange:white;
 if(bankChanged||py!=-160||POINT(295)[1]!=-161){
 rim(s,263,18,py,75,32,3);
 box(s,2,18,py,75,32,wash,accent);
 style(P(2),wash,accent,3.0f);
 arrows(s,py,accent,full);
 str(TXT(3),title,5);
 text(s,3,18,py,75,TXT(3),accent);
 }
 }
 if(status){
 d=TXT(0);
 if(!k||I(0x34))str(d,"原片 | 关",18);
 else {d=str(d,NAME(k),12);d=str(d," | ",3);str(number(d,axisval(s,5)*10,0),"%",1);}
 box(s,25,404,edit?-160:12,224,38,dim,clear);
 text(s,0,412,edit?-160:13,212,TXT(0),white);
 }
 if(layout){
 text(s,1,x,2,252,"滤镜",white);

 text(s,18,0,-160,1,"",white);
 text(s,19,0,-160,1,"",white);
 }
 if(list){
 if(bankChanged)text(s,2,x,50,252,title,orange);
 int reuse=!bankChanged&&!I(0x118)&&!I(0x120)&&mag(D->dist)==ROW_STEP;
 int moved=0;
 for(int j=D->slide?2:0;j<5;j++)moved|=row(s,physical(s,j),item(s,j),yslot(s,j),reuse);
 if(moved)shift(s);
 }
 if(layout){
 fineframe(s);
 box(s,18,122,356,508,54,clear,clear);
 }
 if(axis)box(s,19,124+78*a+(a==0?2:0),358,a==5?112:a==0?76:78,50,edit?hot:clear,clear);
 for(int i=0;i<6;i++){
  int v=axisval(s,i);
  if(!full&&D->values[i]==v)continue;
  D->values[i]=v;
  d=TXT(9+i);
  if(i<5){if(layout)graphic(s,5+i,125+78*i,364,34,38,icons[i],0,white);}
  else d=str(d,"强度",4);
  if(!v&&i<5&&i!=3)str(d,"±0",3);
  else d=number(d,i==5?v*10:v,i!=3&&i!=5);
  if(i==5)str(d,"%",1);
  text(s,9+i,(i==5?124:159)+i*78,363,i==5?114:43,TXT(9+i),white);
 }
 int low=a==5?1:a==3?0:-9,hi=a==5?10:9;
 int yy=edit?104:-450;
 int fine=edit||D->edit||(full&&(READY&FINE_UI));

 int v=clip(axisval(s,a),low,hi);
 int pitch=low<0?10:20;
 int scaleChanged=mode||((a==5||a==3)?a!=D->axis:(D->axis==5||D->axis==3));
 if(fine&&scaleChanged){
 for(int i=0;i<19;i++){
  int w=i==9&&low<0?23:14;
  bar(s,i,584-w/2,i<=hi-low?yy+i*pitch:-160,w,4,white,black);
 }
 }
 if(mode){
 // Match the touch targets below. The signs keep a dark 1 px edge on bright scenes.
 if(fine){rim(s,269,550,yy-86,68,54,2);rim(s,271,550,yy+196,68,54,2);}
 box(s,22,550,yy-86,68,54,dim,white);
 box(s,23,550,yy+196,68,54,dim,white);
 style(P(22),dim,white,2.0f);style(P(23),dim,white,2.0f);
 box(s,20,567,yy-63,34,8,white,black);
 box(s,21,580,yy-76,8,34,white,black);
 box(s,1,567,yy+219,34,8,white,black);
 if(fine)bar(s,27,580,yy-62,8,6,white,clear);
 }
 const char*msg=D->saveerr?"微调未保存":D->err?BANNER:edit?axes[a]:D->waiting?"OK 载入":"";
 if(changed(s,60,msg)||layout)text(s,15,150,304,360,msg,orange);
 if(full)text(s,16,0,-160,1,"",white);
 if(bankChanged)text(s,17,x+1,50,252,title,orange);
 if(fine&&scaleChanged){
 char top[12],bottom[12];
 if(a==5){str(top,"100",3);str(bottom,"10",2);}
 else{number(top,hi,1);number(bottom,low,0);}
 graphic(s,10,597,yy-14,43,30,0,top,white);
 graphic(s,11,597,yy+166,43,30,0,bottom,white);
 }
 if(fine&&indicator)graphic(s,12,543,yy+(hi-v)*pitch-13,30,30,0x808,0,orange);


 if(mode||bankChanged||(D->selected==0)!=(k==0))graphic(s,18,111,k&&!D->first&&!edit?190:-160,26,28,0x173,0,white);
 if(fine&&indicator){
 int ax=149+78*a+(a==5?18:0);
 graphic(s,20,ax,edit&&v<hi?344:-160,28,22,0x171,0,white);
 graphic(s,21,ax,edit&&v>low?399:-160,28,22,0x170,0,white);
 }

 D->painted=1;D->mirror=I(0x9c);D->bank=PACK;D->custom=I(0x84);D->packCount=COUNT;
 D->edit=edit;D->axis=a;D->selected=SEL;D->firstCached=D->first;D->total=TOTAL;
 D->scrolling=D->dist;D->sliding=D->slide;D->waitingCached=D->waiting;D->off=I(0x34);
 D->bankX[0]=D->bankX[1]=999;
 if(D->slide)outbank(s);
 if(!mode)return;
 box(s,24,0,422,640,58,black,clear);
 text(s,20,24,434,245,edit?"重置":"",white);
 text(s,21,346,434,290,edit?"MENU 返回     ● OK":"MENU 退出     ● OK",white);
}
static void stopscroll(State s){
 endmotion(s);D->lastDir=0;
 D->dist=D->offset=0;D->lit=1;
}
// Count input intervals, never display callbacks. Keep the selected timing
// for the whole step, even when another driver tick arrives in the same ms.
static int cadence(State s,int dir,int cross){
 if(!dir||cross){D->lastDir=0;return 18;}
 W now=NOW,dt=now-D->lastInput;
 int sign=dir>0?1:-1,prev=D->lastDir;
 D->lastDir=sign;D->lastInput=now;
 if(mag(dir)>1)return 8;
 if(!prev||dt>240)return 18;
 return prev==sign&&dt<=90?8:12;
}
static void animate(State s,int dir,int cross){
 // Carry the last painted displacement, including reversals. Never treat
 // a two-row displacement as the special end-to-start wrap path.
 int carry=dir&&!cross&&mag(D->dist)==ROW_STEP&&(COUNTDOWN||LIVE==2)?D->offset:0;
 if(carry&&COUNTDOWN&&sony.frame(CLOCK,0,COUNTDOWN)>=COUNTDOWN)carry=0;
 int start=cross?dir*224:clip(dir*ROW_STEP+carry,-140,140);
 D->dist=cross?start:start>0?ROW_STEP:start<0?-ROW_STEP:0;
 D->startPx=D->offset=start;
 D->lit=1;
 D->stepFrames=cadence(s,dir,cross);
 beginmotion(s,start?(cross?26:D->stepFrames):0);
}
static void pick(State s,int k,int dir){
 if(k<0||k>TOTAL||k>18)return;
 animate(s,dir,D->first&&dir<0);
 D->err=D->first=0;
 D->browsing=1;
 choose(k);
 D->browsing=0;

}
static void browse(State s,int dir){
 D->old=D->pack;
 D->slide=dir;
 I(0xac08)=0;
 D->err=0;
 D->pack=wrap(D->pack+dir,(COUNT?clip(COUNT,0,12):12)+1);
 D->waiting=D->pack!=PACK;
 draw();
 beginmotion(s,18);
}
static int commit(State s,int delta){
 if(D->slide){endmotion(s);D->slide=0;draw();}
 if(!D->waiting){D->err=0;return 1;}
 flush_selection(s);
 if(!COUNT&&D->pack>0&&D->pack<=12){
  int target=D->pack;
  scan();
  int found=0;
  for(int i=1;i<=COUNT&&i<=12;i++)if(indexof(s,i)==target){found=i;break;}
  if(!found){
   D->err=1;D->pack=PACK;D->waiting=0;
   str(BANNER,"未找到滤镜包",14);draw();return 0;
  }
  D->pack=found;
  // Resume on a later UI tick, after the filesystem scan stack unwinds.
  D->resumeStep=delta;
  draw();return 0;
 }
 D->waiting=0;
 if(D->pack<0||D->pack>COUNT||D->pack>12)return 0;
 if(!I(0x84)){copyvals(s+0xab00,s+0x1fc);I(0xab98)=1;}
 D->rc=0;D->saveerr=0;
 I(0x88)=D->pack;
 MODE=2;
 D->resumeStep=100;
 loadpack(D->pack);
 D->resumeStep=0;
 MODE=0;
 D->err=PACK!=D->pack;
 if(D->err){
  D->waiting=1;
  if(D->rc){
   if(D->rc==-12)str(BANNER,"换包资源不足",14);
   else if(D->rc==-16)str(BANNER,"切换繁忙，请重试",18);
   else number(str(BANNER,"换包失败 ",10),clip(D->rc,-99,99),0);
  }
 }else if(I(0x84))prefs(s,0);
 else if(I(0xab98))copyvals(s+0x1fc,s+0xab00);
 draw();return !D->err;
}
static void enter(State s,int a){
 if(SEL<=0||SEL>TOTAL||SEL>18||D->waiting)return;
 flush_selection(s);
 stopscroll(s);
 D->first=0;D->err=D->dirty=D->saveerr=0;AXIS=a;
 D->previous=*(volatile int*)(s+0x1fc+SEL*8);
 D->held=*(volatile int*)(s+0x200+SEL*8);
 tune();
}
static void close_picker(State s){stopscroll(s);D->slide=0;flush_selection(s);show(0);}
static void back(State s,int undo){
 if(MODE!=1){D->waiting=0;close_picker(s);return;}
 if(!undo&&D->dirty) prefs(s,1);
 MODE=0;
 if(undo&&SEL>0&&SEL<=18){
  *(volatile int*)(s+0x1fc+SEL*8)=D->previous;
  *(volatile int*)(s+0x200+SEL*8)=D->held;
  choose(SEL);
 }else draw();
}
static void step(State s,int d){
 if(!commit(s,d))return;
 if(D->first){
  pick(s,d>0?0:TOTAL,d);return;
 }
 if((SEL==0&&d<0)||(SEL==TOTAL&&d>0)){
  animate(s,d,d>0);D->first=1;D->pack=PACK;D->err=0;draw();return;
 }
 pick(s,SEL+d,d);
}
static void group(State s,int d){
 if(!SEL)return;
 int k=SEL;
 if(!I(0x84)&&TOTAL>=17){
  int g=k<=8?0:k<=16?1:2;
  g=wrap(g+d,3);k=g==0?1:g==1?9:17;
 }else{
  int count=(TOTAL+4)/5;
  k=wrap((k-1)/5+d,count)*5+1;
 }
 pick(s,k,0);
}
void opened(void){
 State s=core+68680;
 endmotion(s);flush_selection(s);
 volatile int *q=(volatile int*)D;
 for(unsigned i=0;i<sizeof(UI)/4;i++)q[i]=0;
 D->pack=PACK;MODE=0;D->lit=1;
 draw();
}
// Keep the separate wrap trajectory.
typedef struct {float x,y;} Point;
extern __attribute__((visibility("hidden"))) Point (*const native_pos)(Point,Point,U,U);
// Dynamic steps use the GEN_FlexItemMove trajectory. The byte overload calls the
// same native integer interpolator as its float overload (range 0..140).
static int list_px(State s,int distance,W ms){
 if(ms>=300)return 0;
 if(LIVE==2)return (distance*(300-ms)+299)/300;
 int px=sony.frame(CLOCK,distance,0);
 return px>0&&px<=distance?px:1;
}
void keys(State s,W now){
 int menu=I(0x74),ok=I(0x70),ud=I(0x48),lr=I(0x4c),wheel=I(0x6c);
 I(0x74)=I(0x70)=I(0x48)=I(0x4c)=I(0x6c)=0;
 if(TOUCH&&!D->cancel&&(D->hit==30||D->hit==31)){
  if(menu||ok||lr||ud||wheel||I(0x50)||MODE!=1||AXIS!=D->pressedAxis)D->cancel=1;
  else if(now-D->pressed>=450){
   D->cancel=1;
   int a=AXIS,limit=D->hit==30?(a==5?10:9):(a==5?1:a==3?0:-9);
   int delta=limit-axisval(s,a);
   if(delta)adjust(a,delta);
  }
 }
 if(!ud&&!wheel&&!lr&&!menu&&!ok&&!TOUCH&&!D->dist&&!D->slide&&
    D->pendingSave&&now-D->saveAt>=350)flush_selection(s);
 if(D->resumeStep){
  if(!menu&&!ok&&!ud&&!wheel&&!lr&&!TOUCH)ud=D->resumeStep;
  D->resumeStep=0;
 }
 if(I(0x50)){D->slide=0;I(0x50)=0;if(MODE==1)back(s,0);close_picker(s);return;}
 if(menu){D->slide=0;back(s,1);return;}
 if(D->slide&&!lr&&!ok&&!ud&&!wheel)slidebank(s);

 if(ok){
  if(MODE==1)back(s,0);
  else if(D->first)step(s,1);
  else if(SEL)enter(s,clip(AXIS,0,5));
  else close_picker(s);
  return;
 }
 if(MODE==1){
  if(lr){if(AXIS+lr<0){back(s,0);return;}AXIS=wrap(AXIS+clip(lr,-6,6),6);draw();}
  if(ud||wheel)adjust(AXIS,clip(wheel?wheel:-ud,-9,9));
 }else if(lr){
  if(D->first){stopscroll(s);browse(s,lr>0?1:-1);}else if(lr>0)enter(s,0);else group(s,-1);
 }else if(ud||wheel){
  int d=clip(ud?ud:wheel,-18,18);
  if(mag(d)==1)step(s,d);
  else if(commit(s,d)){
   int k=wrap((D->first?0:SEL+1)+d,TOTAL+2);
   if(!k){stopscroll(s);D->first=1;D->pack=PACK;draw();}
   else pick(s,k-1,mag(d)==2&&k-1==cursor(s)+d?d:0);
  }
 }
 if(D->dist&&!I(0x118)){
  // The native frame index selects the corresponding point on each path.
  static const U loop[]={224,204,184,164,144,124,104,84,68,54,44,36,31,27,24,22,20,18,16,14,12,10,8,6,4,2,0};

  int cross=mag(D->dist)>ROW_STEP;
  W elapsed=progress(s,now,cross?434:300);
  int left=0;
  if(!cross)left=list_px(s,mag(D->startPx),elapsed);
  else if(elapsed<434){
   W phase=elapsed*60,index=phase/1000;
   if(index<26){
    Point pt=native_pos((Point){loop[index],0},(Point){loop[index+1],0},
                        (phase%1000)/4,250);
    if(pt.x>=0&&pt.x<=224)left=(int)(pt.x+.499f);
   }
  }
  int offset=D->dist>0?left:-left;
  int oldLead=lead(s);
  if(!left){endmotion(s);D->dist=D->offset=0;D->lit=1;if(cross||oldLead)draw();else {shift(s);D->scrolling=0;}}
  else if(offset!=D->offset){
   D->offset=offset;
   if(lead(s)!=oldLead)draw();else shift(s);
  }
 }
}
static int target(State s,int x,int y){
 if(D->waiting&&y>=292&&y<350&&x>=190&&x<450)return 47;
 if(y>=422)return x>=510?41:x>=345?40:MODE==1&&x<175?42:-1;
 if(y>=356&&y<416&&x>=120)return 20+clip((x-123)/78,0,5);
 if(MODE==1){
  if(x<110&&y>=155&&y<260)return 41;
  if(x>=550&&x<618){
   if(y>=18&&y<72)return 30;
   if(y>=300&&y<354)return 31;
  }
  if(x>=535&&y>=91&&y<298)return 32;
  return -1;
 }
 if(x>113)return D->waiting?-1:41;
 if(y<32)return 45;
 if(y>=383)return 46;
 if(D->dist)return -1;
 int top=ROW_CENTER-2*ROW_STEP-ROW_STEP/2;
 if(y<top||y>=top+5*ROW_STEP)return -1;
 int j=(y-top)/ROW_STEP;
 int k=item(s,j);
 if(k< -1||k>TOTAL||mag(y-(ROW_CENTER+(j-2)*ROW_STEP))>29)return -1;
 if(D->waiting&&k>0)return -1;
 return k==-1?(x<56?43:44):k;
}
static void slider(State s,int y){
 int lo=AXIS==5?1:AXIS==3?0:-9;
 int hi=AXIS==5?10:9;
 int v=hi-(clip(y-106,0,180)*(hi-lo)+90)/180;
 if(v!=axisval(s,AXIS))adjust(AXIS,v-axisval(s,AXIS));
}
void finger(State s,int x,int y){
 if(I(0x9c))x=640-x;
 if(!TOUCH){
  TOUCH=1;D->x=x;D->y=y;D->cancel=0;D->hit=target(s,x,y);D->pressed=NOW;D->pressedAxis=AXIS;
 }else{
  int dy=y-D->y,dx=x-D->x;
  if(mag(dy)>9||mag(dx)>9)D->cancel=1;
  if((D->hit==30||D->hit==31)&&target(s,x,y)!=D->hit)D->cancel=1;
  if((D->hit==-1||(D->hit>=0&&(D->hit<=18||D->hit==43||D->hit==44)))&&D->x<=113&&MODE==0&&mag(dy)>=34&&mag(dy)>mag(dx)){
   step(s,dy>0?-1:1);D->y=y;
  }
 }
 if(D->hit==32&&MODE==1)slider(s,y);
}
void release_touch(State s){
 if(!TOUCH)return;
 TOUCH=0;
 if(D->cancel)return;
 int h=D->hit;
 if(h<0)return;
 if(h<19){
  if(commit(s,h+1))pick(s,h,0);
 }else if(h>=20&&h<26){
  if(D->waiting)return;
  if(MODE==1){AXIS=h-20;draw();}else enter(s,h-20);
 }else if(h==30||h==31){if(MODE==1)adjust(AXIS,h==30?1:-1);}
 else if(h==40)back(s,1);
 else if(h==41||h==47){if(MODE==1)back(s,0);else if(D->first)step(s,1);else close_picker(s);}
 else if(h==42&&MODE==1)action(29);
 else if(h==43||h==44){D->first=1;stopscroll(s);browse(s,h==43?-1:1);}
 else if(h==45||h==46)step(s,h==45?-1:1);
}
