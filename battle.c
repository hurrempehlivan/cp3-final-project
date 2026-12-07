#include <stdio.h>
#include <string.h>
#include "battle.h"


float getTypeMultiplier(Type atkType,Type defType){
    for(int i=0;i<19;i++){
        if(strcmp(atkType.effects[i].defName,defType.name)==0){
            return atkType.effects[i].multiplier;
        }
    }
    return 1.0;
}



int calculateDamage(Pokemon attacker,Pokemon defender,Move move){
    float attackStat;
    float defenseStat;
    if(move.category==PHYSICAL){
      attackStat=attacker.attack;
      defenseStat=defender.defense;
    }else{
        attackStat=attacker.spAtk;
        defenseStat=defender.spDef;
    }

    float  mult1=getTypeMultiplier(move.type,defender.types[0]);
    float mult2=getTypeMultiplier(move.type,defender.types[1]);


 float stab=1.0;
 if(strcmp(move.type.name,attacker.types[0].name)==0 || strcmp(move.type.name,attacker.types[1].name)==0){
    stab=1.5;
 }

 float totalMultiplier=mult1*mult2*stab;
 int damage=(int)(move.power*(attackStat/defenseStat)*totalMultiplier);
 if(totalMultiplier>0 && damage < 1){
    damage=1;
 }
   return damage;
}


void performAttack(Pokemon *attacker,Pokemon *defender,Move move){
      int damage=calculateDamage(*attacker,*defender,move);

     defender->currentHP -=damage;

     if(defender->currentHP<0){
        defender->currentHP=0;
     }


     printf("%s used %s gave %d damage  %s HP %d %d\n",attacker->name,move.name,damage,defender->name,defender->currentHP,defender->maxHP);

}