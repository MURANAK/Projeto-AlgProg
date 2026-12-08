//para structs e funções relacionadas aos menus do jogo

#ifndef MENU_H
#define MENU_H

#include "raylib.h"
#include "assets.h"

#define TAM_MENU 160 //o menu vai ser 160x160, oq seria equivalente a 10 tiles de uma fase

//é tipo uma struct de constantes, é pra fazer ser fácil expandir o menu num futuro hipotético
typedef enum OpcoesMenu {
    MENU_NOVO_JOGO, //começa com 0 e aumenta em 1 a cada item da lista
    MENU_RANKING, // vale 1
    MENU_SAIR, // vale 2
    MENU_TOTAL //não é uma opção, conta quantas opções existem, vale 3
}  OpcoesMenu;

typedef enum OpcoesPausa {
    PAUSA_CONTINUAR,
    PAUSA_MENU,
    PAUSA_SAIR,
    PAUSA_TOTAL
} OpcoesPausa;

OpcoesMenu menu_executar(MenuAssets *menu);
void end_screen(int vitoria, LevelAssets assets);
Camera2D camera_quadrada(void);
OpcoesPausa menu_pausa(MenuAssets *menu);


#endif