#ifndef STRUCTS_H
#define STRUCTS_H


typedef enum{
    PHYSICAL,
    SPECIAL
}MoveCategory;



typedef struct{
    char atkName[20];
    char defName[20];
    float multiplier;

}TypeEffect;


typedef struct{
    char name[20];
    TypeEffect effects[19];
}Type;


typedef struct{
char name[30];
Type type;
MoveCategory category;
float power;
int range;
}Move;


typedef struct{
  int x;
  int y;

}Position;



 typedef struct{
    char name[30];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];

}Pokemon;


 typedef struct{
 char name[30];
 Pokemon Pokemons[6];
 int currentIndex;
 Position position;

 }Player;


 typedef struct{
    int roundNumber;
    char summary[200];

 }RoundLog;


 #endif













