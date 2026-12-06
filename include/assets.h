//Para assets de todo tipo usados no jogo: texturas, áudio, texto, binário, etc

#ifndef ASSETS_H
#define ASSETS_H

#define TAM_CELULA 16 //celula base pro tamanho de todos os sprites, especialmente os do mapa

typedef struct MenuAssets
{
    Texture2D titulo;
    Texture2D botoes;
    Texture2D background;
    Music musica;
} MenuAssets;

typedef struct Sprite{
    int tema;
    Texture2D player;
    Texture2D inimigo;
    Texture2D plataforma;
    Texture2D escada;
    Texture2D porta;
    Texture2D fundo;
    Texture2D borda;
} Sprite;

//Essa função carrega todos os arquivos de textura e áudio do menu
MenuAssets menu_carregar(void);

//Essa função descarrega todos os arquivos de textura e áudio do menu
void menu_descarregar(MenuAssets *menu);


#endif