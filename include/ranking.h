#ifndef RANKING_H
#define RANKING_H
#include "sistema.h"

void rank_player(Placar placar);
int read_placar(Placar placar, int *nro, Placar *rank placar);
void add_player(Placar placar, int nro, Placar *rank placar);
void show_placar();

#endif