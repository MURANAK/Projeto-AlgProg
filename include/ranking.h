#ifndef RANKING_H
#define RANKING_H

#include "sistema.h"
#include "assets.h"

//!Funções
//função principal que chama as outras, a "main" do ranking
void rank_player(Placar placar, MenuAssets menu);

//lê o arquivo placar.bin e verifica se o jogador se classificou
int read_placar(Placar placar, int *nro, Placar *rank);

//adiciona o jogador na colocação correta do ranking
void add_player(int nro, Placar *rank);

//cuida da parte visual, imprimindo as coisas na tela
void show_placar(MenuAssets menu);


#endif