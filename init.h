#ifndef INIT_H
#define INIT_H


#include "structs.h"



void initializeTypes(Type Types[]);
void initializeMoves(Move Moves[],Type Types[]);
void initializePokemons(Pokemon Pokemons[],Type Types[],Move Moves[]);
void initialize (Type Types[],Move Moves[],Pokemon Pokemons[]);
#endif
