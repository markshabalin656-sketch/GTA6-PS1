#include "game.h"

enum { SPACE_STREET=0, SPACE_START=1, SPACE_JAIL=2,
       SPACE_FREE=3, SPACE_GOTO_JAIL=4, SPACE_EVENT=5,
       SPACE_STATION=6, SPACE_UTILITY=7 };

const BoardSpace board[BOARD_SPACES] = {
    {"START",0,0,-1,SPACE_START},
    {"Old Town Road",60,2,0,SPACE_STREET},
    {"Community Chest",0,0,-1,SPACE_EVENT},
    {"Harbour Lane",60,4,0,SPACE_STREET},
    {"Income Tax",0,0,-1,SPACE_EVENT},
    {"Central Station",200,25,-1,SPACE_STATION},
    {"Maple Street",100,6,1,SPACE_STREET},
    {"Chance",0,0,-1,SPACE_EVENT},
    {"Garden Street",100,6,1,SPACE_STREET},
    {"Market Street",120,8,1,SPACE_STREET},
    {"Jail / Visit",0,0,-1,SPACE_JAIL},
    {"River Road",140,10,2,SPACE_STREET},
    {"Water Works",150,0,-1,SPACE_UTILITY},
    {"Hill Street",140,10,2,SPACE_STREET},
    {"Station Road",160,12,2,SPACE_STREET},
    {"West Station",200,25,-1,SPACE_STATION},
    {"Pine Avenue",180,14,3,SPACE_STREET},
    {"Community Chest",0,0,-1,SPACE_EVENT},
    {"Lake Avenue",180,14,3,SPACE_STREET},
    {"Forest Avenue",200,16,3,SPACE_STREET},
    {"Free Parking",0,0,-1,SPACE_FREE},
    {"Museum Road",220,18,4,SPACE_STREET},
    {"Chance",0,0,-1,SPACE_EVENT},
    {"Theatre Street",220,18,4,SPACE_STREET},
    {"King Street",240,20,4,SPACE_STREET},
    {"North Station",200,25,-1,SPACE_STATION},
    {"Hilltop Avenue",260,22,5,SPACE_STREET},
    {"Canal Road",260,22,5,SPACE_STREET},
    {"Electric Works",150,0,-1,SPACE_UTILITY},
    {"Garden Avenue",280,24,5,SPACE_STREET},
    {"Go To Jail",0,0,-1,SPACE_GOTO_JAIL},
    {"Sunset Boulevard",300,26,6,SPACE_STREET},
    {"Harbour View",300,26,6,SPACE_STREET},
    {"Community Chest",0,0,-1,SPACE_EVENT},
    {"Grand Avenue",320,28,6,SPACE_STREET},
    {"South Station",200,25,-1,SPACE_STATION},
    {"Chance",0,0,-1,SPACE_EVENT},
    {"Park Avenue",350,35,7,SPACE_STREET},
    {"Luxury Tax",0,0,-1,SPACE_EVENT},
    {"Royal Avenue",400,50,7,SPACE_STREET}
};

void game_init(GameState *g) {
    int i;
    g->players[0].position = 0;
    g->players[0].money = 1500;
    g->players[0].jail_turns = 0;
    g->players[1].position = 0;
    g->players[1].money = 1500;
    g->players[1].jail_turns = 0;
    for(i=0;i<BOARD_SPACES;i++) g->owner[i] = -1;
    g->current_player = 0;
    g->last_roll = 0;
    g->game_over = 0;
}

int game_roll(GameState *g, unsigned int *seed) {
    *seed = (*seed * 1103515245u) + 12345u;
    g->last_roll = (int)(((*seed >> 16) % 6u) + 1u);
    return g->last_roll;
}

int game_move_current(GameState *g, int steps) {
    Player *p = &g->players[g->current_player];
    int old = p->position;
    int next;
    if(steps < 1 || steps > 12 || g->game_over) return -1;
    next = (old + steps) % BOARD_SPACES;
    if(old + steps >= BOARD_SPACES) p->money += 200;
    p->position = next;
    if(board[next].kind == SPACE_GOTO_JAIL) {
        p->position = 10;
        p->jail_turns = 1;
    }
    return p->position;
}

int game_buy_current(GameState *g) {
    int pos = g->players[g->current_player].position;
    int price = board[pos].price;
    if(g->game_over || price <= 0 || g->owner[pos] != -1) return 0;
    if(g->players[g->current_player].money < price) return 0;
    g->players[g->current_player].money -= price;
    g->owner[pos] = (signed char)g->current_player;
    return 1;
}

int game_pay_rent(GameState *g) {
    int pos = g->players[g->current_player].position;
    int owner = g->owner[pos];
    int rent = board[pos].rent;
    if(owner < 0 || owner == g->current_player || rent <= 0) return 0;
    if(g->players[g->current_player].money < rent) {
        g->game_over = 1;
        return -1;
    }
    g->players[g->current_player].money -= rent;
    g->players[owner].money += rent;
    return rent;
}
