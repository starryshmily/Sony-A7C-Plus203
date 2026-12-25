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
 return i<0?packname(s,n):packs[i][1];
}
#include "style.inc"
static void artpart(State s,int j,int i,int y,const U*c){
 const signed char *r=art[i];
 int x=18+r[0];
 if(i>=3)bar(s,193+j*4+i-3,x-1,y+r[1]-1,r[2]+2,r[3]+2,dark,clear);
 if(i<2)box(s,(i?13:3)+j,x,y+r[1],r[2],r[3],c,clear);
 else bar(s,22+j*6+i-2,x,y+r[1],r[2],r[3],c,clear);
}
static void badge(State s,int j,int y,const U*c,int left){
 rails(s,j,y,left);
 for(int i=0;i<7;i++)artpart(s,j,i,y,c);
}
static void badgepos(State s,int j,int dx,int y){
 railpos(s,j,dx,y);
 int id=32+103+j;
 if(!dx)POINT(id)[1]=y+4;
 moveto(BAR(103+j),POINT(id)[0]+(I(0x9c)?-dx:dx),y+4);
 for(int i=0;i<7;i++){
  const signed char *r=art[i];
  int x=18+r[0]+dx;
  void *p=i<2?P((i?13:3)+j):BAR(22+j*6+i-2);
  int xx=I(0x9c)?640-x-r[2]:x;
  moveto(p,xx,y+r[1]);
  if(i>=3)moveto(BAR(193+j*4+i-3),xx-1,y+r[1]-1);
  if(!dx&&i>=2){
   POINT(32+22+j*6+i-2)[1]=y+r[1];
   if(i>=3)POINT(32+193+j*4+i-3)[1]=y+r[1]-1;
  }
 }
}
// While the cursor is on the bank row, slots 0..2 are above the
// viewport. Borrow those slots for the outgoing column; never allocate
// or attach a widget while handling left/right.
static void movebank(State s,int x,int old){
 int a=18+x,hidden=a>=113||a+80<=0;
 int key=hidden?998:x;
 if(D->bankX[old]==key)return;
 D->bankX[old]=key;
 if(I(0x9c))a=640-75-a;
 for(int i=0;i<3;i++){
  int y=hidden?-160:190+i*ROW_STEP-CLIP_TOP;
  int j=old?(i?i-1:2):i+2;
  if(!i){
   moveto(old?P(10):P(2),a,y);
   moveto(BAR(old?105:263),a-1,y-1);
   moveto(BAR(old?275:264),a+3,y+3);
  }else{
   badgepos(s,j,x,y);
   int b=I(0x9c)?a+75-(i==2?16:3):a;
   moveto(P(8+j),b,y);
   if(i==2&&valid(s,j))moveto(FX(j),b,y);
  }
  moveoutline(s,!old&&!i?3:4+j,a+(i==2&&!I(0x9c)?16:0),y,0);
 }
}
static void bankframe(State s,int f){
 static const U path[]={0,1,4,9,15,22,30,39,48,58,68,77,86,94,101,107,112,115,116};
 int x=path[f]*D->slide;
 movebank(s,-x,1);
 movebank(s,116*D->slide-x,0);
}
static void slidebank(State s){
 // Bound skipped poses even if the first UI poll misses native ticks.
 int f=progress(s,NOW,288)/16;
 int last=I(0xac08);
 if(f<=last)return;
 if(f>last+3)f=last+3;
 I(0xac08)=f;
 if(f==18){endmotion(s);D->slide=0;draw();return;}
 bankframe(s,f);
}
