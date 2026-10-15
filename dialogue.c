#ifndef MODULE_DIALOGUE_H
#define MODULE_DIALOGUE_H

#include <stdbool.h>
typedef struct {
    char texte[256];
    int  locuteur;       
    bool estSaisie;
} LigneDialogue;

typedef struct {
    LigneDialogue *lignes;
    int  LigneTotale;        
    int  LigneActive;        
    bool isActive;           
} Dialogue;

void DebutDialogue(Dialogue *d) {
    d->isActive = true;
    d->LigneActive = 0;
}

void ProchainDialogue(Dialogue *d) {
    d->LigneActive++;
    if (d->LigneActive >= d->LigneTotale) {
        d->isActive = false;
    }
}

bool EstTermine(Dialogue *d) {
    return !d->isActive;
}

#endif