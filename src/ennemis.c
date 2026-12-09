#include <stdio.h>
#include "ennemis.h"

void rencontrerEnnemi(Joueur *joueur) {
    joueur->vie--;

    printf("Vous avez combattu un ennemi !\n");
    printf("Vous perdez une vie.\n");

    if (joueur->vie > 0) {
        printf("L'ennemi a ete vaincu !\n");
    }
}