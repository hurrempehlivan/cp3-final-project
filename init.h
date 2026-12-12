#ifndef INIT_H
#define INIT_H


#include "structs.h"



int initializeTypes(Type Types[]);
int initializeMoves(Move **Moves,int *moveCount,Type Types[]);
int initializePokemons(Pokemon **Pokemons,int *pokemonCount,Type Types[],Move Moves[],int moveCount);
int initialize (Type Types[],Move **Moves,int *moveCount,Pokemon **Pokemons,int *pokemonCount,Player *Player1,Player *Player2);
void freeMemory(Move *Moves,Pokemon *Pokemons);

#endif

