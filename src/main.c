#include <stdio.h>
#include "carte.h"
#include "joueur.h"
#include "inventaire.h"

int main() {
    Carte carte;
    Joueur joueur;
    char direction;

    printf("\n");
    printf("====================================\n");
    printf("          SHADOW ESCAPE             \n");
    printf("====================================\n");

    printf("\nVous etes prisonnier d'un donjon.\n");
    printf("Votre mission : trouver la cle,\n");
    printf("deverrouiller la porte et atteindre la sortie.\n");

    printf("\n========== REGLES DU JEU ==========\n");
    printf("Z : Monter\n");
    printf("Q : Aller a gauche\n");
    printf("S : Descendre\n");
    printf("D : Aller a droite\n");
    printf("X : Quitter\n");
    printf("\nAttention : vous disposez de 3 vies !\n");
    printf("====================================\n");

    initialiserCarte(&carte);
    initialiserJoueur(&joueur);

    while (joueur.vie > 0) {
        printf("\n");
        afficherCarte(carte);

        printf("\nVies : %d | Cles : %d\n", joueur.vie, joueur.cles);
        printf("Votre mouvement : ");

        if (scanf(" %c", &direction) != 1) {
            break;
        }

        if (direction == 'x') {
            printf("\nVous avez quitte le jeu.\n");
            return 0;
        }

        deplacerJoueur(&joueur, &carte, direction);
        afficherInventaire(joueur);

        if (joueur.x == 13 && joueur.y == 8) {
            printf("\nFELICITATIONS ! VOUS AVEZ GAGNE !\n");
            return 0;
        }
    }

    printf("\nGAME OVER !\n");

    return 0;
}