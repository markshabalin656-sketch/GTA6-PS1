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
#include <psxspu.h>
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
static int title_choice = 0;
static int selected_action = 0;
static int last_roll_anim = 0;
static int dice_value = 1;
static int move_left = 0;
static int move_tick = 0;
static int message_timer = 0;
static char status_line[64] = "PRESS CROSS TO START";
static unsigned char music_adpcm[5040];
static const char music_b64[]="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";
static void decode_music(void) {
    unsigned int acc=0; int bits=0, out=0; unsigned int i;
    for(i=0; music_b64[i] && out<5040; i++) {
        const char *p="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        const char *q=strchr(p,music_b64[i]); int v;
        if(!q) continue; v=(int)(q-p); acc=(acc<<6)|(unsigned int)v; bits+=6;
        if(bits>=8) { bits-=8; music_adpcm[out++]=(unsigned char)((acc>>bits)&255u); }
    }
}
static int music_enabled=1;
static void start_music(void) {
    decode_music(); SpuInit(); SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    SpuSetTransferStartAddr(0x1010);
    SpuWrite((const uint32_t *)music_adpcm,sizeof(music_adpcm));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
    SpuSetCommonMasterVolume(0x3fff,0x3fff);
    SpuSetVoiceVolume(0,0x1600,0x1600);
    SpuSetVoicePitch(0,getSPUSampleRate(11025));
    SpuSetVoiceStartAddr(0,0x1010);
    SpuSetVoiceADSR(0,0x0f,0x00,0x00,0x1f,0x0f);
    SpuSetKey(1,1);
}
static void toggle_music(void) {
    music_enabled=!music_enabled; SpuSetKey(music_enabled,1);
}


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
    add_box2d(12,18,296,204,12,20,35);
    add_quad(22,28,298,28,282,72,38,72,35,105,138);
    add_box2d(34,91,252,92,22,37,58);
    add_box2d(42,100,236,34,title_choice==0?48:29,83,112);
    add_box2d(42,143,236,34,title_choice==1?48:29,83,112);
    FntPrint(font_id,"\n\n          CITY TRADER\n");
    FntPrint(font_id,"\n          BOARD GAME\n\n");
    FntPrint(font_id,"       %s START GAME\n\n",title_choice==0?">":" ");
    FntPrint(font_id,"       %s MUSIC: %s\n\n",title_choice==1?">":" ",music_enabled?"ON":"OFF");
    FntPrint(font_id,"\n    ARROWS: MOVE     ENTER / X: SELECT");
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
        if(pressed & PAD_UP) title_choice=(title_choice+1)%2;
        if(pressed & PAD_DOWN) title_choice=(title_choice+1)%2;
        if(pressed & PAD_CROSS) {
            if(title_choice==0) screen_mode=1;
            else toggle_music();
        }
    } else if(screen_mode==1) {
        if(pressed & PAD_UP) token_choice=(token_choice+2)%3;
        if(pressed & PAD_DOWN) token_choice=(token_choice+1)%3;
        if(pressed & PAD_CROSS) {
            game_init(&game);
            screen_mode=2;
            strcpy(status_line,"YOUR TURN - CROSS: ROLL");
            message_timer=120;
        }
        if(pressed & PAD_CIRCLE) screen_mode=0;
    } else {
        if(pressed & PAD_SELECT) toggle_music();
        if(move_left>0) return;
        if(game.current_player==0 && (pressed & PAD_CROSS)) {
            dice_value=game_roll(&game,&rng_seed);
            move_left=dice_value;
            move_tick=0;
            strcpy(status_line,"ROLLING...");
        }
        if(game.current_player==0 && (pressed & PAD_TRIANGLE)) {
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
    start_music();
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
