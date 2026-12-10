#include "ranking.h"
#include "sistema.h"
#include "raylib.h"
#include "menu.h"
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <math.h>

#define RANKING "resources/ranking/placar.bin"
#define TAM 10 //maximo de jogadores no ranking
#define NOME 20 //quantidade max de caracteres no nome

//!Estou declarando o arquivo como variavel global, já que todas as funções irão acessa-la
//Cada função é responsável por abrir e fechar o arquivo
//Adicionando o static na frente como boa prática para mostrar que é privada a esse modulo
static FILE *arquivo;

void rank_player(Placar placar,MenuAssets menu){
    //calcula a pontuação com base na media dos tempos das fases concluidas e na quantidade de fases concluidas (as quais ja estão salvas no campo)
    if(placar.pontuacao>0){
        double media = placar.tempo/placar.pontuacao;
        placar.pontuacao = ((double)pow((int)placar.pontuacao, (int)placar.pontuacao))/media; //aumenta de forma exponencial, para recompensar quem passa por mais níveis
    }
    else placar.pontuacao = 0; //Quem não passar da primeira fase não ganha ponto
    int nro = 0; //quantidade de resgitros no placar
    Placar rank[TAM+1] = {0}; //os registros do placar

    //Se o jogador se classificou
    if(read_placar(placar, &nro, rank) == 1){
        int confirmado = 0; //flag para ver se confirmou
        int nome_atual = 0; //para ir registrando o tamanho do nome sendo inserido
        //Até o jogador apertar ENTER ou o nome atingir o limite de 20 caracteres, ele registra o nome
        while(!confirmado && nome_atual<=NOME && !WindowShouldClose()){
            int car = GetCharPressed();// pega o primeiro caractere do frame

            while(car > 0){// esvazia a fila
                if(car >= 32 && car <= 125 && nome_atual < NOME){ //registra números, letras e caraceres especiais
                    placar.nome[nome_atual] = (char)car;
                    nome_atual++;
                    placar.nome[nome_atual] = '\0';
                }
                car = GetCharPressed();// pega o próximo
            }

            if(IsKeyPressed(KEY_BACKSPACE) && nome_atual>0){ //para poder apagar uma letra
                nome_atual--;
                placar.nome[nome_atual] = '\0';
            }

            if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) && nome_atual > 0) //para confirmar e passar para a próxima tela
                confirmado = 1;

            BeginDrawing();
            ClearBackground(BLACK);
            Camera2D camera = camera_quadrada();
            BeginMode2D(camera);
            DrawTexture(menu.ranking, 0, 0, WHITE);
            DrawText("Digite seu nome e", 16, 16, 8, BLACK);
            DrawText("aperte ENTER:", 16, 24, 8, BLACK);
            DrawText(placar.nome, 32, 32, 8, BLACK);
            EndMode2D();
            EndDrawing();
        }
       
        strcpy(rank[nro].nome, placar.nome); //coloca o nome registrado na estrutura de placar do jogador atual

        //adiciona ele o ranking
        add_player(nro, rank);

        //mostra o placar atual
        show_placar(menu);
    }
    else{ //se o jogador não se classificou
        //só mostra o ranking atual
        show_placar(menu);
    }
}

int read_placar(Placar placar, int *nro, Placar *rank){
    int rankeou = 0; //começa assumindo que não conseguiu se classificar
    int i = 0;
    arquivo = fopen(RANKING, "rb");

    if(!arquivo){ //caso o arquivo não exista, adiciona o jogador como primeiro lugar
        rank[0] = placar;
        return 1;
    }
    
    //Lendo o arquivo de ranking, vendo se o jogador está entre os top 10
    while(i < TAM && fread(&rank[i], sizeof(Placar), 1, arquivo) == 1){
        (*nro)++;

        if(rank[i].pontuacao<placar.pontuacao)
            rankeou = 1;

        i++;
    }

    fclose(arquivo);

    if(*nro<TAM) //caso haja menos que 10 registro, o jogador também se classifica
        rankeou = 1;

    //Se o jogador classificou, ele é adicionado no final no vetor, pra depois ser organizado
    if(rankeou)
        rank[i] = placar;

    return rankeou;
    
}

void add_player(int nro, Placar *rank){
    //faz um bubble sort do vetor
    int i, trocou, fim;
    Placar aux;
    fim = nro;
    do{
        trocou = 0;
        for(i=0; i<fim; i++){
            if(rank[i].pontuacao<rank[i+1].pontuacao){
                aux = rank[i];
                rank[i] = rank[i+1];
                rank[i+1] = aux;
                trocou = 1;
            }
        }
        fim--;
    }while(trocou == 1);

    //Reescreve o arquivo, ignorando a última posição do vetor caso haja 10 registros
    int total = nro + 1;
    if(total>TAM) total = TAM;
    arquivo = fopen(RANKING, "wb");
    if(arquivo){
        for(i=0; i<total; i++){
            fwrite(&rank[i], sizeof(Placar), 1, arquivo);
        }
    }
    fclose(arquivo);
}

//mostra o placar
void show_placar(MenuAssets menu){
    Placar ranking[TAM] = {0};
    int i = 0;
    arquivo = fopen(RANKING, "rb");

    //le o arquivo e registra em uma matriz temporaria
    if(arquivo){
        while(i < TAM && fread(&ranking[i], sizeof(Placar), 1, arquivo) == 1){
            i++;
        }

        fclose(arquivo);
    }

    //musica
    PlayMusicStream(menu.ranking_theme);

    //desenha o ranking, só sai quando o jogador apertar espaço
    int exit = 0;
    while(!exit && !WindowShouldClose()){
        UpdateMusicStream(menu.ranking_theme);
        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode2D(camera_quadrada());
        DrawTexture(menu.ranking, 0, 0, WHITE);
        DrawText("RANKING - aperte", 16, 16, 8, BLACK);
        DrawText("ESPACO para sair", 16, 24, 8, BLACK);
        for(int j = 0; j < i; j++){
            DrawText(TextFormat("%d. %s %.2lf", j+1, ranking[j].nome,ranking[j].pontuacao), 6, 38 + j*12, 8, BLACK);
        }
        EndMode2D();
        EndDrawing();

        if(IsKeyPressed(KEY_SPACE)) exit = 1;
    }
    StopMusicStream(menu.ranking_theme);
}