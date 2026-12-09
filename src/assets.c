//Bibliotecas
#include "raylib.h"
#include "assets.h"

//Essa função carrega todos os arquivos de textura e áudio do menu
MenuAssets menu_carregar(void){

    //importa as texturas
    Texture2D titulo = LoadTexture("resources/sprites/menu_title.png");
    Texture2D botoes = LoadTexture("resources/sprites/menu_buttons.png");
    Texture2D background = LoadTexture("resources/sprites/menu_background.png");
    Texture2D ranking = LoadTexture("resources/sprites/ranking.png");
    Texture2D pause_botoes = LoadTexture("resources/sprites/pause_buttons.png");

    //filtro que garante que elas não vão ser borradas/smoothed quando houver upscaling
    SetTextureFilter(titulo, TEXTURE_FILTER_POINT);
    SetTextureFilter(botoes, TEXTURE_FILTER_POINT);
    SetTextureFilter(background, TEXTURE_FILTER_POINT);
    SetTextureFilter(ranking, TEXTURE_FILTER_POINT);
    SetTextureFilter(pause_botoes, TEXTURE_FILTER_POINT);

    Music main_theme = LoadMusicStream("resources/music/menu_theme.ogg");
    SetMusicVolume(main_theme, 1);
    Music ranking_theme = LoadMusicStream("resources/music/ranking.ogg");
    SetMusicVolume(ranking_theme, 1);
    Music pause_theme = LoadMusicStream("resources/music/STOP.ogg");
    SetMusicVolume(pause_theme, 1);

    MenuAssets menu = {titulo, botoes, background, main_theme, ranking, ranking_theme, pause_botoes, pause_theme};
    return menu;
}

//Essa função descarrega todos os arquivos de textura e áudio do menu
void menu_descarregar(MenuAssets *menu){
    UnloadTexture(menu->titulo);
    UnloadTexture(menu->menu_botoes);
    UnloadTexture(menu->background);
    UnloadMusicStream(menu->main_theme);
    UnloadTexture(menu->ranking);
    UnloadMusicStream(menu->ranking_theme);
    UnloadTexture(menu->pause_botoes);
    UnloadMusicStream(menu->pause_theme);
}

LevelAssets level_carregar(void){

    //importa todas as texturas
    Texture2D player_char = LoadTexture("resources/sprites/player.png");
    Texture2D inimigo = LoadTexture("resources/sprites/goblin.png");
    Texture2D plat_tile = LoadTexture("resources/sprites/floor_tile.png");
    Texture2D escada_tile = LoadTexture("resources/sprites/stair_tile.png");
    Texture2D porta_tile = LoadTexture("resources/sprites/door_tile.png");
    Texture2D fundo = LoadTexture("resources/sprites/background.png");
    Texture2D borda = LoadTexture("resources/sprites/border.png");
    Texture2D endscreen = LoadTexture("resources/sprites/endscreen.png");

    //filtro que garante que elas não vão ser borradas/smoothed quando houver upscaling
    SetTextureFilter(player_char, TEXTURE_FILTER_POINT);
    SetTextureFilter(inimigo, TEXTURE_FILTER_POINT);
    SetTextureFilter(plat_tile, TEXTURE_FILTER_POINT);
    SetTextureFilter(escada_tile, TEXTURE_FILTER_POINT);
    SetTextureFilter(porta_tile, TEXTURE_FILTER_POINT);
    SetTextureFilter(fundo, TEXTURE_FILTER_POINT);
    SetTextureFilter(borda, TEXTURE_FILTER_POINT);
    SetTextureFilter(endscreen, TEXTURE_FILTER_POINT);

    Music main_theme = LoadMusicStream("resources/music/main_theme.ogg");
    SetMusicVolume(main_theme, 1);
    Music vitoria = LoadMusicStream("resources/music/you_won.ogg");
    SetMusicVolume(vitoria, 1);
    Music derrota = LoadMusicStream("resources/music/game_over.ogg");
    SetMusicVolume(derrota, 1);

    LevelAssets assets = {0, player_char, inimigo, plat_tile, escada_tile, porta_tile, fundo, borda, main_theme, endscreen, vitoria, derrota};
    return assets;
}


void level_descarregar(LevelAssets *assets){

    //descarrega todos os arquivos salvos na variável assets
    UnloadTexture(assets->player); 
    UnloadTexture(assets->plataforma);
    UnloadTexture(assets->escada); 
    UnloadTexture(assets->porta); 
    UnloadTexture(assets->inimigo); 
    UnloadTexture(assets->fundo); 
    UnloadTexture(assets->borda);
    UnloadMusicStream(assets->musica);
    UnloadTexture(assets->endscreen);
    return;
}