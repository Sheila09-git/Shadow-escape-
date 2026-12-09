#include "joueur.h"
#include "ennemis.h"
#include <stdio.h>

void initialiserJoueur(Joueur *joueur) {
    joueur->x = 1;
    joueur->y = 1;
    joueur->vie = 3;
    joueur->cles = 0;
}

void deplacerJoueur(Joueur *joueur, Carte *carte, char direction) {
    int nouvelleX = joueur->x;
    int nouvelleY = joueur->y;

    if (direction >= 'A' && direction <= 'Z') {
        direction += 32;
    }

    if (direction == 'z') {
        nouvelleY--;
    } else if (direction == 's') {
        nouvelleY++;
    } else if (direction == 'q') {
        nouvelleX--;
    } else if (direction == 'd') {
        nouvelleX++;
    } else {
        printf("\nDirection invalide ! Utilisez Z, Q, S ou D.\n");
        return;
    }

    if (nouvelleX < 0 || nouvelleX >= COLONNES ||
        nouvelleY < 0 || nouvelleY >= LIGNES) {
        printf("\nVous ne pouvez pas sortir des limites du donjon !\n");
        return;
    }

    char destination = carte->cases[nouvelleY][nouvelleX];

    if (destination == '#') {
        printf("\nUn mur bloque votre passage !\n");
        return;
    }

    if (destination == 'D') {
        if (joueur->cles == 0) {
            printf("\nLa porte est verrouillee ! Il vous faut une cle.\n");
            return;
        }

        joueur->cles--;
        printf("\nVous avez ouvert la porte !\n");
    }

    if (destination == 'K') {
        joueur->cles++;
        printf("\nVous avez trouve une cle !\n");
    }

    if (destination == 'T') {
        joueur->vie--;
        printf("\nAIE ! Vous avez marche sur un piege ! -1 vie.\n");
    }

    if (destination == 'E') {
        printf("\nUn ennemi vous attaque !\n");
        rencontrerEnnemi(joueur);
    }

    carte->cases[joueur->y][joueur->x] = ' ';
    joueur->x = nouvelleX;
    joueur->y = nouvelleY;
    carte->cases[joueur->y][joueur->x] = 'P';
}