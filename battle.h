#ifndef BATTLE_H
#define BATTLE_H

#include "structs.h"

 int calculateDistance(Position p1,Position p2);
 void printBoard(Player Player1,Player Player2);
 void applyDamage(Player *Player1,int action1,int moveIdx1,Player *Player2,int action2,int moveIdx2,char *attackSummary);
void addText(char dest[],char src[]);
void addNumber(char dest[], int number);

#endif

