#ifndef MONOPOLY_GAME_H
#define MONOPOLY_GAME_H

#define BOARD_SPACES 40
#define PLAYER_COUNT 2

typedef struct {
    const char *name;
    int price;
    int rent;
    int group;
    int kind;
} BoardSpace;

typedef struct {
    int position;
    int money;
    int jail_turns;
} Player;

typedef struct {
    Player players[PLAYER_COUNT];
    signed char owner[BOARD_SPACES];
    int current_player;
    int last_roll;
    int game_over;
} GameState;

extern const BoardSpace board[BOARD_SPACES];
void game_init(GameState *g);
int game_roll(GameState *g, unsigned int *seed);
int game_move_current(GameState *g, int steps);
int game_buy_current(GameState *g);
int game_pay_rent(GameState *g);

#endif
