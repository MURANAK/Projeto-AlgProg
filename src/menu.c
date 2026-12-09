//Bibliotecas
#include "raylib.h"
#include "menu.h"
#include "assets.h"
#include <math.h>

//dimensões dos relementos relacionados com desenhar o título
#define LARG_TITULO 134
#define ALT_TITULO 58
#define ESP_TITULO 13

//dimensões dos elementos relacionados com dsenhar os botões
#define LARG_BOTAO 96
#define ALT_BOTAO 16
#define ESP_BOTAO 7
#define X_BOTOES ((TAM_MENU - LARG_BOTAO) / 2)
#define Y_BOTOES (ESP_TITULO + ALT_TITULO - 3)




//função auxiliar que só existe dentro desse arquivo, serve só pra gerar o retângulo com a posição dos botões
//deixa mais modular, facilita pra adicionar mais botões se quiser depois (não vai ser o caso, mas enfim)
static Rectangle retangulo_botao(int i){
    return (Rectangle){ X_BOTOES, Y_BOTOES + i * (ALT_BOTAO + ESP_BOTAO), LARG_BOTAO, ALT_BOTAO };
}

//é utilizado pra centralizar o menu na tela e garantir que ele tenha o tamanho certo
Camera2D camera_quadrada(void){
    Vector2 tela = { GetScreenWidth(), GetScreenHeight() };
    return (Camera2D){
        .offset = {roundf(tela.x / 2), roundf(tela.y / 2)},
        .target = {TAM_MENU / 2.0f, TAM_MENU / 2.0f},
        .rotation = 0,
        .zoom = fmaxf(1.0f, fminf(tela.x / TAM_MENU, tela.y / TAM_MENU))
    };
}

OpcoesMenu menu_executar(MenuAssets *menu){
    
    Camera2D camera = camera_quadrada();

    //flag que controla se o usuário selecionou alguma opção do menu e confirmou e qual foi a escolhida
    int selecionou = -1;
    int opcao = 0;

    //começa a tocar a música do menu
    PlayMusicStream(menu->main_theme);

    while(selecionou == -1 && !WindowShouldClose()) {

        //para atualizar o buffer do áudio
        UpdateMusicStream(menu->main_theme);

        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            opcao = (opcao + 1) % MENU_TOTAL; //o % MENU_TOTAL é pra fazer ele voltar pra primeira opção se for o máximo pra baixo
        }
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            opcao = (opcao - 1 + MENU_TOTAL) % MENU_TOTAL; //o + MENU_TOTAL é pra fazer nunca dar um número negativo
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
            selecionou = opcao;
        }

        //parte que atualiza os frames e desenha as coisas na tela
        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode2D(camera);

        DrawTexture(menu->background, 0, 0, WHITE); //desenha o plano de fundo
        DrawTexture(menu->titulo, (TAM_MENU - LARG_TITULO) / 2, ESP_TITULO , WHITE); //desenha o título centralizado

        for (int i = 0; i < MENU_TOTAL; i++){
            Rectangle r = retangulo_botao(i);
            Rectangle source = { (i == opcao) ? 0 : LARG_BOTAO , i * ALT_BOTAO, LARG_BOTAO, ALT_BOTAO};
            DrawTextureRec(menu->menu_botoes, source, (Vector2){r.x, r.y}, WHITE);
        }

        EndMode2D();
        EndDrawing();
    }

    StopMusicStream(menu->main_theme);

    if (selecionou == -1) {
        selecionou = MENU_SAIR;
    }
    return (OpcoesMenu)selecionou;
}


void end_screen(int vitoria, LevelAssets assets){
    int tela_x = GetScreenWidth();
    int tela_y = GetScreenHeight();

    //separa o sprite do game over, 0 = game over, 1 = you won
    int endscreen_w = assets.endscreen.width / 2;
    int endscreen_h = assets.endscreen.height;
    Rectangle frame = { (vitoria ? 1 : 0) * endscreen_w, 0, endscreen_w, endscreen_h };

    //faz aparecer ocupando uma certa porcentagem da tela
    int resize_w = (int)(tela_x * 0.3); //O 0.3 é a porcentagem
    int resize_h = resize_w * endscreen_h / endscreen_w;
    Rectangle dest = { (tela_x - resize_w) / 2, (tela_y - resize_h) / 2, resize_w, resize_h };   //centro exato da tela

    int prosseguir = 0;

    Music musica = vitoria ? assets.vitoria : assets.derrota;
    musica.looping = false;
    PlayMusicStream(musica);

    while (!prosseguir && !WindowShouldClose()){
        UpdateMusicStream(musica);
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(assets.endscreen, frame, dest, (Vector2){0, 0}, 0, WHITE);
        EndDrawing();

        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)){
            prosseguir = 1;
        }
    }
    StopMusicStream(musica);
}

OpcoesPausa menu_pausa (MenuAssets *menu){
    
    Camera2D camera = camera_quadrada();

    int botoes_y = PAUSA_TOTAL * ALT_BOTAO + (PAUSA_TOTAL - 1) * ESP_BOTAO;

    //flag que controla se o usuário selecionou alguma opção do menu e confirmou e qual foi a escolhida
    int selecionou = -1;
    int opcao = 0;

    //começa a tocar a música do menu
    PlayMusicStream(menu->pause_theme);

    while(selecionou == -1 && !WindowShouldClose()) {

        //para atualizar o buffer do áudio
        UpdateMusicStream(menu->pause_theme);

        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            opcao = (opcao + 1) % PAUSA_TOTAL; //o % MENU_TOTAL é pra fazer ele voltar pra primeira opção se for o máximo pra baixo
        }
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            opcao = (opcao - 1 + PAUSA_TOTAL) % PAUSA_TOTAL; //o + MENU_TOTAL é pra fazer nunca dar um número negativo
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
            selecionou = opcao;
        }

        //parte que atualiza os frames e desenha as coisas na tela
        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode2D(camera);

        for (int i = 0; i < PAUSA_TOTAL; i++){
            Rectangle r = {(TAM_MENU - LARG_BOTAO) / 2, (TAM_MENU - botoes_y) / 2 + i * (ALT_BOTAO + ESP_BOTAO), LARG_BOTAO, ALT_BOTAO};
            Rectangle source = { (i == opcao) ? 0 : LARG_BOTAO , i * ALT_BOTAO, LARG_BOTAO, ALT_BOTAO};
            DrawTextureRec(menu->pause_botoes, source, (Vector2){r.x, r.y}, WHITE);
        }

        EndMode2D();
        EndDrawing();
    }

    StopMusicStream(menu->pause_theme);

    if (selecionou == -1) {
        selecionou = PAUSA_SAIR;
    }
    return (OpcoesPausa)selecionou;
}