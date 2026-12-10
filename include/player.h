//Para structs e funções relacionadas ao jogador(movimento, gravidade, etc)
#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

//!Structs
//guarda as informações relacionadas ao jogador
typedef struct Player{
    Rectangle hitbox; //localização do objeto, assim como onde colisões são detectadas
    int vida; //para monitorar a vida do jogador, só tem 1 vida
    int mov_hor, subida, descida; //flags para ver qual tipo de movimento o jogador pode realizar, 1 é verdadeiro, 0 é falso
    int direcao; //flag pra controlar a direção que o player tá olhando, 1 é direita e -1 é esquerda
    int is_on_ground; //se o jogador está no chão, 1 é verdadeiro, 0 é falso
    int is_on_stair; //se o jogador está em uma escada, 1 é verdadeiro, 0 é falso
    float acel_vertical; //quando esta no chão a aceleração é 0, quando está caindo a aceleração vai aumentando
    int frame; //o frame da animação que o player se encontra no momento
    float tempo_anim; //mete o tempo transcorrido, usado pra calcular quando que tem que trocar o frame da animação
}Player;

typedef struct Plataforma Plataforma;
typedef struct Escada Escada;
typedef struct Inimigo Inimigo;

//!Funções
//função principal da movimentação do jogador, a "main" da movimentação
void player_move(Vector2 tela, Player *player, float dt, Plataforma *plataformas, Escada *escadas);

//cuida da movimentação horizontal
void player_move_hor(Player *player, float dt);

//cuida do pulo
void player_jump(Player *player, float dt, Plataforma *plataformas);

//detecta se o jogador está em uma escada e muda suas permissões de movimento de acordo
void player_climb(Player *player, Escada *escadas);

//tira vida do jogador ao entrar em contato com um inimigo
void perder_vida(Player *player, Inimigo *inimigos);

//verifica o estado do jogador (andando, parado, na escada) e atualiza os frames da animação de acordo
void atualizar_animacao(Player *player, float dt);


#endif