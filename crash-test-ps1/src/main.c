#include <sys/types.h>
#include <stdint.h>
#include <psxgpu.h>
#include <psxpad.h>
#include <psxetc.h>

#define W 320
#define H 240
#define OT_LEN 128
#define PACKET_BYTES 4096

typedef struct { DISPENV disp; DRAWENV draw; u_long ot[OT_LEN]; u_char packets[PACKET_BYTES]; } Frame;
static Frame frames[2];
static int active=0;
static u_char *pp;
static char padbuf1[34], padbuf2[34];
static unsigned short old_buttons=0xffff;
static int car_x=0, speed=0, steer=0, damage=0, distance=0, hit_flash=0;
static int obstacle_z=0, obstacle_x=0, score=0, game_state=0;

static void quad(int x0,int y0,int x1,int y1,int x2,int y2,int x3,int y3,int r,int g,int b) {
    POLY_F4 *p=(POLY_F4*)pp; setPolyF4(p); setXY4(p,x0,y0,x1,y1,x2,y2,x3,y3); setRGB0(p,r,g,b);
    addPrim(&frames[active].ot[OT_LEN-1],p); pp+=sizeof(POLY_F4);
}
static void tri(int x0,int y0,int x1,int y1,int x2,int y2,int r,int g,int b) {
    POLY_F3 *p=(POLY_F3*)pp; setPolyF3(p); setXY3(p,x0,y0,x1,y1,x2,y2); setRGB0(p,r,g,b);
    addPrim(&frames[active].ot[OT_LEN-1],p); pp+=sizeof(POLY_F3);
}
static void rect(int x,int y,int w,int h,int r,int g,int b) {
    quad(x,y,x+w,y,x+w,y+h,x,y+h,r,g,b);
}
static void init_video(void) {
    ResetGraph(0);
    SetDefDispEnv(&frames[0].disp,0,0,W,H); SetDefDrawEnv(&frames[0].draw,0,H,W,H);
    SetDefDispEnv(&frames[1].disp,0,H,W,H); SetDefDrawEnv(&frames[1].draw,0,0,W,H);
    frames[0].draw.isbg=frames[1].draw.isbg=1;
    setRGB0(&frames[0].draw,18,27,34); setRGB0(&frames[1].draw,18,27,34);
    SetDispMask(1); InitPAD(padbuf1,34,padbuf2,34); StartPAD(); ChangeClearPAD(0);
}
static void begin_frame(void) { pp=frames[active].packets; ClearOTagR(frames[active].ot,OT_LEN); }
static void end_frame(void) {
    DrawSync(0); VSync(0); PutDispEnv(&frames[active].disp); PutDrawEnv(&frames[active].draw);
    DrawOTag(frames[active].ot+OT_LEN-1); active^=1;
}
static int project_x(int x,int z) { int scale=74/(1+z/5); return 160+(x*scale)/10; }
static int project_y(int y,int z) { int scale=74/(1+z/5); return 188-(y*scale)/10-z*4; }

static void draw_background(void) {
    int i,offset=(distance/4)%24;
    quad(0,0,320,0,320,240,0,240,80,119,78);
    quad(82,0,238,0,320,240,0,240,54,58,61);
    /* Road shoulders and receding lane markings. */
    quad(0,0,82,0,0,240,0,240,133,130,111);
    quad(238,0,320,0,320,240,320,240,133,130,111);
    for(i=0;i<8;i++) {
        int z=i*25+offset; int y=project_y(0,z);
        int half=4+z/5;
        if(y>5 && y<239) rect(160-half/2,y,half,2+z/18,220,211,173);
    }
    /* Distant skyline silhouettes. */
    for(i=0;i<7;i++) {
        int x=i*52-12, h=18+(i*17%28);
        rect(x,40-h,32,h,49,65,69);
        rect(x+5,44-h,4,4,187,177,128);
        rect(x+17,44-h,4,4,187,177,128);
    }
}
static void draw_obstacle(void) {
    int z=obstacle_z, x=obstacle_x;
    int sx=project_x(x,z), sy=project_y(0,z), sc=7+z/8;
    if(z<0) return;
    quad(sx-sc,sy-sc,sx+sc,sy-sc,sx+sc,sy+sc,sx-sc,sy+sc,177,63,43);
    tri(sx-sc,sy-sc,sx,sy-sc-sc/2,sx+sc,sy-sc,225,119,70);
    rect(sx-sc/2,sy-sc/3,sc,2,245,211,153);
}
static void draw_car(void) {
    int x=car_x, d=damage;
    int frontZ=0, midZ=10, rearZ=23;
    int frontWidth=11-(d*4/100), midWidth=13, rearWidth=12;
    int frontY=0-(d*3/100), roofY=10-(d*2/100);
    int fx=160+x;
    /* Wheels, visibly separate from the body. */
    rect(fx-17,185,7,16,15,17,19); rect(fx+10,185,7,16,15,17,19);
    rect(fx-16,160,6,13,15,17,19); rect(fx+10,160,6,13,15,17,19);
    /* Progressive crumple: front section folds inward/back and drops;
       cabin and rear keep their shape so the whole car does not wobble like jelly. */
    quad(fx-frontWidth,project_y(frontY,frontZ),fx+frontWidth,project_y(frontY,frontZ),
         fx+midWidth,project_y(2,midZ),fx-midWidth,project_y(2,midZ),165,39,43);
    quad(fx-midWidth,project_y(2,midZ),fx+midWidth,project_y(2,midZ),
         fx+rearWidth,project_y(1,rearZ),fx-rearWidth,project_y(1,rearZ),139,31,38);
    /* Cabin stays rigid; windshield and roof are distinct planes. */
    quad(fx-9,project_y(roofY,7),fx+9,project_y(roofY,7),
         fx+10,project_y(7,18),fx-10,project_y(7,18),65,105,119);
    quad(fx-9,project_y(roofY,7),fx+9,project_y(roofY,7),
         fx+midWidth,project_y(2,midZ),fx-midWidth,project_y(2,midZ),181,47,49);
    /* Crumpled bonnet folds and displaced bumper are visible as angular folds. */
    if(d>0) {
        tri(fx-frontWidth,project_y(frontY,0),fx-2,project_y(frontY-3,2),fx,project_y(2,10),229,103,69);
        tri(fx+frontWidth,project_y(frontY,0),fx+2,project_y(frontY-3,2),fx,project_y(2,10),118,27,33);
    }
    rect(fx-frontWidth,project_y(frontY,0)-2,frontWidth*2,2,45,48,49);
    rect(fx-5,project_y(frontY,0)-5,4,2,246,223,165);
    rect(fx+1,project_y(frontY,0)-5,4,2,246,223,165);
}
static void draw_hud(void) {
    rect(8,8,112,30,12,20,26); rect(8,8,3,30,226,165,68);
    rect(200,8,112,30,12,20,26); rect(200,8,3,30,226,165,68);
    /* Speed bar and damage bar. */
    rect(16,19,90,5,48,59,60); rect(16,19,(speed*90)/100,5,85,190,208);
    rect(208,19,90,5,48,59,60); rect(208,19,(damage*90)/100,5,damage>65?210:210,damage>65?65:155,damage>65?55:72);
    rect(8,220,304,12,12,20,26);
    rect(14,224,score%290,4,226,165,68);
    if(hit_flash>0) { rect(0,0,320,3,230,80,55); rect(0,237,320,3,230,80,55); }
}
static void update(void) {
    PADTYPE *pad=(PADTYPE*)padbuf1;
    unsigned short pressed=(unsigned short)(old_buttons & (unsigned short)~pad->btn);
    old_buttons=pad->btn;
    if(pressed & PAD_START) game_state=!game_state;
    if(pressed & PAD_SELECT) { car_x=0; speed=0; damage=0; obstacle_z=0; score=0; }
    if(game_state) return;
    if(pad->btn & PAD_LEFT) car_x-=2;
    if(pad->btn & PAD_RIGHT) car_x+=2;
    if(pad->btn & PAD_CROSS) speed+=2; else if(speed>0) speed--;
    if(pad->btn & PAD_SQUARE) speed-=3;
    if(speed<0) speed=0; if(speed>100) speed=100;
    if(car_x<-45) car_x=-45; if(car_x>45) car_x=45;
    distance+=speed/8;
    obstacle_z+=speed/5+1;
    if(obstacle_z>100) { obstacle_z=0; obstacle_x=((distance/13)%7-3)*12; score+=10; }
    if(obstacle_z>65 && obstacle_z<82 && (car_x-obstacle_x<18) && (obstacle_x-car_x<18)) {
        if(speed>18) {
            int hit=speed/2; damage+=hit; if(damage>100) damage=100;
            speed/=3; obstacle_z=0; hit_flash=10;
            if(car_x<obstacle_x) obstacle_x=35; else obstacle_x=-35;
        }
    }
    if(hit_flash>0) hit_flash--;
}
int main(void) {
    init_video();
    for(;;) {
        update();
        begin_frame();
        draw_background();
        draw_obstacle();
        draw_car();
        draw_hud();
        end_frame();
    }
    return 0;
}
