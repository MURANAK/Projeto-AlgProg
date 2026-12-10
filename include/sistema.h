//Para structs e funções relacionadas ao sistema (tela, etc)
#ifndef SISTEMA_H
#define SISTEMA_H

#include "raylib.h"
#include "player.h"
#include "obstaculos.h"
#include "ambiente.h"
#include <time.h>

#define N_FASES 5

//!Structs
//
typedef struct Placar { 
    char nome[21]; //nome do jogador
    double pontuacao; //pontuação, inicialmente só registra o número de fases completas, depois é usado para registrar a pontuação final calculada em rank_player()
    double tempo; //o tempo total, que depois será tranformado em média
} Placar;

//
typedef struct Cronometro{
    double tempo_acumulado; //tempo total acumulado, serve para registrar o tempo que passou sem considerar tempo pausado
    double tempo_atual; //o tempo que está passando
    double tempo_inicial; //o tempo do começo da fase ou logo após despausar o jogo
    int minutos, segundos, centesimos; //separação do tempo para poder mostrar na tela depois
    int rodando; //ve se o timer já foi iniciado
}Cronometro;

//!Funções
//não deixa o jogador ultrapassar dos limites da tela
void ficar_na_tela(Player *player, Vector2 tela);

//preprando/fazendo reset de elementos no começo das fase
void phase_begin(Cronometro *timer, int *fase_rodando, int *ativo);

//vendo se o jogador morreu e finalizando o jogo se necessário
void game_over(Player *player, Cronometro *timer, int *fase_rodando, int *jogando, int *ativo);

//vendo se o jogador chegou ao final, finalizando a fase/o jogo se necessário
void phase_end(Player *player, Porta portas[], Placar *placar, int *fase_atual, Cronometro *timer, int *fase_rodando, int *jogando, int *ativo);

//timer
void timer_func(Cronometro *timer);

//sistema de pausa
void pause(int *estado_jogo, Cronometro *timer);


#endif