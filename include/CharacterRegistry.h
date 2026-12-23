#ifndef CHARACTER_REGISTRY_H
#define CHARACTER_REGISTRY_H

#include "Character.h"
#include <string>


void initializeCharacterRegistry();


void displayAllCharacters();


Character* findCharacterByID(int id);


Character* findCharacterByName(const std::string& name);


int getCharacterCount();


bool validateCharacterRegistry();

#endif
