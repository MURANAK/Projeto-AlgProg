//Para assets de todo tipo usados no jogo: texturas, áudio, texto, binário, etc

#ifndef ASSETS_H
#define ASSETS_H

#define TAM_CELULA 16 //celula base pro tamanho de todos os sprites, especialmente os do mapa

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

//Essa função carrega todos os arquivos de textura e áudio do menu
MenuAssets menu_carregar(void);

//Essa função descarrega todos os arquivos de textura e áudio do menu
void menu_descarregar(MenuAssets *menu);

//Essa função carrega todos os arquivos de textura e áudio dos levels
LevelAssets level_carregar(void);

//Essa função descarrega todos os arquivos de textura e áudio dos levels
void level_descarregar(LevelAssets *assets);


#endif