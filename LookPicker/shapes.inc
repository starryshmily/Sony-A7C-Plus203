// Stock DI navigation glyphs. Only the horizontal pair follows the bank row.
static void arrows(State s,int py,const U*c,int full){
 graphic(s,22,0,py+4,18,24,0x172,0,c);
 graphic(s,23,94,py+4,18,24,0x173,0,c);
 if(full){
  graphic(s,13,43,12,26,24,0x06a,0,white);
  graphic(s,14,43,382,26,24,0x06b,0,white);
 }
}
// Match the dark 0x222 stock numeral with a live firmware label.
static const U numeral[]={34,34,34,255},wash[]={0,0,0,48};
static void badgefill(State s,int j,int n,int y){
 int left=n?n:3;
 bar(s,103+j,18+left,y+4,71-left,24,wash,clear);
}
static void indexlabel(State s,int j,int k,int w,int y){
 char t[8];number(t,k,0);
 graphic(s,j,18,w?y:-160,w?w:16,32,0,w?t:"",numeral);
}
static void rim(State s,int i,int x,int y,int w,int h,int thickness){
 bar(s,i,x-1,y-1,w+2,h+2,clear,dark);
 bar(s,i+1,x+thickness,y+thickness,w-2*thickness,h-2*thickness,clear,dark);
}
static void rails(State s,int j,int y,int left){
 bar(s,273+j,17,y,1,32,dark,clear);
 int i=221+j*6;
 for(int k=0;k<2;k++){
  bar(s,i+k,17,y+(k?32:-1),k?77:67,1,dark,clear);
  bar(s,i+2+k,18+left,y+(k?28:3),(k?72:65)-left,1,dark,clear);
  bar(s,i+4+k,k?93:89,y+13,1,16,dark,clear);
 }
}
static void railpos(State s,int j,int dx,int y){
 int side=32+273+j;
 if(!dx&&j<5)POINT(side)[1]=y;
 moveto(widget(s,side),POINT(side)[0]+(I(0x9c)?-dx:dx),y);
 int start=32+221+j*6;
 for(int i=0;i<6;i++){
  static const signed char off[]={-1,32,3,28,13,13};
  int k=start+i;
  if(!dx&&j<5)POINT(k)[1]=y+off[i];
  moveto(widget(s,k),POINT(k)[0]+(I(0x9c)?-dx:dx),y+off[i]);
 }
}
// A single black contour with 7px radii. Keep the centre clear for live view.
static void fineframe(State s){
 static const U arc[][4]={{4,1,3,1},{3,2,1,1},{2,3,1,1},{1,4,1,3}};
 for(int b=0;b<2;b++){
  bar(s,110+b,129,b?409:356,494,1,dark,clear);
  bar(s,112+b,b?629:122,363,1,40,dark,clear);
  for(int r=0;r<2;r++)for(int j=0;j<4;j++){
   const U*t=arc[j];
   bar(s,114+8*b+4*r+j,r?630-t[0]-t[2]:122+t[0],
       b?410-t[1]-t[3]:356+t[1],t[2],t[3],dark,clear);
  }
 }
}
