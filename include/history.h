#ifndef HISTORY_H
#define HISTORY_H

#include "board.h"

typedef struct {
    Game *items;     /* tableau alloué avec malloc */
    int   count;     /* nombre de parties sauvegardées */
    int   capacity;  /* nombre de cases allouées */
} History;

void history_init(History *h);
int  history_push(History *h, const Game *g);  /* 1 si ok, 0 si plus de mémoire */
int  history_pop(History *h, Game *g);         /* 1 si ok, 0 si l'historique est vide */
void history_free(History *h);
int count_repetitions(const History *h, const Game *g);

#endif
