// Keep position records outside the picker's event and preference buffers.
#define POINT(i) ((volatile short*)(s+0x3e800+(i)*4))
#define NB 280
#define FIRST (32+NB)
#define LIMIT (FIRST+29*2)
#define BUF(i) ((char*)(s+0x2fa00+(i)*48))
#define HALO(i) ((void*)(s+0x30000+(i)*1024))
_Static_assert(0x14000+221*512==0x2fa00 && 0x2fa00+32*48==0x30000,"panel buffers");
_Static_assert(0x30000+58*1024<=0x3e800 && 0x3e800+LIMIT*4<=0x3f000,"outline positions");
_Static_assert(0x3f000+LIMIT<=0x3f400 && 0x40000+(NB-221)*512<=0x48000,"panel bounds");
static const U dark[]={0,0,0,255};
static void *widget(State s,int i){
 return i<32?FX(i):i<FIRST?BAR(i-32):HALO(i-FIRST);
}
static int valid(State s,int i){return !s[0x3f000+i];}
static int childrow(int b){
 if(b>=103&&b<110)return b-103;
 if(b>=193&&b<221)return (b-193)/4;
 if(b>=221&&b<263)return (b-221)/6;
 if(b>=273&&b<280)return b-273;
 if(b>=22&&b<=62&&(b-22)%6<5)return (b-22)/6;
 if(b==20||b==45)return 5;
 if(b==21||b==51)return 6;
 return -1;
}
// Sparse IDs preserve the original drawing order without constructing retired widgets.
static int used(int i){
 if(i<32)return i<5||(i>=12&&i<=15)||i==19||i==22||i==23;
 if(i>=FIRST)return (i-FIRST)/2!=2;
 int b=i-32;
 return (b<63&&b!=33)||(b>=103&&b<=130)||(b>=193&&b<=266)||b>=269;
}
static int slot(int i){
 switch(i){
 case 16:return 24;case 17:return 25;case 18:return 26;
 case 20:return 27;case 21:return 28;
 default:return i>=5&&i<=11?12+i:-1;
 }
}
// Star silhouettes precede their white faces. Extra bold strokes come last.
static int order(int n){
 if(n<NB-193)return 32+193+n;
 if(n<NB)return 32+n-(NB-193);
 if(n<NB+58)return FIRST+n-NB;
 return n-NB-58;
}
enum { BASE_UI=1, FINE_UI=2, BANK_UI=4 };
static int family(int i){
 if(i<32)return i==12?FINE_UI:i==15||i==19?BANK_UI:BASE_UI;
 if(i>=FIRST){
  int k=(i-FIRST)/2;
  return k==22||k==23||k>=27?FINE_UI:k==24||k==25?BANK_UI:BASE_UI;
 }
 int b=i-32;
 if(b<=18||b==27||(b>=269&&b<=272))return FINE_UI;
 if(childrow(b)>=5||b==19||b==39||b==57||b==265||b==266)return BANK_UI;
 return BASE_UI;
}
typedef void (*ClipOp)(void*,W);
extern __attribute__((visibility("hidden"))) ClipOp const clip_parent[];
static int in_list(int i){
 if(i<32)return i<5||i==22||i==23;
 if(i>=FIRST)return i>=FIRST+6&&i<FIRST+18;
 int b=i-32;
 return (b>=22&&b<=50&&(b-22)%6<5)||(b>=103&&b<=107)||
   (b>=193&&b<=212)||(b>=221&&b<=250)||b==263||b==264||(b>=273&&b<=277);
}
static void initextra(State s){
 int add=(BASE_UI|(MODE==1?FINE_UI:0)|(D->slide?BANK_UI:0))&~READY;
 if(!add)return;
 if(!READY){
  I(0xac08)=0;
  box(s,0,0,CLIP_TOP,640,CLIP_BOTTOM-CLIP_TOP,clear,clear);
  clip_parent[1](P(0),0);
  for(int k=2;k<=17;k++)clip_parent[0](P(k),(W)P(0));
 }
 for(int n=0;n<LIMIT;n++){
  int i=order(n),islabel=i<32||i>=FIRST;
  if(!used(i)||!(family(i)&add)){if(READY)continue;s[0x3f000+i]=1;POINT(i)[1]=-160;continue;}
  void *p=widget(s,i);
  s[0x3f000+i]=0;
  for(int j=0;j<(islabel?256:128);j++)((volatile W*)p)[j]=0;
  API(islabel?0x6de8:0x6e44)(p,0);
  if(islabel){
   int k=(i-FIRST)/2;
   s[0x3f400+48*(i<32?29+i:k)]=255;
   int icon=i<32?((i>=5&&i<=9)||(i>=12&&i<=14)||i==18||i>=20):
            ((k>=17&&k<=21)||k>=26);
   W font=icon?0x02066005:0x02076000;
   volatile W *a=(volatile W*)((U*)p+0x2b4);
   W align=i>=FIRST&&k==1?0x02066025:0x02066026;
   a[0]=font;a[1]=0x0207a00f;a[2]=0x0207a000;a[3]=align;a[4]=0x02076002;a[5]=~0u;
   API(0x6e5c)(p,font);
   API(0x6df8)(p,align);API(0x6dfc)(p,1);
   if(!*(volatile W*)((U*)p+0x1f4)){s[0x3f000+i]=1;continue;}
  }
  API(0x6e48)(p,(W)(s+0x148));
  if(in_list(i))clip_parent[0](p,(W)P(0));
  POINT(i)[0]=0;POINT(i)[1]=-160;
  float off[2]={0,-160};API(0x608)(p,(W)off);
 }
 READY|=add;
}
void disposeextra(void){
 State s=core+68680;
 releaseclock(s);
 if(READY){
  flush_selection(s);
  int live=READY;READY=0;
  for(int n=LIMIT-1;n>=0;n--){
   int i=order(n);if(!used(i)||!(family(i)&live))continue;API(i<32||i>=FIRST?0x6604:0x65ec)(widget(s,i),0);
  }
 }
}
static void moveto(void*p,int x,int y){
 float pt[2]={x,y};API(0x608)(p,(W)pt);
}
static void anchor(State s,int i,int x,int y,int w){
 if(I(0x9c)&&x>=0)x=640-x-w;
 POINT(i)[0]=x;POINT(i)[1]=y;
}
static void placeextra(State s,int i){
 if(!valid(s,i))return;
 int x=POINT(i)[0],y=POINT(i)[1];
 moveto(widget(s,i),x+(x<300?-I(0x120):I(0x120)),y);
}
void extra_slide(void){
 State s=core+68680;
 positions();
 if(READY)for(int i=0;i<LIMIT;i++)if(POINT(i)[1]>-100)placeextra(s,i);
}
static const signed char ox[]={1,0},oy[]={1,0};
// Compare actual UTF-8 bytes per reusable label, independent of recycled row IDs.
_Static_assert(0x3f400+61*48<=0x40000,"text cache");
static int changed(State s,int k,const char*t){
 volatile U*old=s+0x3f400+k*48;
 int diff=!D->painted;
 for(int i=0;i<48;i++){
  U c=t[i];
  if(old[i]!=c){old[i]=c;diff=1;}
  if(!c)break;
 }
 return diff;
}
static void outline(State s,int k,int x,int y,int w,int h,float scale,float inv,const char*t,const U*c){
 if(k<0)return;
 int submit=changed(s,k,t);
 for(int j=0;j<2;j++){
  int i=FIRST+2*k+j;
  if(!valid(s,i))continue;
  int xx=x+ox[j],yy=y+oy[j];
  anchor(s,i,xx,yy,w);
  label(widget(s,i),xx,yy,w,h,scale,inv,j==1?c:dark);
  if(submit)API(0x2a1c)(widget(s,i),(W)t);
 }
}
static void moveoutline(State s,int k,int x,int y,int save){
 for(int j=0;j<2;j++){
  int i=FIRST+2*k+j;
  if(!valid(s,i))continue;
  if(save){POINT(i)[1]=y+oy[j];placeextra(s,i);}
  else moveto(widget(s,i),x+(I(0x9c)?-ox[j]:ox[j]),y+oy[j]);
 }
}
