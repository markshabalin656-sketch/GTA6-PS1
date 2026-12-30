/*
 * MONOPOLY-STYLE BOARD GAME FOR PLAYSTATION 1
 * Original low-poly/isometric presentation. Uses PSn00bSDK.
 */
#include <sys/types.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <psxgpu.h>
#include <psxpad.h>
#include <psxetc.h>
#include "game.h"

#define SCREEN_W 320
#define SCREEN_H 240
#define OT_LEN   256
#define PACKET_BYTES 8192

typedef struct {
    DISPENV disp;
    DRAWENV draw;
    u_long ot[OT_LEN];
    u_char packets[PACKET_BYTES];
} Frame;

static Frame frames[2];
static int active;
static u_char *packet_ptr;
static char pad1[34], pad2[34];
static int font_id;
static GameState game;
static unsigned int rng_seed = 0x13579BDFu;
static int screen_mode = 0; /* 0 title, 1 token select, 2 board */
static int token_choice = 0;
static int selected_action = 0;
static int last_roll_anim = 0;
static int dice_value = 1;
static int move_left = 0;
static int move_tick = 0;
static int message_timer = 0;
static char status_line[64] = "PRESS CROSS TO START";

static void add_quad(int x0,int y0,int x1,int y1,int x2,int y2,int x3,int y3,
                     int r,int g,int b) {
    POLY_F4 *p = (POLY_F4 *)packet_ptr;
    setPolyF4(p);
    setXY4(p,x0,y0,x1,y1,x2,y2,x3,y3);
    setRGB0(p,r,g,b);
    addPrim(&frames[active].ot[OT_LEN-1],p);
    packet_ptr += sizeof(POLY_F4);
}

static void add_tri(int x0,int y0,int x1,int y1,int x2,int y2,
                    int r,int g,int b) {
    POLY_F3 *p = (POLY_F3 *)packet_ptr;
    setPolyF3(p);
    setXY3(p,x0,y0,x1,y1,x2,y2);
    setRGB0(p,r,g,b);
    addPrim(&frames[active].ot[OT_LEN-1],p);
    packet_ptr += sizeof(POLY_F3);
}

static void add_box2d(int x,int y,int w,int h,int r,int g,int b) {
    add_quad(x,y,x+w,y,x+w,y+h,x,y+h,r,g,b);
}

static void init_video(void) {
    ResetGraph(0);
    SetDefDispEnv(&frames[0].disp,0,0,SCREEN_W,SCREEN_H);
    SetDefDrawEnv(&frames[0].draw,0,SCREEN_H,SCREEN_W,SCREEN_H);
    SetDefDispEnv(&frames[1].disp,0,SCREEN_H,SCREEN_W,SCREEN_H);
    SetDefDrawEnv(&frames[1].draw,0,0,SCREEN_W,SCREEN_H);
    frames[0].draw.isbg = frames[1].draw.isbg = 1;
    setRGB0(&frames[0].draw,18,24,38);
    setRGB0(&frames[1].draw,18,24,38);
    active = 0;
    packet_ptr = frames[0].packets;
    ClearOTagR(frames[0].ot,OT_LEN);
    ClearOTagR(frames[1].ot,OT_LEN);
    SetDispMask(1);
    InitPAD(pad1,34,pad2,34);
    StartPAD();
    ChangeClearPAD(0);
    FntLoad(960,0);
    font_id = FntOpen(8,8,304,224,0,1024);
}

static void begin_frame(void) {
    packet_ptr = frames[active].packets;
    ClearOTagR(frames[active].ot,OT_LEN);
}

static void end_frame(void) {
    DrawSync(0);
    VSync(0);
    PutDispEnv(&frames[active].disp);
    PutDrawEnv(&frames[active].draw);
    DrawOTag(frames[active].ot + OT_LEN - 1);
    FntFlush(font_id);
    active ^= 1;
}

static void board_point(int index,int *x,int *y) {
    /* 40 spaces around an isometric square: 10 per side. */
    int side = index / 10;
    int n = index % 10;
    int a = 22 + n * 27;
    switch(side) {
        case 0: *x = 284-a; *y = 202; break;       /* bottom, right to left */
        case 1: *x = 14; *y = 202-a+27; break;     /* left, bottom to top */
        case 2: *x = 14+a-27; *y = 12; break;      /* top, left to right */
        default:*x = 284; *y = 12+a-27; break;     /* right, top to bottom */
    }
}

static void draw_board(void) {
    int i,x,y;
    /* Raised board shadow and green playing surface. */
    add_quad(8,24,290,24,310,214,28,214,8,9,15);
    add_quad(8,17,290,17,310,207,28,207,42,112,79);
    /* Inner empty area gives the board its square-frame appearance. */
    add_quad(83,70,237,70,251,154,69,154,24,74,57);
    add_quad(90,76,230,76,242,147,78,147,20,34,47);
    /* Central title plate. */
    add_quad(100,92,220,92,228,133,92,133,30,45,62);
    for(i=0;i<40;i++) {
        int side=i/10, n=i%10;
        int col=0, x0,y0;
        board_point(i,&x0,&y0);
        if(board[i].kind==0) {
            static const int group_col[8][3]={
                {100,65,130},{115,170,205},{210,70,65},{230,135,35},
                {220,205,65},{55,145,85},{45,105,175},{45,45,55}
            };
            if(board[i].group>=0) {
                col=board[i].group;
                add_box2d(x0,y0,25,5,group_col[col][0],group_col[col][1],group_col[col][2]);
            }
        }
        if(side==0) add_quad(x0,y0,x0+24,y0,x0+24,y0-20,x0,y0-20,222,218,190);
        else if(side==1) add_quad(x0,y0,x0+20,y0,x0+20,y0-24,x0,y0-24,222,218,190);
        else if(side==2) add_quad(x0,y0,x0+24,y0,x0+24,y0+20,x0,y0+20,222,218,190);
        else add_quad(x0,y0,x0-20,y0,x0-20,y0+24,x0,y0+24,222,218,190);
        /* dark cell separators */
        if(side==0 || side==2) add_box2d(x0+23,y0-20,1,20,65,63,58);
        else add_box2d(x0,y0-23,20,1,65,63,58);
        (void)n;
    }
    /* Corner panels are larger visual anchors. */
    add_box2d(260,180,30,27,205,178,125);
    add_box2d(10,180,30,27,205,178,125);
    add_box2d(10,10,30,27,205,178,125);
    add_box2d(260,10,30,27,205,178,125);
    FntPrint(font_id,"CITY TRADER\n");
    FntPrint(font_id,"PLAYER: %d   CPU: %d\n",game.players[0].money,game.players[1].money);
    FntPrint(font_id,"DICE: %d   SPACE: %02d\n",dice_value,game.players[game.current_player].position);
}

static void draw_token(int player,int token) {
    int x,y,pos=game.players[player].position;
    int colors[3][3]={{220,80,55},{65,190,210},{230,190,65}};
    board_point(pos,&x,&y);
    x += player ? 13 : 3;
    y -= 10;
    /* Simple low-poly pawn body and head, in a raised shadow. */
    add_quad(x-5,y+8,x+5,y+8,x+7,y+16,x-7,y+16,25,24,23);
    add_tri(x-5,y+8,x+5,y+8,x,y-2,colors[token][0],colors[token][1],colors[token][2]);
    add_box2d(x-3,y-7,6,6,colors[token][0],colors[token][1],colors[token][2]);
}

static void draw_dice(void) {
    int x=148,y=162;
    /* Perspective cube: three visible faces. */
    add_quad(x,y,x+24,y-8,x+43,y+2,x+19,y+11,244,244,230);
    add_quad(x,y,x+19,y+11,x+19,y+34,x,y+23,190,190,176);
    add_quad(x+19,y+11,x+43,y+2,x+43,y+25,x+19,y+34,215,215,198);
    /* Pips are deliberately chunky for the PS1 resolution. */
    add_box2d(x+7,y+5,3,3,30,30,30);
    if(dice_value>1) add_box2d(x+29,y+6,3,3,30,30,30);
    if(dice_value>2) add_box2d(x+17,y+16,3,3,30,30,30);
    if(dice_value>3) add_box2d(x+8,y+22,3,3,30,30,30);
    if(dice_value>4) add_box2d(x+29,y+23,3,3,30,30,30);
    if(dice_value==6) add_box2d(x+18,y+27,3,3,30,30,30);
}

static void draw_title(void) {
    add_box2d(25,35,270,165,30,48,67);
    add_quad(40,50,280,50,268,80,52,80,64,155,102);
    FntPrint(font_id,"\n\n       CITY TRADER 3D\n");
    FntPrint(font_id,"\n       PLAYSTATION 1\n");
    FntPrint(font_id,"\n\n       CROSS - NEW GAME\n");
    FntPrint(font_id,"       ORIGINAL BOARD GAME\n");
    FntPrint(font_id,"\n       X TO CONTINUE");
}

static void draw_select(void) {
    add_box2d(25,30,270,180,34,48,65);
    FntPrint(font_id,"\n\n        CHOOSE YOUR TOKEN\n\n");
    FntPrint(font_id,"\n          %s\n\n",token_choice==0?"> HORSE <":"  HORSE");
    FntPrint(font_id,"\n          %s\n\n",token_choice==1?"> PENGUIN <":"  PENGUIN");
    FntPrint(font_id,"\n          %s\n\n",token_choice==2?"> SHIP <":"  SHIP");
    FntPrint(font_id,"\n\n       UP/DOWN  CROSS: OK");
}

static void update_input(void) {
    PADTYPE *pad=(PADTYPE *)pad1;
    static unsigned short previous=0xFFFF;
    unsigned short pressed;
    if(pad->stat!=0 || pad->type==0) return;
    pressed=(unsigned short)(previous & (unsigned short)~pad->btn);
    previous=pad->btn;
    if(screen_mode==0) {
        if(!(pad->btn & PAD_CROSS)) screen_mode=1;
    } else if(screen_mode==1) {
        if(pressed & PAD_UP) token_choice=(token_choice+2)%3;
        if(pressed & PAD_DOWN) token_choice=(token_choice+1)%3;
        if(!(pad->btn & PAD_CROSS)) {
            game_init(&game);
            screen_mode=2;
            strcpy(status_line,"YOUR TURN - PRESS CROSS TO ROLL");
            message_timer=120;
        }
        if(!(pad->btn & PAD_CIRCLE)) screen_mode=0;
    } else {
        if(move_left>0) return;
        if(game.current_player==0 && !(pad->btn & PAD_CROSS)) {
            dice_value=game_roll(&game,&rng_seed);
            move_left=dice_value;
            move_tick=0;
            strcpy(status_line,"ROLLING...");
        }
        if(game.current_player==0 && !(pad->btn & PAD_TRIANGLE)) {
            int pos=game.players[0].position;
            if(board[pos].price>0 && game.owner[pos]==-1) {
                if(game_buy_current(&game)) strcpy(status_line,"PROPERTY PURCHASED!");
                else strcpy(status_line,"NOT ENOUGH MONEY");
            } else strcpy(status_line,"NOT FOR SALE");
            message_timer=90;
        }
    }
}

static void update_game(void) {
    if(screen_mode!=2) return;
    if(move_left>0) {
        move_tick++;
        if(move_tick>=10) {
            game_move_current(&game,1);
            move_left--;
            move_tick=0;
            if(move_left==0) {
                int rent=game_pay_rent(&game);
                if(rent>0) strcpy(status_line,"RENT PAID");
                else strcpy(status_line,"CROSS: ROLL  TRIANGLE: BUY");
                message_timer=120;
                game.current_player=1;
            }
        }
    } else if(game.current_player==1) {
        /* Simple CPU: rolls, moves, buys if it can, then hands turn back. */
        dice_value=game_roll(&game,&rng_seed);
        game_move_current(&game,dice_value);
        if(board[game.players[1].position].price>0 && game.owner[game.players[1].position]==-1)
            game_buy_current(&game);
        game_pay_rent(&game);
        game.current_player=0;
        strcpy(status_line,"YOUR TURN - CROSS TO ROLL");
        message_timer=120;
    }
    if(message_timer>0) message_timer--;
}

int main(void) {
    init_video();
    game_init(&game);
    for(;;) {
        update_input();
        update_game();
        begin_frame();
        if(screen_mode==0) draw_title();
        else if(screen_mode==1) draw_select();
        else {
            draw_board();
            draw_token(0,token_choice);
            draw_token(1,1);
            draw_dice();
            FntPrint(font_id,"\n%s",status_line);
            FntPrint(font_id,"\nCROSS: ROLL  TRIANGLE: BUY");
        }
        end_frame();
    }
    return 0;
}
