#ifndef RANKING_H
#define RANKING_H
#include "sistema.h"
#include "assets.h"

void rank_player(Placar placar, MenuAssets menu);
int read_placar(Placar placar, int *nro, Placar *rank);
void add_player(int nro, Placar *rank);
void show_placar(MenuAssets menu);

#endif