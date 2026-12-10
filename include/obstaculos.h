//Para structs e funções relacionadas à coisas que podem machucar o jogador(inimigos)
#ifndef OBSTACULOS_H
#define OBSTACULOS_H

#include "raylib.h"
#include "ambiente.h"

typedef struct Inimigo{
    Rectangle hitbox; //localização do objeto, assim como onde colisões são detectadas
    Color cor; //Utilizado no começo antes das texturas
    int direcao; //para qual direção o inimigo deve andar (1 para direita e -1 para esquerda)
    int virar; //virar é uma flag pra mudar de direção
}Inimigo;

void enemy_move(Inimigo inimigos[], Plataforma plataformas[], Escada escadas[], float dt);

#endif