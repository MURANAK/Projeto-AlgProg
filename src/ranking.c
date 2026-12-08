#include "ranking.h"
#include "sistema.h"
#include "raylib.h"
#include <stdio.h>
#include <stddef.h>
#include <string.h>

#define RANKING "resources/ranking/placar.bin"
#define TAM 10 //maximo de jogadores no ranking
#define NOME 20 //quantidade max de caracteres no nome

//!Estou declarando o arquivo como variavel global, já que todas as funções irão acessa-la
//Adicionando o static na frente como boa prática para mostrar que é privada a esse modulo
static FILE *arquivo;

void rank_player(Placar placar){
    //calcula a pontuação com base na media dos tempos das fases concluidas e na quantidade de fases concluidas (as quais ja estão salvas no campo)
    //multiplicando por 1000 para dar um numero mais substancial
    if(placar.pontuacao>0){
        double media = placar.tempo/placar.pontuacao;
        placar.pontuacao = (placar.pontuacao*1000)/media;
    }
    else placar.pontuacao = 0; //Quem não passar da primeira fase não ganha ponto
    int nro = 0; //quantidade de resgitros no placar
    Placar rank[TAM+1] = {0}; //os registros do placar

    if(read_placar(placar, &nro, rank) == 1){
        int confirmado = 0;
        int nome_atual = 0;
        int car;
        //Até o jogador apertar ENTER ou o nome atingir o limite de 20 caracteres, ele registra o nome
        while(!confirmado && nome_atual<=NOME){
            int car = GetCharPressed();        // pega o primeiro caractere do frame

            while(car > 0){                    // esvazia a fila
                if(car >= 32 && car <= 125 && nome_atual < NOME){
                    placar.nome[nome_atual] = (char)car;
                    nome_atual++;
                    placar.nome[nome_atual] = '\0';
                }
                car = GetCharPressed();        // pega o próximo
            }

            if(IsKeyPressed(KEY_BACKSPACE) && nome_atual>0){
                nome_atual--;
                placar.nome[nome_atual] = '\0';
            }

            if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) && nome_atual > 0)
                confirmado = 1;

            BeginDrawing();
            ClearBackground(YELLOW);
            DrawText("Digite seu nome e aperte ENTER:", 40, 40, 40, BLACK);
            DrawText(placar.nome, 40, 120, 40, BLACK);
            EndDrawing();
        }
       
        strcpy(rank[nro].nome, placar.nome);

        //adiciona ele o ranking
        add_player(nro, rank);

        //mostra o placar atual
        show_placar();
    }
    else{
        //só mostra o ranking atual
        show_placar();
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
    while(fread(&rank[i], sizeof(Placar), 1, arquivo) == 1){
        (*nro)++;

        if(rank[i].pontuacao<placar.pontuacao)
            rankeou = 1;

        i++;
    }

    fclose(arquivo);

    if(*nro<TAM)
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

    //Reescreve o arquivo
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

void show_placar(){
    Placar ranking[TAM] = {0};
    int i = 0;
    arquivo = fopen(RANKING, "rb");

    if(arquivo){
        while(fread(&ranking[i], sizeof(Placar), 1, arquivo) == 1){
            i++;
        }

        fclose(arquivo);
    }

    //!Pode colocar aqui para desenhar na tela o raking atual
    int exit = 0;
    while(!exit){
        BeginDrawing();
        ClearBackground(GREEN);
        DrawText("RANKING - aperte ESPACO para sair", 40, 40, 40, BLACK);
        for(int j = 0; j < i; j++){
            DrawText(TextFormat("%d. %s %.2lf", j+1, ranking[j].nome,ranking[j].pontuacao), 40, 120 + j*50, 40, BLACK);
        }
        EndDrawing();

        if(IsKeyPressed(KEY_SPACE)) exit = 1;
    }
}