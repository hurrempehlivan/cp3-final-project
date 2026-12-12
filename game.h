#ifndef GAME_H
#define GAME_H

#include "structs.h"


int hasAlivePokemon(Player player);
 int selectAction(Player *player);
 int selectMove(Player *player);
int selectPokemon(Player *player);
Position selectTargetCell(Player *player,Position opponentPos);
void playRround(Player *Player1, Player*Player2, RoundLog *roundLog);
void game(Player *Player1, Player *Player2);
 
  
#endif







