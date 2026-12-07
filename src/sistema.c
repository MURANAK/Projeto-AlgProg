//Para funções relacionadas ao sistema (tela, etc)

#include "sistema.h"
#include "raylib.h"
#include "player.h"
#include "obstaculos.h"
#include "ambiente.h"
#include "ranking.h"
#include <time.h>

#define N_FASES 2

void ficar_na_tela(Player *player, Vector2 tam_mapa){
    //Para teletransportar o jogador para o lado oposto ao sair totalmente da tela
	if((player->hitbox.x+player->hitbox.width)>tam_mapa.x)
		player->hitbox.x = tam_mapa.x - player->hitbox.width;
	if((player->hitbox.y+player->hitbox.height)>tam_mapa.y)
		player->vida = 0;
	if(player->hitbox.x<0)
		player->hitbox.x = 0;
	if(player->hitbox.y<0)
		player->hitbox.y = 0;

}

void phase_begin(Cronometro *timer, int *fase_rodando, int *ativo){
	timer->rodando = 1;
	timer->pausado = 0;
	timer->tempo_acumulado = 0.0; 
	timer->tempo_inicial = GetTime();
	*fase_rodando = 1;
	*ativo = 1;
}

void game_over(Player *player, Placar *placar, Cronometro *timer, int *fase_rodando, int *jogando, int *ativo){
	int game_over = 0;

	//verifica se o jogador ainda está vivo
	if(player->vida <= 0)
		game_over = 1;
	//o que acontece quando é game over
	if(game_over){
		//!Incluir uma tela de game over ruim
		timer->tempo_acumulado += GetTime() - timer->tempo_inicial;
		timer->rodando = 0;
		placar->tempo += timer->tempo_acumulado;
		*fase_rodando = 0;
		*jogando = 0;
		*ativo = 0;
		rank_player(*placar);
	}

}

void phase_end(Player *player, Porta portas[], Placar *placar, int *fase_atual, Cronometro *timer, int *fase_rodando, int *jogando, int *ativo){
	if(ha_sobreposicao(player->hitbox, portas[1].hitbox)){
		timer->tempo_acumulado += GetTime() - timer->tempo_inicial;
		timer->rodando = 0;
		placar->tempo += timer->tempo_acumulado;
		placar->pontuacao += 1;
		*fase_atual += 1;
		*fase_rodando = 0;
		*ativo = 0;

		if(*fase_atual>N_FASES){
			//!Incluir uma tela de game over boa
			*jogando = 0;
			rank_player(*placar);
		}
	}
}

void timer_func(Cronometro *timer){
	timer->tempo_atual = timer->tempo_acumulado;
	if(timer->rodando){
		timer->tempo_atual += GetTime() - timer->tempo_inicial;

	int totalCentesimos = (int)(timer->tempo_atual * 100.0);
        timer->minutos   = (totalCentesimos / 6000) % 60;
        timer->segundos  = (totalCentesimos / 100) % 60;
        timer->centesimos = totalCentesimos % 100;
	}
}

void pause(int *estado_jogo, Cronometro *timer){
	if(IsKeyPressed(KEY_TAB)){
		*estado_jogo = !(*estado_jogo);
		timer->rodando = !(timer->rodando);
		if(*estado_jogo == 0)
			timer->tempo_acumulado += timer->tempo_atual;
		if(*estado_jogo == 1)
			timer->tempo_inicial = GetTime();
	}
}