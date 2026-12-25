// A stock WidgetCmnAnimate, owned by the filter layer. No app callbacks.
// The firmware advances it from onAnimate; the existing UI tick consumes the
// latest frame. The plug-in owns the row pool and never drives a second clock.
typedef struct {
 void (*ctor)(void*);
 void (*init)(void*,int,W,W);
 void (*start)(void*,int);
 U (*frame)(void*,U,U);
 void (*stop)(void*,W);
 void (*destroy)(void*);
} AnimApi;
extern __attribute__((visibility("hidden"))) const AnimApi sony;
#define CLOCK ((void*)(s+0x47800))
#define LIVE I(0x47c00)
#define COUNTDOWN I(0x47c04)
#define LAST_FRAME I(0x47c08)
#define LAST_CHANGE I(0x47c0c)
_Static_assert(0x40000+59*512<=0x47800 && 0x47c10<=0x48000,"animation storage");
static void endmotion(State s){
 if(COUNTDOWN){
  COUNTDOWN=0;
  sony.stop(CLOCK,0);
 }
}
static void releaseclock(State s){
 if(!LIVE)return;
 endmotion(s);
 sony.destroy(CLOCK);
 LIVE=0;
}
static void beginmotion(State s,int frames){
 endmotion(s);
 if(!frames)return;
 if(LIVE==2){LAST_CHANGE=NOW;return;}
 if(!LIVE){
  for(int i=0;i<256;i++)((volatile W*)CLOCK)[i]=0;
  sony.ctor(CLOCK);
  API(0x6e48)(CLOCK,(W)(s+0x148));
  LIVE=1;
 }
 LAST_FRAME=0;LAST_CHANGE=NOW;
 COUNTDOWN=frames;
 sony.init(CLOCK,1,0,frames);
 sony.start(CLOCK,1);
}
// A stopped layer must never leave the picker stuck between two selections.
static W progress(State s,W now,W duration){
 int n=COUNTDOWN;
 if(LIVE==2){
  W dt=now-(W)LAST_CHANGE;
  if(dt>0x7fffffffU)return 0;
  if(dt>=duration)return duration;
  if(duration==300){
   if(D->stepFrames==8)dt=(dt*9)/4;
   else if(D->stepFrames==12)dt=(dt*3)/2;
  }
  return dt<duration?dt:duration;
 }
 if(!n)return duration;
 int f=sony.frame(CLOCK,0,n);
 if(f>=n||f<LAST_FRAME)return duration;
 if(f!=LAST_FRAME){LAST_FRAME=f;LAST_CHANGE=now;}
 else if(now-(W)LAST_CHANGE>=150&&now-(W)LAST_CHANGE<0x80000000U){
  // End native playback before using elapsed time on subsequent moves.
  endmotion(s);LIVE=2;return duration;
 }
 if(duration==288)return f*16;
 if(n==26)return (f*434+13)/26;
 // Ordinary rows read the pixel position from the native clock directly.
 return 0;
}
