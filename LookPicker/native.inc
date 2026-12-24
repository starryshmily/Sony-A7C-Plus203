// The stock layer owns all of these widgets. Use the same relocated calls as the picker.
#define FX(i) ((void*)(s+0xc000+(i)*1024))
#define BAR(i) ((void*)(s+((i)<221?0x14000+(i)*512:0x40000+((i)-221)*512)))
#define API(at) ((void(*)(void*,W))(*(W*)(core+(at))))
#define READY I(0xac00)
#include "timeline.inc"
#include "outline.inc"
static void graphic(State s,int i,int x,int y,int w,int h,int cp,const char*name,const U*ink){
 if(slot(i)<0&&!valid(s,i))return;
 char *b=BUF(i);
 if(name)str(b,name,10);
 else if(!cp)b[0]=0;
 else {b[0]=0xee;b[1]=0x80|((cp>>6)&63);b[2]=0x80|(cp&63);b[3]=0;}
 int k=slot(i);
 if(k>=0){
  float scale=i==16||i==17?.78f:i<10?1.0f:.77f;
  float inv=i==16||i==17?1.28205f:i<10?1.0f:1.2987f;
  outline(s,k,x,y,w,h,scale,inv,b,ink);
  return;
 }
 anchor(s,i,x,y,w);
 if(i<5||i==19)label(FX(i),x,y,w,h,w<20?.84f:.74f,w<20?1.19048f:1.35135f,ink);
 else if(i>=27||i==16||i==17)label(FX(i),x,y,w,h,.78f,1.28205f,ink);
 else if(i>=5&&i<10)label(FX(i),x,y,w,h,1.0f,1.0f,ink);
 else if(h<21)label(FX(i),x,y,w,h,.57f,1.75439f,ink);
 else label(FX(i),x,y,w,h,.77f,1.2987f,ink);
 if(changed(s,29+i,b))API(0x2a1c)(FX(i),(W)b);

}
static void bar(State s,int i,int x,int y,int w,int h,const U*fill,const U*edge){
 anchor(s,i+32,x,y,w);
 panel(BAR(i),x,y,w,h);style(BAR(i),fill,edge,edge==clear?0.0f:1.0f);
}
#include "shapes.inc"
#include "packs.inc"
static int matches(const char *src,const char *base){
 for(int i=0;i<32;i++){
  U c=src[i];if(c=='.'||!c)return !base[i];
  if(c>='A'&&c<='Z')c+=32;
  if(c!=base[i])return 0;
 }
 return 0;
}
static int indexof(State s,int n){
 if(n<=0||n>12)return 0;
 if(!COUNT)return n;
 for(int i=1;i<=12;i++)if(matches(packname(s,n),packs[i][0]))return i;
 return -1;
}
static const char*displaypack(State s,int n){
 int i=indexof(s,n);
 return i<0?packname(s,n):packs[i][0];
}
static const char*sample(State s,int n){
 int i=indexof(s,n);
 return i<0?packname(s,n):packs[i][2];
}
#include "style.inc"
static void artpart(State s,int j,int i,int y,const U*c){
 const signed char *r=art[i];
 int x=18+r[0];
 if(i>=3)bar(s,193+j*4+i-3,x-1,y+r[1]-1,r[2]+2,r[3]+2,dark,clear);
 if(j<5&&i<2)box(s,(i?13:3)+j,x,y+r[1],r[2],r[3],c,clear);
 else bar(s,i==0?15+j:i==1?(j==5?45:51):22+j*6+i-2,x,y+r[1],r[2],r[3],c,clear);
}
static void badge(State s,int j,int y,const U*c,int left){
 rails(s,j,y,left);
 for(int i=0;i<7;i++)artpart(s,j,i,y,c);
}
static void badgepos(State s,int j,int dx,int y){
 railpos(s,j,dx,y);
 int id=32+103+j;
 if(j<5&&!dx)POINT(id)[1]=y+4;
 moveto(BAR(103+j),POINT(id)[0]+(I(0x9c)?-dx:dx),y+4);
 for(int i=0;i<7;i++){
  const signed char *r=art[i];
  int x=18+r[0]+dx;
  void *p=j<5&&i<2?P((i?13:3)+j):BAR(i==0?15+j:i==1?(j==5?45:51):22+j*6+i-2);
  int xx=I(0x9c)?640-x-r[2]:x;
  moveto(p,xx,y+r[1]);
  if(i>=3)moveto(BAR(193+j*4+i-3),xx-1,y+r[1]-1);
  if(j<5&&!dx&&i>=2){
   POINT(32+22+j*6+i-2)[1]=y+r[1];
   if(i>=3)POINT(32+193+j*4+i-3)[1]=y+r[1]-1;
  }
 }
}
static void movebank(State s,int x,int old){
 // One transition to hidden, no further work until the column re-enters.
 int key=(18+x>=113||18+x+75<=0)?998:x;
 if(D->bankX[old]==key)return;
 D->bankX[old]=key;
 for(int i=0;i<3;i++){
  int y=190+i*ROW_STEP-(old?0:CLIP_TOP),w=75;
  int a=18+x;
  if(a>=113||a+w<=0)y=-160;
  int n=i==2?16:3;
  if(I(0x9c))a=640-w-a;
  if(!i){
   moveto(old?BAR(19):P(2),a,y);
   moveto(BAR(old?265:263),a-1,y-1);
   moveto(BAR(old?266:264),a+3,y+3);
  }
  else {
   badgepos(s,old?4+i:2+i,x,y);
   int b=I(0x9c)?a+w-n:a;
   moveto(old?BAR(i==2?57:39):P(10+i),b,y);
   if(i==2)moveto(FX(old?19:4),b,y);
  }
  if(!old||i)moveoutline(s,old?23+i:i?6+i:3,a+(i==2&&!I(0x9c)?16:0),y,0);
  if(old&&!i)moveto(FX(15),a,y);
 }
}
static void slidebank(State s){
 if(!D->slide)return;
 W t=progress(s,NOW,185);
 if(t>=185){endmotion(s);D->slide=0;draw();return;}
 int remain=185-t;
 int x=(remain*remain*116+17112)/34225;
 movebank(s,(x-116)*D->slide,1);
 movebank(s,x*D->slide,0);
}
static void outbank(State s){

 if(!D->slide&&!I(0xac08))return;
 I(0xac08)=D->slide;
 bar(s,57,18,-160,16,32,white,clear);
 bar(s,39,18,-160,3,32,white,clear);
 indexlabel(s,19,1,16,-160);
 for(int i=0;i<3;i++){
  int w=75,y=-160;
  if(!i){rim(s,265,18,y,w,32,3);bar(s,19,18,y,w,32,wash,orange);style(BAR(19),wash,orange,3.0f);}
  else {badge(s,i+4,y,white,i==2?16:3);badgefill(s,i+4,i==2?16:0,y);}
  char tmp[48];const char *v=i==1?"原片":sample(s,D->old);
  if(!i){str(tmp,displaypack(s,D->old),5);v=tmp;}
  else if(i==2){str(tmp,v,4);v=tmp;}
  graphic(s,15+i,18+(i==2?16:0),y,i==2?59:w,32,0,v,i?white:orange);
 }
}
