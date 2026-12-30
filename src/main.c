/*
 * GTA6-PS1 / COASTLINE CITY
 * Original low-poly 3D scene prototype for PlayStation 1.
 * Uses PSn00bSDK GTE + GPU primitives. No GTA assets or characters.
 */
#include <stdint.h>
#include <stddef.h>
#include <psxgpu.h>
#include <psxgte.h>
#include <psxpad.h>
#include <inline_c.h>
#include "world.h"

#define W 320
#define H 240
#define OT_LEN 256
#define PACKET_LEN 16384

typedef struct {
    DISPENV disp;
    DRAWENV draw;
    uint32_t ot[OT_LEN];
    uint8_t packets[PACKET_LEN];
} DB;

static DB db[2];
static int active = 0;
static uint8_t *next_packet;
static char pad_buffer[2][34];
static MATRIX camera_matrix;
static int player_x = 0;
static int player_z = 0;
static int camera_yaw = 0;
static int driving = 0;
static int player_car_x = 70;
static int player_car_z = 320;
static int previous_cross = 0;

typedef struct { short a,b,c,d; } Face;
static const Face faces[6] = {
    {0,1,2,3},{4,6,5,7},{0,2,4,6},
    {1,5,3,7},{0,4,1,5},{2,3,6,7}
};

static void init_video(void) {
    ResetGraph(0);
    SetDefDispEnv(&db[0].disp,0,0,W,H);
    SetDefDrawEnv(&db[0].draw,0,H,W,H);
    SetDefDispEnv(&db[1].disp,0,H,W,H);
    SetDefDrawEnv(&db[1].draw,0,0,W,H);
    setRGB0(&db[0].draw,25,49,68);
    setRGB0(&db[1].draw,25,49,68);
    db[0].draw.isbg = db[1].draw.isbg = 1;
    db[0].draw.dtd = db[1].draw.dtd = 1;
    ClearOTagR(db[0].ot,OT_LEN);
    ClearOTagR(db[1].ot,OT_LEN);
    active = 0;
    next_packet = db[0].packets;
    InitGeom();
    gte_SetGeomOffset(W/2,H/2);
    gte_SetGeomScreen(190);
    gte_SetBackColor(70,70,70);
    SetDispMask(1);
    InitPAD(&pad_buffer[0][0],34,&pad_buffer[1][0],34);
    StartPAD();
    ChangeClearPAD(0);
}

static void box(int x,int y,int z,int sx,int sy,int sz,
                int r,int g,int b,int rz) {
    SVECTOR rot = {0,0,rz,0};
    SVECTOR v[8] = {
        {-sx/2,-sy/2,-sz/2,0},{sx/2,-sy/2,-sz/2,0},
        {-sx/2,sy/2,-sz/2,0},{sx/2,sy/2,-sz/2,0},
        {-sx/2,-sy/2,sz/2,0},{sx/2,-sy/2,sz/2,0},
        {-sx/2,sy/2,sz/2,0},{sx/2,sy/2,sz/2,0}
    };
    VECTOR pos = {x,y,z};
    MATRIX world_matrix, object_matrix;
    int i,p;
    int32_t z0,z1,z2,z3;
    POLY_F4 *poly = (POLY_F4 *)next_packet;
    RotMatrix(&rot,&world_matrix);
    TransMatrix(&world_matrix,&pos);
    /* Never use the same MATRIX as both input and output here. */
    CompMatrixLV(&camera_matrix,&world_matrix,&object_matrix);
    gte_SetRotMatrix(&object_matrix);
    gte_SetTransMatrix(&object_matrix);

    for(i=0;i<6;i++) {
        const Face *f = &faces[i];
        gte_ldv3(&v[f->a],&v[f->b],&v[f->c]);
        gte_rtpt();
        /* Reject faces crossing the near plane: PS1 GTE does not clip them. */
        gte_stsz3(&z0,&z1,&z2);
        if(z0 < 96 || z1 < 96 || z2 < 96 ||
           z0 > 30000 || z1 > 30000 || z2 > 30000) continue;
        gte_ldv0(&v[f->d]);
        gte_rtps();
        gte_stsz(&z3);
        if(z3 < 96 || z3 > 30000) continue;
        gte_nclip();
        gte_stopz(&p);
        if(p <= 0) continue;
        gte_avsz4();
        gte_stotz(&p);
        p >>= 2;
        if(p <= 0 || p >= OT_LEN-1) continue;
        setPolyF4(poly);
        gte_stsxy0(&poly->x0);
        gte_stsxy1(&poly->x1);
        gte_stsxy2(&poly->x2);
        gte_stsxy(&poly->x3);
        /* Drop extreme projected quads instead of drawing screen-spanning junk. */
        if(poly->x0 < -512 || poly->x0 > 832 ||
           poly->x1 < -512 || poly->x1 > 832 ||
           poly->x2 < -512 || poly->x2 > 832 ||
           poly->x3 < -512 || poly->x3 > 832 ||
           poly->y0 < -512 || poly->y0 > 752 ||
           poly->y1 < -512 || poly->y1 > 752 ||
           poly->y2 < -512 || poly->y2 > 752 ||
           poly->y3 < -512 || poly->y3 > 752) continue;
        setRGB0(poly,r,g,b);
        addPrim(&db[active].ot[p],poly);
        poly++;
    }
    next_packet = (uint8_t *)poly;
}

static void draw_character(int x,int z,int shirt,int pants,int skin) {
    /* Original stylized pedestrian: torso, head, arms and legs. */
    box(x,25,z,24,42,18,shirt,shirt/2,shirt/3,0);
    box(x,-18,z,17,17,17,skin,skin-18,skin-28,0);
    box(x-22,27,z,9,35,10,shirt-12,shirt/2,shirt/3,0);
    box(x+22,27,z,9,35,10,shirt-12,shirt/2,shirt/3,0);
    box(x-9,72,z,10,42,12,pants,pants,pants+8,0);
    box(x+9,72,z,10,42,12,pants,pants,pants+8,0);
}

static void draw_world(int tick) {
    int sway = (tick & 31) - 16;
    unsigned int i;

    /* Broad island sectors from the original map blockout data. */
    for(i=0;i<gta6_world_block_count;i++) {
        const WorldBlock *land = &gta6_world_blocks[i];
        int r=64, g=105, b=78;
        if(land->type == ZONE_BEACH) { r=155; g=139; b=99; }
        else if(land->type == ZONE_DOWNTOWN) { r=92; g=104; b=96; }
        else if(land->type == ZONE_INDUSTRIAL) { r=103; g=105; b=99; }
        else if(land->type == ZONE_AIRPORT) { r=128; g=126; b=112; }
        else if(land->type == ZONE_FOREST) { r=52; g=91; b=64; }
        box(land->x,205,land->z,land->width,8,land->depth,r,g,b,0);
    }

    /* Downtown building blocks from src/world.c. */
    for(i=0;i<gta6_building_count;i++) {
        const BuildingBlock *building = &gta6_buildings[i];
        int shade = 94 + (building->color * 11);
        box(building->x,205-(building->height/2),building->z,
            building->width,building->height,building->depth,
            shade,shade+4,shade+9,0);
    }

    /* Coastline boulevard: asphalt, sidewalks and sea-side promenade. */
    box(0,190,1250,850,12,1500,65,68,67,0);
    box(-330,177,1120,180,8,1300,151,145,119,0);
    box(330,177,1120,180,8,1300,151,145,119,0);
    box(0,169,1080,8,4,1200,220,205,157,0);

    /* Low-rise blocks, hotels and a distant skyline. */
    box(-260,-100,1050,150,260,150,116,102,86,0);
    box(-260,-225,1050,80,12,155,206,172,119,0);
    box(270,-145,1260,190,350,180,93,105,111,0);
    box(270,-315,1260,100,12,185,209,180,129,0);
    box(-30,-210,1550,230,420,190,120,113,99,0);
    box(95,-105,1740,150,210,150,104,113,116,0);
    box(-430,-70,1700,180,190,160,126,108,87,0);
    box(430,-95,1850,210,240,170,104,103,96,0);

    /* A distant bridge and marina-side warehouses. */
    box(-510,30,2200,35,230,950,135,126,108,0);
    box(500,40,2200,35,250,950,135,126,108,0);
    box(-420,-65,2100,170,170,150,95,109,105,0);
    box(410,-60,2180,190,180,170,111,104,89,0);

    /* Traffic: simple original low-poly cars. */
    box(-150,145,760,74,32,120,154,48,37,0);
    box(-150,117,760,42,25,62,75,112,129,0);
    box(180,145,960,74,32,120,40,87,135,0);
    box(180,117,960,42,25,62,80,125,151,0);
    box(sway*5,145,560,70,30,112,178,143,54,0);

    /* Pedestrians on the promenade and the player in foreground. */
    draw_character(-95,480,45,55,177);
    draw_character(115,620,56,93,190);
    draw_character(0,390,46,47,180);
    draw_character(0,260,48,39,190);

    /* A drivable original compact car and its simple cabin. */
    box(player_car_x,150,player_car_z,92,34,150,166,48,42,0);
    box(player_car_x,124,player_car_z-8,54,27,72,72,104,119,0);
    box(player_car_x-30,171,player_car_z-49,24,20,22,25,25,27,0);
    box(player_car_x+30,171,player_car_z-49,24,20,22,25,25,27,0);
    box(player_car_x-30,171,player_car_z+49,24,20,22,25,25,27,0);
    box(player_car_x+30,171,player_car_z+49,24,20,22,25,25,27,0);

    /* Show the player on foot, or keep the camera focused on the car. */
    if(!driving) draw_character(player_x,player_z,48,65,185);
}

static void update_game(void) {
    PADTYPE *pad = (PADTYPE *)&pad_buffer[0][0];
    SVECTOR yaw = {0, (short)camera_yaw, 0, 0};
    int valid_pad = (pad->stat == 0 &&
        (pad->type == 0x4 || pad->type == 0x5 || pad->type == 0x7));
    int cross_now = valid_pad && !(pad->btn & PAD_CROSS);

    if(valid_pad) {
        if(cross_now && !previous_cross) {
            int dx = player_x - player_car_x;
            int dz = player_z - player_car_z;
            if(driving) {
                driving = 0;
                player_x = player_car_x + 70;
                player_z = player_car_z;
            } else if((dx*dx + dz*dz) < 180*180) {
                driving = 1;
            }
        }
        previous_cross = cross_now;

        if(!driving) {
            if(!(pad->btn & PAD_LEFT)) camera_yaw += 18;
            if(!(pad->btn & PAD_RIGHT)) camera_yaw -= 18;
            if(!(pad->btn & PAD_UP)) { player_x -= isin(camera_yaw) >> 7; player_z += icos(camera_yaw) >> 7; }
            if(!(pad->btn & PAD_DOWN)) { player_x += isin(camera_yaw) >> 7; player_z -= icos(camera_yaw) >> 7; }
            if(!(pad->btn & PAD_SQUARE)) { player_x -= icos(camera_yaw) >> 7; player_z -= isin(camera_yaw) >> 7; }
            if(!(pad->btn & PAD_CIRCLE)) { player_x += icos(camera_yaw) >> 7; player_z += isin(camera_yaw) >> 7; }
        } else {
            if(!(pad->btn & PAD_LEFT)) camera_yaw += 12;
            if(!(pad->btn & PAD_RIGHT)) camera_yaw -= 12;
            if(!(pad->btn & PAD_UP)) {
                player_car_x -= isin(camera_yaw) >> 7;
                player_car_z += icos(camera_yaw) >> 7;
            }
            if(!(pad->btn & PAD_DOWN)) {
                player_car_x += isin(camera_yaw) >> 7;
                player_car_z -= icos(camera_yaw) >> 7;
            }
            player_x = player_car_x;
            player_z = player_car_z;
        }
    } else {
        previous_cross = 0;
    }

    /* Clamp movement to a broad playable island area. */
    if(player_x < -950) player_x = -950;
    if(player_x > 950) player_x = 950;
    if(player_z < -1250) player_z = -1250;
    if(player_z > 1350) player_z = 1350;
    if(player_car_x < -950) player_car_x = -950;
    if(player_car_x > 950) player_car_x = 950;
    if(player_car_z < -1250) player_car_z = -1250;
    if(player_car_z > 1350) player_car_z = 1350;

    {
        MATRIX view;
        VECTOR camera_pos = {player_x, -210, player_z - 470};
        VECTOR inverse_pos = {-camera_pos.vx, -camera_pos.vy, -camera_pos.vz};
        RotMatrix(&yaw, &view);
        ApplyMatrixLV(&view, &inverse_pos, &inverse_pos);
        TransMatrix(&view, &inverse_pos);
        camera_matrix = view;
    }
}

static void present(void) {
    DrawSync(0);
    VSync(0);
    int old = active;
    active ^= 1;
    PutDispEnv(&db[active].disp);
    DrawOTagEnv(&db[old].ot[OT_LEN-1],&db[old].draw);
    next_packet = db[active].packets;
    ClearOTagR(db[active].ot,OT_LEN);
}

int main(void) {
    int frame = 0;
    init_video();
    for(;;) {
        update_game();
        next_packet = db[active].packets;
        draw_world(frame++);
        present();
    }
    return 0;
}
