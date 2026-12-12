#include <stdio.h>
#include <string.h>
#include "battle.h"



 void addText(char dest[],char src[]){
  int i=0;
  while(i<199 && dest[i] !='\0'){
    i++;
  }
     int j=0;
     while(i<199 && src[j] !='\0'){
      dest[i]=src[j];
      i++;
      j++;
     }
     dest[i]= '\0';
     }


 void addNumber(char dest[],int number){
 char temp[20];
 int i=0;


   if(number==0){
    temp[i]='0';
    temp[i+1]='\0';
    addText(dest,temp);
    return;
   }

    char digits[20];
    int count=0;
    while(number>0){
        digits[count]=(char)('0'+(number%10));
      number=number/10;
     count++;
    }

     for(int j=count-1;j>=0;j--){
        temp[i]=digits[j];
        i++;

     }
           temp[i]='\0';
           addText(dest,temp);

 }


  int calculateDistance(Position p1,Position p2){
    int dx=p1.x-p2.x;
    int dy=p1.y-p2.y;

      if(dx<0){
      dx=-dx;
}

    if(dy<0){
        dy=-dy;

    }

    return dx+dy;

  }


  void printBoard(Player Player1,Player Player2){
    char board[10][10];
    for(int row=0;row<10;row++){
        for(int col=0;col<10;col++){
            board[row][col]='.';
        }
    }


   board[Player1.position.y][Player1.position.x]='1';
   board[Player2.position.y][Player2.position.x]='2';



   printf("\n 0 1 2 3 4 5 6 7 8 9\n");
  for(int row=0;row<10;row++){
    printf("%d ",row);  
    for(int col=0;col<10;col++){
        printf("%c ",board[row][col]);
    }
   printf("\n");

  }

    Pokemon p1=Player1.Pokemons[Player1.currentIndex];
    Pokemon p2=Player2.Pokemons[Player2.currentIndex];
    int dist=calculateDistance(Player1.position,Player2.position);

    printf("\n1: %s %d/%d HP (%d,%d)\n",p1.name,p1.currentHP,p1.maxHP,Player1.position.x,Player1.position.y);
    printf("\n2: %s %d/%d HP (%d,%d)\n",p2.name,p2.currentHP,p2.maxHP,Player2.position.x,Player2.position.y);
    printf("distance: %d\n\n",dist);
    
  }



  float getTypeMultiplier(Type atkType,Type defType){
    for(int i=0;i<19;i++){
        if(strcmp(atkType.effects[i].defName,defType.name)==0){
            return atkType.effects[i].multiplier;
        }
    }
    return 1.0f;
  }

   int calculateDamage(Pokemon attacker,Pokemon defender,Move move){
    float attackStat;
    float defenseStat;



    if(move.category==PHYSICAL){
        attackStat=(float)attacker.attack;
        defenseStat=(float)defender.defense;

    }else{
      attackStat=(float)attacker.spAtk;
       defenseStat=(float)defender.spDef;
    }
     float mult1=getTypeMultiplier(move.type,defender.types[0]);
     float mult2=getTypeMultiplier(move.type,defender.types[1]);


     float stab=1.0f;
     if(strcmp(move.type.name,attacker.types[0].name)==0 || strcmp(move.type.name,attacker.types[1].name)==0 ){
        stab=1.5f;
     }
      float damage=move.power * (attackStat/defenseStat) * mult1 * mult2 *stab;
      return (int)damage;


   }


    void performAttack(Player *atkPlayer,int moveIdx,Player *defPlayer,char summary[]){
     Pokemon *attacker=&atkPlayer->Pokemons[atkPlayer->currentIndex];
     Pokemon *defender=&defPlayer->Pokemons[defPlayer->currentIndex];
     Move move=attacker->moves[moveIdx];


 if(summary[0] !='\0'){
    addText(summary," - ");
 }


    int dist=calculateDistance(atkPlayer->position,defPlayer->position);
    if(dist>move.range){
        printf("%s is out of range (distance %d,range %d)\n",move.name, dist, move.range);
        addText(summary, attacker->name);
        addText(summary, " missed ");
        addText(summary, move.name);
        return;
    }


  int damage=calculateDamage(*attacker,*defender,move);
  defender->currentHP -=damage;
  if(defender->currentHP<0){
    defender->currentHP=0;

  }

   printf("%s used %s (%d damage) %s HP: %d/%d\n",attacker->name,move.name,damage,defender->name,defender->currentHP,defender->maxHP);


    addText(summary, attacker->name);
    addText(summary, " used ");
    addText(summary, move.name);
    addText(summary,"(");
     addNumber(summary,damage);
     addText(summary," damage)");


      if(defender->currentHP<=0){
        printf("%s fainted \n",defender->name);


       addText(summary," - ");

        addText(summary,defender->name);
        addText(summary," fainted");



        for(int i=0;i<6;i++){
            if(defPlayer->Pokemons[i].currentHP>0){
                defPlayer->currentIndex=i;
                printf("%s sent out %s\n",defPlayer->name,defPlayer->Pokemons[i].name);
               
            addText(summary," - ");
            addText(summary,defPlayer->name);
            addText(summary," sent out ");
            addText(summary,defPlayer->Pokemons[i].name);

            break;
        }
            




            }
        }
      }
      

    

     void applyDamage(Player *Player1,int action1,int moveIdx1,Player *Player2,int actions2,int moveIdx2,char summary[]){
     
        int speed1=Player1->Pokemons[Player1->currentIndex].speed;
       int speed2=Player2->Pokemons[Player2->currentIndex].speed;

       int index1=Player1->currentIndex;
       int index2=Player2->currentIndex;

        if(speed1>=speed2){
            if(action1==1 && Player1->Pokemons[index1].currentHP>0){
                performAttack(Player1,moveIdx1,Player2, summary);
            }

              if(actions2 == 1 && Player2->Pokemons[index2].currentHP>0){
                performAttack(Player2,moveIdx2,Player1, summary);
         
              }
            }else{
                if(actions2==1 && Player2->Pokemons[index2].currentHP>0){
                performAttack(Player2,moveIdx2,Player1, summary);

        }
         if(action1==1 && Player1->Pokemons[index1].currentHP>0){
                performAttack(Player1,moveIdx1,Player2, summary);




     }
    }
}