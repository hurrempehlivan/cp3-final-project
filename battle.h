#ifndef BATTLE_H
#define BATTLE_H

#include "structs.h"

 float getTypeMultiplier(Type atkType,Type defType);
 int calculateDamage(Pokemon attacker,Pokemon defender,Move move);
 void performAttack(Pokemon *attacker,Pokemon *defender,Move move);


#endif