#ifndef RANKING_H
#define RANKING_H
#include "sistema.h"

void rank_player(Placar placar);
int read_placar(Placar placar, int *nro, Placar *rank);
void add_player(Placar placar, int nro, Placar *rank);
void show_placar();

#endif