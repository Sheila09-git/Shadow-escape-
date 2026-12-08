#ifndef JOUEUR_H
#define JOUEUR_H

#include "carte.h"

typedef struct {
    int x;
    int y;
    int vie;
    int cles;
} Joueur;

void initialiserJoueur(Joueur *joueur);
void deplacerJoueur(Joueur *joueur, Carte *carte, char direction);

#endif