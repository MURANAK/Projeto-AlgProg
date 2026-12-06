#include "ranking.h"
#include "sistema.h"
#include "raylib.h"
#include <stdio.h>
#include <stddef.h>

#define RANKING "placar.bin"
#define TAM 10 //maximo de jogadores no ranking
#defina NOME 20 //quantidade max de caracteres no nome

//!Estou declarando o arquivo como variavel global, já que todas as funções irão acessa-la
//Adicionando o static na frente como boa prática para mostrar que é privada a esse modulo
static FILE *arquivo;

void rank_player(Placar placar){
    placar.tempo /= placar.fases; //pra calcular o tempo médio do jogador
    int nro = 0; //quantidade de resgitros no placar
    Placar rank[TAM+1] = {0}; //os registros do placar

    if(read_placar(placar, &nro, rank) == 1){
        int confirmado = 0;
        int nome_atual = 0;
        int car;
        //Até o jogador apertar ENTER ou o nome atingir o limite de 20 caracteres, ele registra o nome
        while(!confirmado && nome_atual<=NOME){
            car = GetCharPressed();
            placar.nome[nome_atual] = (char)car;
            placar.nome[nome_atual+1] = '\0';
            noma_atual++;

            if(IsKeyPressed(KEY_BACKSPACE) && nome_atual>0){
                nome_atual--;
                placar.nome[nome_atual] = '\0';
            }

            if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) && letterCount > 0)
                confirmado = 1;
        }

        //adiciona ele o ranking
        add_player(placar, nro, rank);
    }
}

int read_placar(Placar placar, int *nro, Placar *rank){
    int rankeou = 0; //começa assumindo que não conseguiu se classificar
    int i = 0;
    arquivo = fopen(RANKING, "rb");

    if(!arquivo)
        return 0; //retorna falso, pois não conseguiu ler o arquivo
    
    //Lendo o arquivo de ranking, vendo se o jogador está entre os top 10
    while(!feof(arquivo)){
        fseek(arquivo, offsetof(struct Placar, tempo), SEEK_CUR);
        fread(&rank[i], sizeof(double), 1, arquivo);
        (*nro)++;
        if(rank[i].tempo>placar.tempo)
            rankou = 1;
        i++
    }

    fclose(arquivo);

    if(*nro<TAM)
        rankeou = 1;

    //Se o jogador classificou, ele é adicionado no final no vetor, pra depois ser organizado
    if(rankeou)
        rank[i] = placar;

    return rankeou;
    
}

void add_player(Placar placar, int nro, Placar *rank){
    //faz um bubble sort do vetor
    int i, trocou, aux, fim;
    fim = nro;
    do{
        trocou = 0;
        for(i=0; i<fim; i++){
            if(rank[i]>rank[i+1]){
                aux = rank[i];
                rank[i] = rank[i+1];
                rank[i+1] = aux;
                trocou = 1;
            }
        }
        fim--;
    }while(trocou == 1);

    //Reescreve o arquivo
    arquivo = fopen(RANKING, "wb");
    if(arquivo){
        for(i=0; i<nro; i++){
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
        while(!feof(arquivo)){
            fseek(arquivo, offsetof(struct Placar, tempo), SEEK_CUR);
            fread(&ranking[i], sizeof(double), 1, arquivo);
        }

        fclose(arquivo);
    }

    //!Pode colocar aqui para desenhar na tela o raking atual
}