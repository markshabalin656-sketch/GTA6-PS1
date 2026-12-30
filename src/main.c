/*
 * GTA6-PS1 — milestone 0 graphics prototype
 * Original homebrew code. No Rockstar assets or code are used.
 */
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <psxgpu.h>

#define SCREEN_W 320
#define SCREEN_H 240
#define OT_LENGTH 16
#define BUFFER_LENGTH 4096

typedef struct {
    DISPENV disp;
    DRAWENV draw;
    uint32_t ot[OT_LENGTH];
    uint8_t packets[BUFFER_LENGTH];
} Frame;

typedef struct {
    Frame frame[2];
    uint8_t *next;
    int active;
} Renderer;

static void renderer_init(Renderer *r) {
    SetDefDrawEnv(&r->frame[0].draw, 0, 0, SCREEN_W, SCREEN_H);
    SetDefDispEnv(&r->frame[0].disp, 0, 0, SCREEN_W, SCREEN_H);
    SetDefDrawEnv(&r->frame[1].draw, 0, SCREEN_H, SCREEN_W, SCREEN_H);
    SetDefDispEnv(&r->frame[1].disp, 0, SCREEN_H, SCREEN_W, SCREEN_H);

    /* Dark blue evening sky background. */
    setRGB0(&r->frame[0].draw, 22, 35, 58);
    setRGB0(&r->frame[1].draw, 22, 35, 58);
    r->frame[0].draw.isbg = 1;
    r->frame[1].draw.isbg = 1;

    r->active = 0;
    r->next = r->frame[0].packets;
    ClearOTagR(r->frame[0].ot, OT_LENGTH);
    SetDispMask(1);
}

static void *alloc_prim(Renderer *r, int z, size_t size) {
    Frame *f = &r->frame[r->active];
    uint8_t *p = r->next;
    addPrim(&f->ot[z], p);
    r->next += size;
    assert(r->next <= &f->packets[BUFFER_LENGTH]);
    return p;
}

static void rect(Renderer *r, int x, int y, int w, int h,
                 int red, int green, int blue, int z) {
    TILE *t = (TILE *)alloc_prim(r, z, sizeof(TILE));
    setTile(t);
    setXY0(t, x, y);
    setWH(t, w, h);
    setRGB0(t, red, green, blue);
}

static void text(Renderer *r, int x, int y, int z, const char *s) {
    Frame *f = &r->frame[r->active];
    r->next = (uint8_t *)FntSort(&f->ot[z], r->next, x, y, s);
    assert(r->next <= &f->packets[BUFFER_LENGTH]);
}

static void draw_scene(Renderer *r, int tick) {
    /* Horizon and distant skyline. */
    rect(r, 0, 92, 320, 28, 34, 48, 65, 10);
    rect(r, 12, 65, 30, 55, 48, 53, 62, 9);
    rect(r, 48, 48, 42, 72, 55, 57, 63, 9);
    rect(r, 98, 76, 28, 44, 43, 49, 60, 9);
    rect(r, 225, 54, 38, 66, 48, 54, 63, 9);
    rect(r, 270, 72, 38, 48, 55, 57, 62, 9);

    /* Sidewalks, asphalt and lane markings. */
    rect(r, 0, 120, 320, 120, 83, 78, 68, 8);
    rect(r, 0, 136, 320, 88, 42, 44, 48, 7);
    rect(r, 0, 132, 320, 4, 176, 164, 133, 6);
    rect(r, 0, 224, 320, 16, 75, 72, 65, 6);
    rect(r, 28, 176, 42, 3, 204, 194, 155, 5);
    rect(r, 118, 176, 42, 3, 204, 194, 155, 5);
    rect(r, 208, 176, 42, 3, 204, 194, 155, 5);

    /* Low-poly city blocks as deliberately simple PS1-era silhouettes. */
    rect(r, 8, 101, 48, 31, 91, 71, 61, 4);
    rect(r, 14, 108, 7, 6, 221, 177, 95, 3);
    rect(r, 32, 108, 7, 6, 221, 177, 95, 3);
    rect(r, 264, 104, 48, 28, 76, 82, 91, 4);
    rect(r, 273, 111, 7, 6, 226, 180, 101, 3);
    rect(r, 294, 111, 7, 6, 226, 180, 101, 3);

    /* Parked car and moving traffic marker. */
    rect(r, 72 + ((tick / 3) % 170), 151, 35, 13, 120, 35, 31, 2);
    rect(r, 79 + ((tick / 3) % 170), 147, 20, 6, 62, 85, 104, 2);
    rect(r, 86, 190, 48, 16, 35, 84, 139, 2);
    rect(r, 94, 185, 30, 8, 88, 130, 169, 2);
    rect(r, 91, 204, 9, 4, 12, 12, 12, 1);
    rect(r, 120, 204, 9, 4, 12, 12, 12, 1);

    /* Prototype player marker in the foreground. */
    rect(r, 153, 185, 13, 22, 202, 181, 145, 1);
    rect(r, 150, 179, 19, 9, 185, 145, 111, 1);
    rect(r, 151, 205, 7, 9, 28, 31, 37, 1);
    rect(r, 161, 205, 7, 9, 28, 31, 37, 1);

    text(r, 8, 8, 0, "GTA6-PS1  |  CITY TEST");
    text(r, 8, 20, 0, "MILESTONE 0 - GRAPHICS PROTOTYPE");
    text(r, 8, 226, 0, "PS1 HOMEBREW  -  WORK IN PROGRESS");
}

static void present(Renderer *r) {
    DrawSync(0);
    VSync(0);
    Frame *draw = &r->frame[r->active];
    Frame *display = &r->frame[r->active ^ 1];
    PutDispEnv(&display->disp);
    DrawOTagEnv(&draw->ot[OT_LENGTH - 1], &draw->draw);
    r->active ^= 1;
    r->next = display->packets;
    ClearOTagR(display->ot, OT_LENGTH);
}

int main(void) {
    ResetGraph(0);
    FntLoad(960, 0);

    Renderer renderer;
    renderer_init(&renderer);

    int tick = 0;
    for (;;) {
        draw_scene(&renderer, tick++);
        present(&renderer);
    }
    return 0;
}
