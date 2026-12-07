#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "init.h"


void initializeTypes(Type Types[]){
FILE *fp=fopen("types.txt","r");


if(fp==NULL){
    fprintf(stderr,"error opening types.txt\n");
    return;

}


for(int i=0;i<18;i++){
   fscanf(fp, "%s",Types[i].name);
  for(int j=0;j<18;j++){
    strcpy(Types[i].effects[j].atkName,Types[i].name);
    fscanf(fp,"%s %f",Types[i].effects[j].defName,&Types[i].effects[j].multiplier);
   
  }
  strcpy(Types[i].effects[18].atkName,Types[i].name);
  strcpy(Types[i].effects[18].defName,"None");
  Types[i].effects[18].multiplier=1.0f;
}

fclose(fp);

}



 void initializeMoves(Move **Moves,int *moveCount,Type Types[]){
    FILE *fp=fopen("moves.txt","r");
    if(fp==NULL){
        fprintf(stderr,"Error opening moves.txt\n");
        *Moves=NULL;
        *moveCount=0;
        return;

    }

     
    char line[256];
    int count=0;
    while(fgets(line,sizeof(line),fp) !=NULL){
      if(line[0] != '\n' && line[0] != '\r' && line[0] !='\0'){
        count++;
      }
    }

    fclose(fp);


    *moveCount=count;
    *Moves=(Move *)malloc(count *sizeof(Move));
    if(*Moves==NULL){
      fprintf(stderr,"memory allocation failed for pokemons \n");
      return;
    
    }


     fp=fopen("moves.txt","r");
     if(fp==NULL){
      fprintf(stderr,"error reopening pokemon.txt\n");
      free(*Moves);
      *Moves=NULL;
      return;
     }

    char typeName[20];
    char categoryName[20];

    for(int i=0;i<count;i++){
       fscanf(fp," %s %s %s %f",(*Moves)[i].name,typeName,categoryName,&(*Moves)[i].power);




    for(int j=0;j<18;j++){
        if(strcmp(Types[j].name,typeName)==0){
            (*Moves)[i].type=Types[j];
            break;
        }
    }

   if(strcmp(categoryName,"Physical")==0){
    (*Moves)[i].category=PHYSICAL;
    (*Moves)[i].range=2;
   }else{
    (*Moves)[i].category=SPECIAL;
    (*Moves)[i].range=4;
   }

 }
 fclose(fp);
 
}


  void initializePokemons(Pokemon **Pokemons,int *pokemonCount,Type Types[],Move Moves[],int moveCount){
    FILE *fp=fopen("pokemon.txt","r");
    if(fp==NULL){
        fprintf(stderr,"error opening pokemon.txt\n");
        *Pokemons=NULL;
        *pokemonCount=0;
        return;
    }


    char line[256];
    int count=0;
    while(fgets(line,sizeof(line),fp) !=NULL){
      if(line[0] !='\n' && line[0]!= '\r' && line[0] != '\0'){
        count++;
      }
    }

    fclose(fp);


    *pokemonCount=count;
    *Pokemons=(Pokemon *)malloc(count *sizeof(Pokemon));
    if(*Pokemons==NULL){
      fprintf(stderr,"memory allocation failed for pokemons \n");
      return;
    
    }


     fp=fopen("pokemon.txt","r");
     if(fp==NULL){
      fprintf(stderr,"error reopening pokemon.txt\n");
      free(*Pokemons);
      *Pokemons=NULL;
      return;
     }

   Type NoneType;
   strcpy(NoneType.name,"None");
   for(int j=0;j<18;j++){
      strcpy(NoneType.effects[j].atkName,"None");
      strcpy(NoneType.effects[j].defName,Types[j].name);
      NoneType.effects[j].multiplier=1.0f;
   }
   strcpy(NoneType.effects[18].atkName,"None");
  strcpy(NoneType.effects[18].atkName,"None");
  NoneType.effects[18].multiplier=1.0f;

  char type1Name[20];
  char type2Name[20];

  for(int i=0;i<count;i++){
    fscanf(fp,"%s %s %s %d %d %d %d %d %d",(*Pokemons)[i].name,type1Name,type2Name,&(*Pokemons)[i].maxHP,&(*Pokemons)[i].attack,&(*Pokemons)[i].defense,&(*Pokemons)[i].spAtk,&(*Pokemons)[i].spDef,&(*Pokemons)[i].speed);
   (*Pokemons)[i].currentHP=(*Pokemons)[i].maxHP;
  

   for(int j=0;j<18;j++){
    if(strcmp(Types[j].name,type1Name)==0){
        (*Pokemons[i]).types[0]=Types[j];
         break;
    }
  }
       
          if(strcmp(type2Name,"-")==0){
            (*Pokemons)[i].types[1]=NoneType;
           
          }else{
            for(int j=0;j<18;j++){
              if(strcmp(Types[j].name,type2Name)==0){
                (*Pokemons)[i].types[1]=Types[j];
                break;
            }
          }
       
        }


       int usedMoves[4];
       for (int m=0;m<4;m++){
        int randIndex;
        int IsDuplicate;
        do{
          IsDuplicate=0;
          randIndex=rand()%moveCount;
          for(int k=0;k<m;k++){
            if(usedMoves[k]==randIndex){
              IsDuplicate=1;
              break;
            }
          }

        }
        
           while(IsDuplicate);
           usedMoves[m]=randIndex;

           (*Pokemons)[i].moves[m]=Moves[randIndex];
      }
    }
    fclose(fp);

  }
   void initialize(Type Type[],Move  **Moves,int *moveCount,Pokemon **Pokemons,int *pokemonCount,Player *Player1,Player *Player2){
   initializeTypes(Type);
   initializeMoves(Moves,moveCount,Type);
  if(*Moves==NULL){
    return;
  }

   
   initializePokemons(Pokemons,pokemonCount,Type,*Moves,*moveCount);
   if(*Pokemons==NULL){
    return;

   }

    strcpy(Player1->name,"Player1");
    strcpy(Player2->name,"Player2");


  int usedP1[6];
  for(int i=0;i<6;i++){
    int randIndex;
    int IsDuplicate;
    do{
     IsDuplicate=0;
     randIndex=rand()%(*pokemonCount);
     for(int k=0;k<i;k++){
      if(usedP1[k]==randIndex){
        IsDuplicate=1;
        break;
      }
     }

     } while(IsDuplicate);
    usedP1[i]=randIndex;
    Player1->Pokemons[i]=(*Pokemons)[randIndex];
 }

   
    int usedP2[6];
    for(int i=0;i<6;i++){
      int randIndex;
      int IsDuplicate;
      do{
        IsDuplicate=0;
        randIndex=rand()%(*pokemonCount);
        for(int k =0;k<i;k++){
          if(usedP2[k]==randIndex){
            IsDuplicate=1;
            break;

          }
        }

      
      }while (IsDuplicate);
    

      usedP2[i]=randIndex;
      Player2->Pokemons[i]=(*Pokemons)[randIndex];

  }

   Player1->currentIndex=1;
   Player2->currentIndex=1;;



   Player1->position.x=0;
   Player2->position.y=4;;
    
    Player2->position.x=9;
    Player2->position.y=4;
    



    }





