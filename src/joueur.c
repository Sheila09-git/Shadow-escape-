#include "joueur.h"
#include "ennemis.h"

void initialiserJoueur(Joueur *joueur) {
    joueur->x = 1;
    joueur->y = 1;
    joueur->vie = 3;
    joueur->cles = 0;
}

void deplacerJoueur(Joueur *joueur, Carte *carte, char direction) {
    int nouvelleX = joueur->x;
    int nouvelleY = joueur->y;

    if (direction == 'z') {
        nouvelleY--;
    } else if (direction == 's') {
        nouvelleY++;
    } else if (direction == 'q') {
        nouvelleX--;
    } else if (direction == 'd') {
        nouvelleX++;
    } else {
        return;
    }

    char destination = carte->cases[nouvelleY][nouvelleX];

    if (destination == '#') {
        return;
    }

    if (destination == 'D') {
        if (joueur->cles == 0) {
            return;
        }
        joueur->cles--;
    }

    if (destination == 'K') {
        joueur->cles++;
    }

    if (destination == 'T') {
        joueur->vie--;
    }

   if (destination == 'E') {
    rencontrerEnnemi(joueur);
}

    carte->cases[joueur->y][joueur->x] = ' ';
    joueur->x = nouvelleX;
    joueur->y = nouvelleY;
    carte->cases[joueur->y][joueur->x] = 'P';
}