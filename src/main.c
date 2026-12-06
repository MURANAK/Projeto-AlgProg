//Bibliotecas
#include "raylib.h"
#include "player.h"
#include "ambiente.h"
#include "mapa.h"
#include "obstaculos.h"
#include "sistema.h"
#include "assets.h"
#include "menu.h"
#include "ranking.h"
#include <stdlib.h>
#include <math.h>

//Constantes
// da tela
#define LARGURA 300
#define ALTURA 900

//TODO: placar, menu de pause, menu final com os scores

int main(){
    //inicializações gráficas
    InitWindow(LARGURA, ALTURA, "JOGO");
    SetTargetFPS(60);
    ToggleFullscreen(); //tela cheia pq sim

    //prepara o jogo pra tocar música e carrega o arquivo de áudio
    InitAudioDevice();
    Music main_theme = LoadMusicStream("resources/music/main_theme.ogg");
    SetMusicVolume(main_theme, 1);
\
    //importa todas as texturas
    Texture2D player_char = LoadTexture("resources/sprites/player.png");
    Texture2D inimigo = LoadTexture("resources/sprites/goblin.png");
    Texture2D plat_tile = LoadTexture("resources/sprites/floor_tile.png");
    Texture2D escada_tile = LoadTexture("resources/sprites/stair_tile.png");
    Texture2D porta_tile = LoadTexture("resources/sprites/door_tile.png");
    Texture2D fundo = LoadTexture("resources/sprites/background.png");
    Texture2D borda = LoadTexture("resources/sprites/border.png");

    //filtro que garante que elas não vão ser borradas/smoothed quando houver upscaling
    SetTextureFilter(player_char, TEXTURE_FILTER_POINT);
    SetTextureFilter(inimigo, TEXTURE_FILTER_POINT);
    SetTextureFilter(plat_tile, TEXTURE_FILTER_POINT);
    SetTextureFilter(escada_tile, TEXTURE_FILTER_POINT);
    SetTextureFilter(porta_tile, TEXTURE_FILTER_POINT);
    SetTextureFilter(fundo, TEXTURE_FILTER_POINT);
    SetTextureFilter(borda, TEXTURE_FILTER_POINT);

    Sprite sprites = {0, player_char, inimigo, plat_tile, escada_tile, porta_tile, fundo, borda};

    //importante para as funções de gerar e desenhar mapa, guarda a largura e altura da tela
    //?deixei assim em vez de usar os defines, pra no futuro ser possivel sair e entrar da tela cheia
    Vector2 ScreenSize = {GetScreenWidth(), GetScreenHeight()};

    MenuAssets menu = menu_carregar();
    
    //variáveis do placar e da troca de fase
    Placar placar = {0};
    Cronometro timer = {0};
    int fase_atual = 1; //só para testar o gamer_over()
    int fase_rodando = 0;
    int jogando = 1; //flag pra decidir quando fecha o jogo
    int sair = 0;


    //loop do jogo
    //!O que mudou:
    /*
    Toda aparte de ler o arquivo de texto do mapa agora tá dentro desse loop while, que engloba o
    antigo loop while. O loop while de dentro tá igual como tava antes e esse de fora é só uma
    cópia de toda essa parte do mapa pra dentro de um while
    */
    //?Porque isso?
    /*
    Antes a gente só fazia a leitura e gerava uma mapa uma vez, agora ele atualiza toda vez que o loop
    interno da movimentação e atualização de frames termina. Aí ele consegue atualizar o level
    cada vez que o player chega na porta e também consegue resetar o level quando morre pros inimigos
    */

    //!O que mudou 2:
    /*
    Agora tem um switch case que engloba tudo que tinha antes, então agora são 3 loops, um dentro do outro.
    Isso é pro menu inicial funcionar como um bagulho mais abrangente que o das fases e ficar mais fácil de
    voltar pro menu sem maiores dificuldades.
    Ele usa os valores das constantes que estão no enum lá no menu.h pra diferenciar qual foi a opção
    que foi selecionada e assim definir oq tem q ser feito.
    Por enquanto o do ranking não tem nada.
    */
    while(!WindowShouldClose() && !sair){
            switch (menu_executar(&menu)) {
                case MENU_NOVO_JOGO:
                    //começa a tocar a música tema do jogo
                    PlayMusicStream(main_theme);
                        
                    while(jogando){
                        phase_begin(&timer, &fase_rodando);

                        //!Processamento do mapa/fase

                        //define qual vai ser a textura dos tiles do mapa
                        sprites.tema = fase_atual - 1;

                        //importa o texto do arquivo mapa1.txt
                        char *texto = LoadFileText(TextFormat("resources/maps/mapa%d.txt", fase_atual));
                        //testando se o arquivo é válido
                        if (texto == NULL) {
                            TraceLog(LOG_ERROR, "Nao foi possivel ler o mapa!");
                            CloseWindow();
                            return 1;
                        }

                        //dimensões do mapa
                        int lin, col;
                        medir_mapa(texto, &lin, &col);
                        Vector2 tam_mapa = {col * TAM_CELULA, lin * TAM_CELULA};

                        //define câmera, que é usada pra definir o tamanho dos pixels depois
                        Camera2D camera = {
                            .offset = {roundf(ScreenSize.x / 2), roundf(ScreenSize.y / 2)},
                            .target = {col * TAM_CELULA / 2.0, lin * TAM_CELULA / 2.0},
                            .rotation = 0,
                            .zoom = fmaxf(1.0, fminf(ScreenSize.x / (col * TAM_CELULA), ScreenSize.y / (lin * TAM_CELULA)))
                        };

                        //aloca o espaço na memória dinâmicamente com o calloc, que preenche a matriz com \0
                        char (*Mapa)[col] = calloc(lin, sizeof *Mapa);

                        //structs do mapa, que são definidas a partir do tamanho do mapa usando o calloc
                        Plataforma *plataformas = calloc(lin*col + 1, sizeof *plataformas);
                        Escada *escadas = calloc(lin*col + 1, sizeof *escadas);
                        Inimigo *inimigos = calloc(lin*col + 1, sizeof *inimigos);
                        Porta portas[2] = {0};

                        preencher_mapa(texto, lin, col, Mapa);
                        UnloadFileText(texto);   //terminou de usar o texto, pode liberar a memória de novo

                        gerar_mapa(lin, col, Mapa, plataformas, portas, escadas, inimigos);

                        //declaracao do jogador com base na posição da porta de inicio, decidida na geração do mapa
                        //já que esse jogo é só de computador, então a tela sempre será mais larga que alta, então da para deixar o jogador na vertical
                        Player player = {{portas[0].hitbox.x, portas[0].hitbox.y, TAM_CELULA * 0.7, TAM_CELULA * 0.8}, 1, 1, 0, 0, 1, 1, 0, 0.0};

                        //!processamento dos frames e movimentação
                        while (fase_rodando && !WindowShouldClose()) {
                            //movimentos
                            /*
                            Com o delta time(dt) eu consigo definir a velocidade de acordo com quanto tempo demora para carregar
                            uma frame, em vez de quantas frames por segundo. Sem isso, a movimento do jogador é valocidae*FPS, então
                            um computador com FPS maior se move mais. Com o dt acaba igualando. É meio confuso, eu recomendo você pesquisar
                            sobre isso pra entender melhor
                            */

                            float dt = GetFrameTime();
                            player_move(tam_mapa, &player, dt, plataformas, escadas);
                            atualizar_animacao(&player, dt);

                            //para atualizar o buffer do áudio
                            UpdateMusicStream(main_theme);

                            //movimento do(s) inimigo(s)
                            enemy_move(inimigos, plataformas, dt);

                            //Fazendo checagens
                            colisao_plataformas(&player, plataformas);
                            perder_vida(&player, inimigos);
                            game_over(&player, &placar, &timer, &fase_rodando, &jogando);
                            phase_end(&player, portas, &placar, &fase_atual, &timer, &fase_rodando, &jogando);

                            //Atualização da frame
                            Vector2 pos = {
                                roundf(player.hitbox.x + player.hitbox.width / 2 - TAM_CELULA / 2.0),
                                roundf(player.hitbox.y + player.hitbox.height - TAM_CELULA)
                            }; //calcula a posição pro sprite do player sempre centralizado e "no pé" da hitbox
                            timer_func(&timer);
                            BeginDrawing();
                            BeginMode2D(camera);
                            desenhar_fundo(lin, col, sprites);
                            desenhar_mapa(lin, col, Mapa, plataformas, portas, escadas, inimigos, sprites);
                            Rectangle source = {player.frame * TAM_CELULA, player.is_on_stair * TAM_CELULA, player.direcao * TAM_CELULA, TAM_CELULA};
                            Rectangle dest = {pos.x, pos.y, TAM_CELULA, TAM_CELULA};
                            DrawTexturePro(sprites.player, source, dest, (Vector2){0, 0}, 0, WHITE);
                            desenhar_borda(lin, col, sprites);
                            EndMode2D();
                            
                            //para desenhar timer
                            int tamanhoFonte = 40, margem = 20;
                            const char *texto = TextFormat("%02d:%02d.%02d", timer.minutos, timer.segundos, timer.centesimos);
                            int larguraTexto = MeasureText("00:00.00", tamanhoFonte);
                            int x = ScreenSize.x - larguraTexto - margem;
                            DrawText(texto, x, margem, tamanhoFonte, DARKGRAY);
                            EndDrawing();
                        }

                        free(Mapa); free(plataformas); free(escadas); free(inimigos);

                        if (WindowShouldClose() || !FileExists(TextFormat("resources/maps/mapa%d.txt", fase_atual))) {
                            jogando = 0;
                        }
                    }
                    break;

                case MENU_RANKING:
                    show_placar();
                    break;

                case MENU_SAIR:
                    sair = 1;
                    break;
            }
    }

    menu_descarregar(&menu);
    
    UnloadTexture(player_char); UnloadTexture(plat_tile); UnloadTexture(escada_tile); UnloadTexture(porta_tile); UnloadTexture(inimigo); UnloadTexture(fundo); UnloadTexture(borda);
    UnloadMusicStream(main_theme);

    //Fim do programa
    CloseAudioDevice();
    CloseWindow();
    return 0;
}