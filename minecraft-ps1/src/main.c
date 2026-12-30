#include <sys/types.h>
#include <stdint.h>
#include <psxgpu.h>
#include <psxpad.h>
#include <psxetc.h>

#define SW 320
#define SH 240
#define OT 128
#define PKT 8192
#define N 12

typedef struct { DISPENV disp; DRAWENV draw; u_long ot[OT]; u_char packets[PKT]; } Frame;
static Frame f[2];
static int page=0;
static u_char *p;
static char pad1[34],pad2[34];
static unsigned char world[N][N];
static int cx=5,cz=5,block_type=1,fly=0,day=0;
static unsigned short old=0xffff;

static void quad(int x0,int y0,int x1,int y1,int x2,int y2,int x3,int y3,int r,int g,int b){
 POLY_F4 *q=(POLY_F4*)p; setPolyF4(q); setXY4(q,x0,y0,x1,y1,x2,y2,x3,y3); setRGB0(q,r,g,b);
 addPrim(&f[page].ot[OT-1],q); p+=sizeof(POLY_F4);
}
static void rect(int x,int y,int w,int h,int r,int g,int b){quad(x,y,x+w,y,x+w,y+h,x,y+h,r,g,b);}
static void tri(int x0,int y0,int x1,int y1,int x2,int y2,int r,int g,int b){
 POLY_F3 *q=(POLY_F3*)p; setPolyF3(q); setXY3(q,x0,y0,x1,y1,x2,y2); setRGB0(q,r,g,b);
 addPrim(&f[page].ot[OT-1],q); p+=sizeof(POLY_F3);
}
static void init(void){
 ResetGraph(0);
 SetDefDispEnv(&f[0].disp,0,0,SW,SH); SetDefDrawEnv(&f[0].draw,0,SH,SW,SH);
 SetDefDispEnv(&f[1].disp,0,SH,SW,SH); SetDefDrawEnv(&f[1].draw,0,0,SW,SH);
 f[0].draw.isbg=f[1].draw.isbg=1;
 setRGB0(&f[0].draw,92,160,205); setRGB0(&f[1].draw,92,160,205);
 SetDispMask(1); InitPAD(pad1,34,pad2,34); StartPAD(); ChangeClearPAD(0);
}
static void cube(int gx,int gz,int h,int type){
 int x=160+(gx-gz)*10, y=100+(gx+gz)*5-h*10;
 int r=type==1?90:(type==2?110:(type==3?180:135));
 int g=type==1?160:(type==2?82:(type==3?180:105));
 int b=type==1?75:(type==2?55:(type==3?190:65));
 /* top, left and right faces */
 quad(x,y-10,x+10,y-5,x,y,x-10,y-5,r+35,g+35,b+35);
 quad(x-10,y-5,x,y,x,y+10,x-10,y+5,r-20,g-20,b-20);
 quad(x,y,x+10,y-5,x+10,y+5,x,y+10,r,g,b);
}
static void draw_world(void){
 int x,z,h;
 rect(0,0,320,240,96,165,207);
 /* sun and distant horizon */
 rect(260,20,18,18,255,225,125);
 quad(0,112,320,112,320,240,0,240,70,135,76);
 /* draw back to front */
 for(int s=0;s<2*N-1;s++) for(z=0;z<N;z++){
  x=s-z; if(x<0||x>=N) continue;
  h=world[x][z]; if(h) cube(x,z,h,1);
 }
 /* selected tile marker */
 {
  int x0=160+(cx-cz)*10, y0=100+(cx+cz)*5-world[cx][cz]*10;
  quad(x0,y0-11,x0+11,y0-5,x0,y0+1,x0-11,y0-5,255,220,75);
  rect(x0-2,y0-3,4,4,255,245,160);
 }
}
static void draw_ui(void){
 rect(5,5,310,25,18,25,34);
 rect(12,13,18,9,block_type==1?90:110,block_type==1?160:82,block_type==1?75:55);
 rect(40,13,18,9,110,82,55); rect(66,13,18,9,180,180,190); rect(92,13,18,9,135,105,65);
 rect(130,12,70,4,50,65,70); rect(130,12,(cx*70)/11,4,245,205,90);
 rect(205,12,98,4,50,65,70); rect(205,12,fly?98:0,4,100,210,230);
 rect(5,218,310,17,18,25,34);
 /* controller legend */
 rect(12,224,10,4,230,230,220); rect(28,224,10,4,230,230,220);
 rect(44,224,10,4,230,230,220); rect(60,224,10,4,230,230,220);
 rect(95,224,12,4,90,210,120); rect(115,224,12,4,220,90,80);
 rect(165,224,12,4,100,190,220); rect(185,224,12,4,230,190,80);
}
static void update(void){
 PADTYPE *pad=(PADTYPE*)pad1;
 unsigned short pressed=(unsigned short)(old & (unsigned short)~pad->btn);
 old=pad->btn;
 if(pad->stat!=0 || pad->type==0) return;
 if(pressed&PAD_LEFT) { if(cx>0) cx--; }
 if(pressed&PAD_RIGHT){ if(cx<N-1) cx++; }
 if(pressed&PAD_UP){ if(cz>0) cz--; }
 if(pressed&PAD_DOWN){ if(cz<N-1) cz++; }
 if(pressed&PAD_CROSS){ if(world[cx][cz]<4) world[cx][cz]++; }
 if(pressed&PAD_SQUARE){ if(world[cx][cz]>0) world[cx][cz]--; }
 if(pressed&PAD_TRIANGLE){ block_type=block_type%4+1; }
 if(pressed&PAD_CIRCLE) fly=!fly;
 if(pressed&PAD_START) day=!day;
 if(pressed&PAD_SELECT){ for(int z=0;z<N;z++)for(int x=0;x<N;x++)world[x][z]=0; cx=5;cz=5; }
}
int main(void){
 init();
 /* starter island and a few trees/blocks */
 for(int z=3;z<9;z++)for(int x=3;x<9;x++)world[x][z]=1;
 world[5][5]=2; world[6][5]=2; world[5][6]=3;
 for(;;){
  update();
  p=f[page].packets; ClearOTagR(f[page].ot,OT);
  draw_world(); draw_ui();
  DrawSync(0); VSync(0); PutDispEnv(&f[page].disp); PutDrawEnv(&f[page].draw);
  DrawOTag(f[page].ot+OT-1); page^=1;
 }
 return 0;
}
