//para structs e funções relacionadas aos menus do jogo

#ifndef MENU_H
#define MENU_H

#include "raylib.h"
#include "assets.h"

#define TAM_MENU 160 //o menu vai ser 160x160, oq seria equivalente a 10 tiles de uma fase

//!Structs
//é tipo uma struct de constantes, guarda a opção selecionada no menu inicial e o total de opções
typedef enum OpcoesMenu {
    MENU_NOVO_JOGO, //começa com 0 e aumenta em 1 a cada item da lista
    MENU_RANKING, // vale 1
    MENU_SAIR, // vale 2
    MENU_TOTAL //não é uma opção, conta quantas opções existem, vale 3
}  OpcoesMenu;

//mesma coisa que a anterior, só que pro menu de pausa
typedef enum OpcoesPausa {
    PAUSA_CONTINUAR,
    PAUSA_MENU,
    PAUSA_SAIR,
    PAUSA_TOTAL
} OpcoesPausa;

//!Funções
//centraliza o menu na tela e dá o zoom pra ele ter o tamanho certo
Camera2D camera_quadrada(void);

//faz a lógica e desenha menu principal, retorna a opção selecionada
OpcoesMenu menu_executar(MenuAssets *menu);

//desenha a tela de fim de jogo e toca a música
void end_screen(int vitoria, LevelAssets assets);

//faz a lógica e desenha o menu de pausa, retorna a opção selecionada
OpcoesPausa menu_pausa(MenuAssets *menu);


#endif