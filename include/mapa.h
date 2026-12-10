//Para structs e funções relacionadas ao mapa
#ifndef MAPA_H
#define MAPA_H

#include "ambiente.h"
#include "obstaculos.h"
#include "assets.h"

//!Funções
//Essa função mede as dimensões do mapa
void medir_mapa(const char *texto, int *lin, int *col);

//Essa preenche a matriz Mapa com os caracteres do arquivo .txt, com cada caractere representando um tile
void preencher_mapa(const char *texto, int lin, int col, char mapa[][col]);

//Essa função "atribui tipos" para cada célula da grade da tela
void gerar_mapa(int lin, int col, char map[][col], Plataforma plats[], Porta portas[], Escada escadas[], Inimigo inimigos[]);

//Essa função desenha o plano de fundo
void desenhar_fundo(int lin, int col, LevelAssets assets);

//Essa fução desenha todos os elementos do mapa
void desenhar_mapa(int lin, int col, char map[][col], Plataforma plats[], Porta portas[], Escada escadas[], Inimigo inimigos[], LevelAssets assets);

//Essa função desenha a borda em volta do jogo
void desenhar_borda(int lin, int col, LevelAssets assets);


#endif