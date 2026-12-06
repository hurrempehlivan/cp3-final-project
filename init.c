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







