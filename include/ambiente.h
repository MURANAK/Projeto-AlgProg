//Para structs e funções relacionadas ao ambiente fixo (plataformas, escadas, portas)

#ifndef AMBIENTE_H
#define AMBIENTE_H

#include "raylib.h"
#include "player.h"

#define DUR 0.10 //duração de cada frame da animação


typedef struct Plataforma{ 
    Rectangle hitbox; //localização do objeto, assim como onde colisões são detectadas
    Color cor; //Utilizado no começo antes das texturas
}Plataforma;

typedef struct Escada{
    Rectangle hitbox; //localização do objeto, assim como onde colisões são detectadas
    int direcao; //! 0 será nada (o H), 1 será subida, 2 será descida
    Color cor;//Utilizado no começo antes das texturas
}Escada;

typedef struct Porta{
    Rectangle hitbox; //localização do objeto, assim como onde colisões são detectadas
    int inicio; //! 1 significa que eh a porta de inicio e 0 significa que eh a porta pra passar pro fim
    Color cor; //Utilizado no começo antes das texturas
}Porta;


Vector2 get_center(float x, float y, float width, float height);
int ha_sobreposicao(Rectangle obj1, Rectangle obj2);
int ha_encosto_inferior(Rectangle obj1, Rectangle obj2);
void colisao_plataformas(Player *player, Plataforma plataformas[]);
#endif