// The built-in bank keeps its original preference file. SD banks get separate
// files because equal-sized bundles may have the same catalog CRC.
extern void stocksave(void);
extern int swapstock(const U*,int,W);
int swaprecord(const U*buf,int n,W digest){
 State s=core+68680;
 int rc=swapstock(buf,n,digest);
 D->rc=rc;
 return rc;
}
static int io(int nr,long a,long b,long c){
 register long r0 asm("r0")=a,r1 asm("r1")=b,r2 asm("r2")=c,r7 asm("r7")=nr;
 asm volatile("svc 0":"+r"(r0):"r"(r1),"r"(r2),"r"(r7):"cc","memory");
 return r0;
}
typedef struct {W id,digest,count;U values[152];W check;} Bank;
static W hash(W h,const volatile U*p,int n){
 while(n--)h=(h^*p++)*16777619u;
 return h;
}
static void copyvals(volatile U*to,const volatile U*from){
 for(int i=0;i<152;i++)to[i]=from[i];
}
static void prefs(State s,int write){
 if(!I(0x84)||PACK<1||PACK>12||PACK>COUNT)return;
 char path[48];char *p=str(path,"/setting/a7c_boot/look_",28);
 const char *name=packname(s,PACK);
 W id=2166136261u;
 for(int i=0;i<32&&name[i];i++)id=hash(id,(const U*)name+i,1);
 for(int j=28;j>=0;j-=4)*p++="0123456789abcdef"[(id>>j)&15];
 str(p,".cfg",4);
 Bank b;
 const char*tmp="/setting/a7c_boot/look_sd.new";
 int fd=io(5,(long)(write?tmp:path),write?0x241:0,0644);
 if(fd<0){if(write)D->saveerr=1;return;}
 if(write){
  b.id=id;b.digest=I(0x78);b.count=TOTAL;
  copyvals(b.values,s+0x1fc);
  b.check=hash(2166136261u,(U*)&b,sizeof b-4);
  int ok=io(4,fd,(long)&b,sizeof b)==sizeof b&&io(118,fd,0,0)==0;
  D->saveerr=io(6,fd,0,0)||!ok||io(38,(long)tmp,(long)path,0);
 }else{
  int n=io(3,fd,(long)&b,sizeof b);io(6,fd,0,0);
  if(n==sizeof b&&b.id==id&&b.digest==(W)I(0x78)&&b.count==(W)TOTAL&&
     b.check==hash(2166136261u,(U*)&b,sizeof b-4))copyvals(s+0x1fc,b.values);
 }
}
// Only coalesce live built-in browsing. Tune and SD paths keep their own lifetimes.
static void flush_selection(State s){
 if(!D->pendingSave)return;
 D->pendingSave=0;
 if(!I(0x84))stocksave();
}
void savebank(void){
 State s=core+68680;
 if(!I(0x84)){
  if(D->browsing){D->pendingSave=1;D->saveAt=NOW;}
  else {D->pendingSave=0;stocksave();}
 }else if(MODE==1)D->dirty=1;
}
