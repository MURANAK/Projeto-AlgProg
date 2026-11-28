//Para structs e funções relacionadas ao ambiente fixo (plataformas, escadas, portas)

#ifndef AMBIENTE_H
#define AMBIENTE_H

#include "raylib.h"
#include "player.h"

//TODO: porta de fim funcionar

#define TAM_CELULA 16
#define DUR 0.10 //duração de cada frame da animação

typedef struct Sprite{
    int tema;
    Texture2D player;
    Texture2D inimigo;
    Texture2D plataforma;
    Texture2D escada;
    Texture2D porta;
    Texture2D fundo;
    Texture2D borda;
} Sprite;

typedef struct Plataforma{ //! eu tambem vou usar esse struct para pintar o fundo
    Rectangle hitbox;
    Color cor; //?essa parte pode ser substituida por uma string que contem o caminho do arquivo do sprite
}Plataforma;

typedef struct Escada{
    Rectangle hitbox;
    int direcao; //! 0 será nada (o H), 1 será subida, 2 será descida
    Color cor; //?essa parte pode ser substituida por uma string que contem o caminho do arquivo do sprite
}Escada;

typedef struct Porta{
    Rectangle hitbox;
    int inicio; //! 1 significa que eh a porta de inicio e 0 significa que eh a porta pra passar pro fim
    Color cor; //?essa parte pode ser substituida por uma string que contem o caminho do arquivo do sprite
}Porta;


Vector2 get_center(float x, float y, float width, float height);
int ha_sobreposicao(Rectangle obj1, Rectangle obj2);
int ha_encosto_inferior(Rectangle obj1, Rectangle obj2);
void colisao_plataformas(Player *player, Plataforma plataformas[]);
#endif