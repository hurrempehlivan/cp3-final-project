#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
# include "battle.h"

int hasAlivePokemon(Player player){
    for(int i=0;i<6;i++){
        if(player.Pokemons[i].currentHP>0){
            return 1;
  
        }
    }
     return 0;
}



int selectAction(Player *player){
     int choice=0;
     int ch;
    do{
        printf("%s enter your choice:\n ",player->name);
        printf("1-Attack\n");
        printf("2-Change\n");
        printf("3-Move\n");



        int result = scanf(" %d",&choice);

        if(result == EOF){
          return -1;
          }

       if(result != 1){
          choice = 0;
        }

    
      while((ch=getchar()) != '\n' && ch !=EOF){
      }
    

    if(choice <1 ||choice >3){
    printf("ınvalid selection \n");
    }
}
  while(choice < 1 || choice >3);
   return choice;
}


   int selectMove(Player *player){
    Pokemon curr=player->Pokemons[player->currentIndex];
    int choice=0;
    int ch;
    do{
     for(int i=0;i<4;i++){
        printf("%d %s (range %d )\n",i+1 ,curr.moves[i].name,curr.moves[i].range);

     }

      printf("please select a move ");

      int result = scanf("%d", &choice);

      if(result == EOF){
        return -1;
      }

       if(result != 1){
        choice = 0;
      }
       
    while((ch = getchar()) != '\n' && ch !=EOF){
    }

     if(choice <1 || choice>4){
     printf("ınvalid move selection \n");
  }
  
     }while(choice <1 || choice>4);

      return choice-1;




   }



  int selectPokemon(Player *player){
  int choice=0;
  int valid=0;
  int ch;

    do{
       
       
        for(int i=0;i<6;i++){
            if(player->Pokemons[i].currentHP >0 ){
                printf("%d %s HP  %d/%d \n",i+1 ,player->Pokemons[i].name,player->Pokemons[i].currentHP,player->Pokemons[i].maxHP);
            }
        }

   printf("please enter a pokemon to switch: ");
     int result=scanf("%d",&choice);

     if(result ==EOF){
      return -1;
     }
   
   
   if(result !=1){
    choice =0;


   }
 

    while((ch=getchar()) != '\n' && ch !=EOF){

    }




            if(choice >=1 && choice <=6 && player->Pokemons[choice -1].currentHP>0 ){
                valid=1;

            }else{
              printf("ınvalid selection ");
            }
          }while(!valid);
        return choice -1;
        }
    
  


  Position selectTargetCell(Player *player,Position opponentPos){
    Position target;
   int dist;
   int ch;
  int valid=0;
  int result;

    do{
      printf("enter target coordinates (x y): ");
     result= scanf("%d %d", &target.x, &target.y);
     if(result ==EOF){
    target.x = -1;
    target.y = -1;
    return target;
}
     


     while((ch=getchar()) != '\n' && ch !=EOF){

     }

    if(result ==2){
      if(target.x >=0 && target.x <=9 && target.y >=0 && target.y <=9){
        dist=calculateDistance(player->position, target);
      
    
  if( !(target.x == opponentPos.x && target.y== opponentPos.y)&& dist >=1 && dist <=3 ){
   valid=1;

  }
}


  }if(!valid){
    printf("ınvalid cell\n");
  }


  }while(!valid);
   return target;

  }

  int playRound(Player *Player1,Player *Player2,RoundLog *roundLog,int roundNumber){
    printBoard(*Player1,*Player2);
    
    int action1=selectAction(Player1);
    if(action1 ==-1){
      return 0;
    }
    int action2=selectAction(Player2);
    if(action2 ==-1){
      return 0;
    }


  int moveIdx1=0 ,moveIdx2 =0;
  int switchIdx1= 0,switchIdx2 =0;
  Position target1=Player1->position;
  Position target2=Player2->position;



    if(action1==1){
      moveIdx1 =selectMove(Player1);
        if(moveIdx1 == -1){
        return 0;
    }
    }else if(action1==2){
      switchIdx1=selectPokemon(Player1);
       if(switchIdx1 == -1){
        return 0;

    }
    }else if(action1==3){
      target1=selectTargetCell(Player1,Player2->position);
       if(target1.x == -1){
        return 0;
    }
    }

   if(action2 ==1){
    moveIdx2=selectMove(Player2);
     if(moveIdx2 == -1){
        return 0;
    }
   }else if(action2==2){
    switchIdx2=selectPokemon(Player2);
      if(switchIdx2 == -1){
        return 0;
      }
  }else if(action2==3){
    target2=selectTargetCell(Player2,Player1->position);
      if(target2.x == -1){
        return 0;
  }

}
roundLog->summary[0]='\0';




        if(action1==2){
         Player1->currentIndex=switchIdx1;
         printf("%s switched to %s\n",Player1->name,Player1->Pokemons[Player1->currentIndex].name);
        addText(roundLog->summary,Player1->name);
        addText(roundLog->summary," switched to " );
        addText(roundLog->summary,Player1->Pokemons[Player1->currentIndex].name);
    }
  
        if(action2 == 2) {
         Player2->currentIndex=switchIdx2;
         printf("%s switched to %s\n",Player2->name,Player2->Pokemons[Player2->currentIndex].name);
           if(roundLog->summary[0] != '\0'){
            addText(roundLog->summary, " - ");
           }

         addText(roundLog->summary,Player2->name);
        addText(roundLog->summary," switched to " );
        addText(roundLog->summary,Player2->Pokemons[Player2->currentIndex].name);

        }


         int speed1=Player1->Pokemons[Player1->currentIndex].speed;
         int speed2=Player2->Pokemons[Player2->currentIndex].speed;

         if(speed1>= speed2){
           if(action1==3 ){

           if (!(target1.x == Player2->position.x && target1.y ==Player2->position.y)){
             Player1->position =target1;
             if(roundLog->summary[0] !='\0'){
              addText(roundLog->summary," - ");
             }
              addText(roundLog->summary,Player1->Pokemons[Player1->currentIndex].name);
              addText(roundLog->summary," moved to (");
               addNumber(roundLog->summary,target1.x);
              addText(roundLog->summary,",");
              addNumber(roundLog->summary,target1.y);
               addText(roundLog->summary,")");
             } else{
              printf("%s 's movement cancelled \n",Player1->Pokemons[Player1->currentIndex].name);
             
              if(roundLog->summary[0] !='\0'){
                addText(roundLog->summary," - ");
              }

                addText(roundLog->summary,Player1->Pokemons[Player1->currentIndex].name);
                addText(roundLog->summary," movement cancelled");


            }

          }

        if(action2==3) {

        if (!(target2.x == Player1->position.x && target2.y ==Player1->position.y)){
             Player2->position =target2;
             if(roundLog->summary[0] !='\0'){
               addText(roundLog->summary," - ");
             }
              addText(roundLog->summary,Player2->Pokemons[Player2->currentIndex].name);
              addText(roundLog->summary," moved to (");
              addNumber(roundLog->summary,target2.x);
               addText(roundLog->summary,",");
              addNumber(roundLog->summary,target2.y);
               addText(roundLog->summary,")");

             
             } else{
              printf("%s's movement cancelled \n",Player2->Pokemons[Player2->currentIndex].name);
             if(roundLog->summary[0] != '\0'){
            addText(roundLog->summary," - ");
            }

           addText(roundLog->summary,Player2->Pokemons[Player2->currentIndex].name);
           addText(roundLog->summary," movement cancelled");
            
            
            
            
            }

         }
        }else{ 
          if(action2==3){ 
            if( !(target2.x == Player1->position.x && target2.y == Player1->position.y)) {
             Player2->position=target2;
       if (roundLog->summary[0] != '\0') {
                    addText(roundLog->summary, " - ");
                }
                addText(roundLog->summary, Player2->Pokemons[Player2->currentIndex].name);
                addText(roundLog->summary, " moved to (");
                addNumber(roundLog->summary, target2.x);
                addText(roundLog->summary, ",");
                addNumber(roundLog->summary, target2.y);
                addText(roundLog->summary, ")");
            } else {
                printf("%s's movement cancelled\n", Player2->Pokemons[Player2->currentIndex].name);
                   if(roundLog->summary[0] != '\0'){
                  addText(roundLog->summary," - ");
             }

            addText(roundLog->summary,Player2->Pokemons[Player2->currentIndex].name);
           addText(roundLog->summary," movement cancelled");
            
              }
        }
        
           if(action1==3){

           if( !(target1.x == Player2->position.x && target1.y ==Player2->position.y)){
             Player1->position =target1;
             if(roundLog->summary[0] !='\0'){
              addText(roundLog->summary," - ");
             }
             addText(roundLog->summary,Player1->Pokemons[Player1->currentIndex].name);
             addText(roundLog->summary," moved to (");
             addNumber(roundLog->summary,target1.x);
             addText(roundLog->summary,",");
             addNumber(roundLog->summary,target1.y);
             addText(roundLog->summary,")");
             
             } else{
              printf("%s 's movement cancelled \n",Player1->Pokemons[Player1->currentIndex].name);
             if(roundLog->summary[0] != '\0'){
               addText(roundLog->summary," - ");
               }

               addText(roundLog->summary,Player1->Pokemons[Player1->currentIndex].name);
               addText(roundLog->summary," movement cancelled");   
            
            }
            }
          }
          applyDamage(Player1,action1,moveIdx1,Player2,action2,moveIdx2,roundLog->summary);
          roundLog->roundNumber = roundNumber;
          return 1;
        }

  void game(Player *Player1,Player *Player2) {
     RoundLog *history=NULL;
     int roundCount=0;

     while(hasAlivePokemon(*Player1) && hasAlivePokemon(*Player2)){
      roundCount++;
      RoundLog *temp= (RoundLog *)realloc(history, roundCount * sizeof(RoundLog));

      if(temp == NULL){
         printf("memory allocation failed for roundlog\n");
          free(history);
          return;

      }

      history=temp;


      if(playRound(Player1,Player2, &history[roundCount -1],roundCount) == 0){
    printf("\nGame terminated.\n");
    free(history);
    return;
}
     }
     
      if(hasAlivePokemon(*Player1)){
        printf("\nWinner: %s \n", Player1->name);

      }else{
          printf("\nWinner: %s \n", Player2->name);
      }

      for(int i=0;i<roundCount;i++){
        printf("round %d: %s\n",history[i].roundNumber,history[i].summary);
      }

    
       free(history);
     }

    


  







    
   
  
