//Bibliotecas
#include "raylib.h"
#include "assets.h"

//Essa função carrega todos os arquivos de textura e áudio do menu
MenuAssets menu_carregar(void){
    Texture2D titulo = LoadTexture("resources/sprites/menu_title.png");
    Texture2D botoes = LoadTexture("resources/sprites/menu_buttons.png");
    Texture2D background = LoadTexture("resources/sprites/menu_background.png");
    Music musica = LoadMusicStream("resources/music/menu_theme.ogg");

    MenuAssets menu = {titulo, botoes, background, musica};
    return menu;
}

//Essa função descarrega todos os arquivos de textura e áudio do menu
void menu_descarregar(MenuAssets *menu){
    UnloadTexture(menu->titulo);
    UnloadTexture(menu->botoes);
    UnloadTexture(menu->background);
    UnloadMusicStream(menu->musica);
}

