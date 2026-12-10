
#include <stdio.h>
#include "ennemis.h"

void rencontrerEnnemi(Joueur *joueur) {

    if (joueur == NULL) {
        return;
    }

    int vieEnnemi = 2;
    int degatsJoueur = 1;
    int degatsEnnemi = 1;

    printf("\n===== COMBAT =====\n");
    printf("Un ennemi apparait !\n");

    while (vieEnnemi > 0 && joueur->vie > 0) {

        printf("\nVos vies : %d\n", joueur->vie);
        printf("Vie de l'ennemi : %d\n", vieEnnemi);

        printf("\nVous attaquez l'ennemi !\n");
        vieEnnemi -= degatsJoueur;

        if (vieEnnemi <= 0) {
            printf("\nVous avez vaincu l'ennemi !\n");
            break;
        }

        printf("L'ennemi vous attaque !\n");
        joueur->vie -= degatsEnnemi;
        printf("Vous perdez une vie.\n");
    }

    if (joueur->vie <= 0) {
        printf("\nVous avez ete vaincu ! GAME OVER.\n");
    }

    printf("==================\n");
}
