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
    //calcula a pontuação com base no tempo e na quantidade de fases concluidas (as quais ja estão salvas no campo)
    placar.pontuacao *= (1/placar.tempo);
    int nro = 0; //quantidade de resgitros no placar
    Placar rank[TAM+1] = {0}; //os registros do placar

    if(read_placar(placar, &nro, rank) == 1){
        /*int confirmado = 0;
        int nome_atual = 0;
        int car;
        //Até o jogador apertar ENTER ou o nome atingir o limite de 20 caracteres, ele registra o nome
        while(!confirmado && nome_atual<=NOME){
            car = GetCharPressed();
            placar.nome[nome_atual] = (char)car;
            placar.nome[nome_atual+1] = '\0';
            nome_atual++;

            if(IsKeyPressed(KEY_BACKSPACE) && nome_atual>0){
                nome_atual--;
                placar.nome[nome_atual] = '\0';
            }

            if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) && nome_atual > 0)
                confirmado = 1;
        }*/
       BeginDrawing();
       ClearBackground(YELLOW);
       EndDrawing();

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

    if(!arquivo){
        return 0; //retorna falso, pois não conseguiu ler o arquivo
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
    double aux_t, aux_p;
    char aux_n[NOME+1];
    fim = nro;
    do{
        trocou = 0;
        for(i=0; i<fim; i++){
            if(rank[i].pontuacao<rank[i+1].pontuacao){
                //Troca as pontuações
                aux_p = rank[i].pontuacao;
                rank[i].pontuacao = rank[i+1].pontuacao;
                rank[i+1].pontuacao = aux_p;

                //Troca os tempos
                aux_t = rank[i].tempo;
                rank[i].tempo = rank[i+1].tempo;
                rank[i+1].tempo = aux_t;

                //Troca os nomes
                strcpy(aux_n, rank[i].nome);
                strcpy(rank[i].nome, rank[i+1].nome);
                strcpy(rank[i+1].nome, aux_n);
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
    BeginDrawing();
    ClearBackground(GREEN);
    EndDrawing();
}