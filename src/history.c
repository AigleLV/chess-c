#include <stdlib.h>

#include "history.h"

void history_init(History *h)
{
    h->items = NULL;
    h->count = 0;
    h->capacity = 0; 
}

int history_push(History *h, const Game *g)
{
    /* Tableau plein : on double sa taille (16 cases au premier ajout) */
    if (h->count == h->capacity) {
        int new_capa = 16;
        if (h->capacity > 0) new_capa = h->capacity * 2;

        Game *tmp = realloc(h->items, new_capa * sizeof(Game));
        if (tmp == NULL) return 0;   /* plus de mémoire : l'ancien tableau est intact */

        h->items = tmp;
        h->capacity = new_capa;
    }
    h->items[h->count] = *g;
    h->count++;
    return 1;
}

int history_pop(History *h, Game *g)
{
    if (h->count == 0) return 0;
    else {
        h->count --;
        *g = h->items[h->count];
        return 1;
    }
}

void history_free(History *h)
{
    free(h->items);
    history_init(h);
}

static int same_position(const Game *a, const Game *b)
{
    if (a->turn != b->turn ||
        a->castling != b->castling ||
        a->ep_row != b->ep_row ||
        a->ep_col != b->ep_col){
        return 0;
    }

    for (int li = 0; li <= 7; li++){
        for (int col = 0; col <= 7; col++){
            if (a->board[li][col].type != b->board[li][col].type) return 0;
            if (a->board[li][col].side != b->board[li][col].side) return 0;
        }
    }

    return 1;
}

int count_repetitions(const History *h, const Game *g)
{
    int compt = 1;
    for (int n = 0; n < h->count; n++){
        if (same_position(&h->items[n], g)) compt ++;
    }
    
    return compt;
}

