#ifndef INIT_H
#define INIT_H


#include "structs.h"



void initializeTypes(Type Types[]);
void initializeMoves(Move **Moves,int *moveCount,Type Types[]);
void initializePokemons(Pokemon **Pokemons,int *pokemonCount,Type Types[],Move Moves[],int moveCount);
void initialize (Type Types[],Move **Moves,int *moveCount,Pokemon **Pokemons,int *pokemonCount,Player *Player1,Player *Player2);
#endif
