#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "init.h"


void initializeTypes(Type Types[]){
FILE *fp=fopen("types.txt","r");


if(fp==NULL){
    fprintf(stderr,"error opening types.txt\n");
    exit(1);

}


for(int i=0;i<18;i++){
   fscanf(fp,"%s",Types[i].name);
  for(int j=0;j<18;j++){
   fscanf(fp,"%s %s %f",Types[i].effects[j].atkName,Types[i].effects[j].defName,&Types[i].effects[j].multiplier);
   
  }
  strcpy(Types[i].effects[18].atkName,Types[i].name);
  strcpy(Types[i].effects[18].defName,"None");
  Types[i].effects[18].multiplier=1.0;
}


strcpy(Types[18].name,"None");
for(int j=0;j<19;j++){
    strcpy(Types[18].effects[j].atkName,"None");
    strcpy(Types[18].effects[j].defName,Types[j].name);
    Types[18].effects[j].multiplier=1.0;

  }

fclose(fp);

}



 void initializeMoves(Move Moves[],Type Types[]){
    FILE *fp=fopen("moves.txt","r");
    if(fp==NULL){
        fprintf(stderr,"Error opening moves.txt\n");
        exit(1);

    }
    char typeName[20];
    char categoryName[20];

    for(int i=0;i<486;i++){
       fscanf(fp," %s %s %s %f",Moves[i].name,typeName,categoryName,&Moves[i].power);




    for(int j=0;j<19;j++){
        if(strcmp(Types[j].name,typeName)==0){
            Moves[i].type=Types[j];
            break;
        }
    }

   if(strcmp(categoryName,"Physical")==0){
    Moves[i].category=PHYSICAL;
   }else{
    Moves[i].category=SPECIAL;
   }

 }
 fclose(fp);
 
}


  void initializePokemons(Pokemon Pokemons[],Type Types[],Move Moves[]){
    FILE *fp=fopen("pokemon.txt","r");
    if(fp==NULL){
        fprintf(stderr,"error opening pokemon.txt\n");
        exit(1);
    }

  char type1Name[20];
  char type2Name[20];

  for(int i=0;i<1015;i++){
    fscanf(fp,"%s %s %s %d %d %d %d %d %d",Pokemons[i].name,type1Name,type2Name,&Pokemons[i].maxHP,&Pokemons[i].attack,&Pokemons[i].defense,&Pokemons[i].spAtk,&Pokemons[i].spDef,&Pokemons[i].speed);
   Pokemons[i].currentHP=Pokemons[i].maxHP;
  

   for(int j=0;j<19;j++){
    if(strcmp(Types[j].name,type1Name)==0){
        Pokemons[i].types[0]=Types[j];

    }
    if(strcmp(Types[j].name,type2Name)==0){
        Pokemons[i].types[1]=Types[j];

    }
   }


    Pokemons[i].moves[0]=Moves[i%486];
    Pokemons[i].moves[1]=Moves[(i+1) % 486];
    Pokemons[i].moves[2]=Moves[(i+2) % 486];
    Pokemons[i].moves[3]=Moves[(i+3) % 486];

  }
  

  fclose(fp);




  }


    void initialize(Type Type[],Move Moves[],Pokemon Pokemons[]){
   initializeTypes(Type);
   initializeMoves(Moves,Type);
   initializePokemons(Pokemons,Type,Moves);
 
    }





