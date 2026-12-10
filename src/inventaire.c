
#include <stdio.h>
#include "inventaire.h"

void afficherInventaire(Joueur joueur) {
    printf("\n========== INVENTAIRE ==========\n");
    printf("Cles disponibles : %d\n", joueur.cles);
    printf("Vies restantes : %d\n", joueur.vie);

    if (joueur.nb_objets == 0) {
        printf("Aucun objet dans l'inventaire.\n");
    } else {
        for (int i = 0; i < joueur.nb_objets; i++) {
            printf("%d. %s\n", i + 1, joueur.inventaire[i]);
        }
    }

    printf("================================\n");
}
