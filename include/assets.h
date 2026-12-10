//Para assets de todo tipo usados no jogo: texturas, áudio, texto, binário, etc
#ifndef ASSETS_H
#define ASSETS_H

#include "raylib.h"

#define TAM_CELULA 16 //celula base pro tamanho de todos os sprites, especialmente os do mapa

//!Structs
//guarda os assets do menu inicial, de pausa e ranking
typedef struct MenuAssets
{
    Texture2D titulo;
    Texture2D menu_botoes;
    Texture2D background;
    Music main_theme;
    Texture2D ranking;
    Music ranking_theme;
    Texture2D pause_botoes;
    Music pause_theme;
} MenuAssets;

//guarda os assets dos levels e da tela de end game
typedef struct LevelAssets{
    //assets do mapa
    int tema;
    Texture2D player;
    Texture2D inimigo;
    Texture2D plataforma;
    Texture2D escada;
    Texture2D porta;
    Texture2D fundo;
    Texture2D borda;
    Music musica;
    
    //assets da tela de end game
    Texture2D endscreen;
    Music vitoria;
    Music derrota;
} LevelAssets;

//!Funções
//Essa função carrega todos os arquivos de textura e áudio do menu
MenuAssets menu_carregar(void);

//Essa função descarrega todos os arquivos de textura e áudio do menu
void menu_descarregar(MenuAssets *menu);

//Essa função carrega todos os arquivos de textura e áudio dos levels
LevelAssets level_carregar(void);

//Essa função descarrega todos os arquivos de textura e áudio dos levels
void level_descarregar(LevelAssets *assets);


#endif