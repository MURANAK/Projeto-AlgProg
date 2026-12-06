//Bibliotecas
#include "raylib.h"
#include "menu.h"
#include "assets.h"
#include <math.h>

#define TAM_MENU 160 //o menu vai ser 160x160, oq seria equivalente a 10 tiles de uma fase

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

OpcoesMenu menu_executar(MenuAssets *menu){

    //é utilizado pra centralizar o menu na tela e garantir que ele tenha o tamanho certo
    Vector2 ScreenSize = {GetScreenWidth(), GetScreenHeight()};
    Camera2D camera = {
        .offset = {roundf(ScreenSize.x / 2), roundf(ScreenSize.y / 2)},
        .target = {TAM_MENU / 2.0f, TAM_MENU / 2.0f},
        .rotation = 0,
        .zoom = fmaxf(1.0f, fminf(ScreenSize.x / TAM_MENU, ScreenSize.y / TAM_MENU))
    };

    //flag que controla se o usuário selecionou alguma opção do menu e confirmou e qual foi a escolhida
    int selecionou = -1;
    int opcao = 0;

    //começa a tocar a música do menu
    PlayMusicStream(menu->musica);

    while(selecionou == -1 && !WindowShouldClose()) {

        //para atualizar o buffer do áudio
        UpdateMusicStream(menu->musica);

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
            DrawTextureRec(menu->botoes, source, (Vector2){r.x, r.y}, WHITE);
        }

        EndMode2D();
        EndDrawing();
    }

    StopMusicStream(menu->musica);

    if (selecionou == -1) {
        selecionou = MENU_SAIR;
    }
    return (OpcoesMenu)selecionou;
}