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


int main(){
    //inicializações gráficas
    InitWindow(LARGURA, ALTURA, "JOGO");
    SetTargetFPS(60);
    ToggleFullscreen(); //tela cheia
    InitAudioDevice(); //prepara o jogo pra tocar músicas
   
    //carrega todos os assets do jogo e salva na struct assets
    LevelAssets assets = level_carregar();

    //importante para as funções de gerar e desenhar mapa, guarda a largura e altura da tela
    //Já que usamos tela cheia, cada tela pode ter um tamanho diferente
    Vector2 ScreenSize = {GetScreenWidth(), GetScreenHeight()};

    //carrega os assets dos menus
    MenuAssets menu = menu_carregar();
    
    //variáveis do placar, da troca de fase e para o loop do jogo
    Placar placar = {0};
    Cronometro timer = {0};
    int fase_rodando = 0;
    int jogando, fase_atual, jogo_ativo;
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
        //Menu inicial, para escolher entre as opções de novo jogo, ranking e sair
        switch (menu_executar(&menu)) {
            case MENU_NOVO_JOGO:
                //começa a tocar a música tema do jogo
                PlayMusicStream(assets.musica);
                jogando = 1;
                fase_atual = 1;
                placar = (Placar){0};
                
                //Loop principal do jogo
                while(jogando && !WindowShouldClose()){
                    //Para o começo de cada fase
                    phase_begin(&timer, &fase_rodando, &jogo_ativo);

                    //!Processamento do mapa/fase

                    //define qual vai ser a textura dos tiles do mapa
                    assets.tema = fase_atual - 1;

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

                    preencher_mapa(texto, lin, col, Mapa); //gerando o mapa a partir da matriz
                    UnloadFileText(texto);   //terminou de usar o texto, pode liberar a memória de novo

                    gerar_mapa(lin, col, Mapa, plataformas, portas, escadas, inimigos);

                    //declaracao do jogador com base na posição da porta de inicio, decidida na geração do mapa
                    Player player = {{portas[0].hitbox.x, portas[0].hitbox.y, TAM_CELULA * 0.7, TAM_CELULA * 0.8}, 1, 1, 0, 0, 1, 1, 0, 0.0, 0, 0};

                    //!processamento dos frames e movimentação
                    //Loop interno do jogo (após ja ser iniciado)
                    while(jogo_ativo && !WindowShouldClose()){
                        Vector2 pos;
                        if (fase_rodando) { //fase_rodando é para identificar que a fase não está pausada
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
                            UpdateMusicStream(assets.musica);

                            //movimento do(s) inimigo(s)
                            enemy_move(inimigos, plataformas, escadas, dt);

                            //Fazendo checagens
                            colisao_plataformas(&player, plataformas);
                            perder_vida(&player, inimigos);
                            game_over(&player, &timer, &fase_rodando, &jogando, &jogo_ativo);
                            phase_end(&player, portas, &placar, &fase_atual, &timer, &fase_rodando, &jogando, &jogo_ativo);

                            //Atualização da frame
                            //calcula a posição pro sprite do player sempre centralizado e "no pé" da hitbox
                            pos.x = roundf(player.hitbox.x + player.hitbox.width / 2 - TAM_CELULA / 2.0);
                            pos.y = roundf(player.hitbox.y + player.hitbox.height - TAM_CELULA);
                            
                            //Atualização do timer
                            timer_func(&timer);
                        }
                        if (jogo_ativo) pause(&fase_rodando, &timer); //verificação para ver se o jogo está pausado

                        if (jogo_ativo && !fase_rodando){ //desenho para o menu de pause
                            PauseMusicStream(assets.musica);
                            switch (menu_pausa(&menu)){
                            case PAUSA_CONTINUAR:
                                fase_rodando = 1;
                                timer.tempo_inicial = GetTime();
                                timer.rodando = 1;
                                ResumeMusicStream(assets.musica);
                                break;
                            case PAUSA_MENU:
                                StopMusicStream(assets.musica);
                                jogo_ativo = 0;
                                jogando = 0;
                                break;
                            case PAUSA_SAIR:
                                StopMusicStream(assets.musica);
                                jogo_ativo = 0;
                                jogando = 0;
                                sair = 1;
                                break;
                            }
                        }
                        BeginDrawing();
                        if(fase_rodando){ //desenho da frame do jogo quando não está pausado
                            //Para desenhar o ambiente, o jogador e os inimigos
                            BeginMode2D(camera);
                            desenhar_fundo(lin, col, assets);
                            desenhar_mapa(lin, col, Mapa, plataformas, portas, escadas, inimigos, assets);
                            Rectangle source = {player.frame * TAM_CELULA, player.is_on_stair * TAM_CELULA, player.direcao * TAM_CELULA, TAM_CELULA};
                            Rectangle dest = {pos.x, pos.y, TAM_CELULA, TAM_CELULA};
                            DrawTexturePro(assets.player, source, dest, (Vector2){0, 0}, 0, WHITE);
                            desenhar_borda(lin, col, assets);
                            EndMode2D();
                            
                            //para desenhar timer
                            int tamanhoFonte = 40, margem = 20;
                            const char *tempo = TextFormat("%02d:%02d.%02d", timer.minutos, timer.segundos, timer.centesimos);
                            int larguraTexto = MeasureText("00:00.00", tamanhoFonte);
                            int x = ScreenSize.x - larguraTexto - margem;
                            DrawText(tempo, x, margem, tamanhoFonte, WHITE);

                            //para desenhar o numero da fase
                            const char *fase = TextFormat("Fase %d", fase_atual);
                            x = margem;
                            DrawText(fase, x, margem, tamanhoFonte, WHITE);
                        }
                        EndDrawing();
                    }

                    //Limpando as texturas da fase atual
                    free(Mapa); free(plataformas); free(escadas); free(inimigos);

                    //testa as duas condições de fim de jogo e define qual vai ser a tela final baseado nisso
                    if (player.vida <= 0 || fase_atual > N_FASES) {
                        StopMusicStream(assets.musica);
                        end_screen(player.vida > 0, assets);
                        rank_player(placar, menu);
                    }

                    //Fechando o jogo
                    if (WindowShouldClose() || !FileExists(TextFormat("resources/maps/mapa%d.txt", fase_atual))) {
                        jogando = 0;
                    }
                }
                break;

            case MENU_RANKING:
                show_placar(menu); //mostra o placar
                break;

            case MENU_SAIR:
                sair = 1; //sai do jogo
                break;
        }
    }

    //Fim do programa
    menu_descarregar(&menu);
    level_descarregar(&assets);

    
    CloseAudioDevice();
    CloseWindow();
    return 0;
}