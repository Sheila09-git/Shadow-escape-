#include <stdio.h>
#include "inventaire.h"

void afficherInventaire(Joueur joueur) {
    printf("\n========== INVENTAIRE ==========\n");
    printf("Cles disponibles : %d\n", joueur.cles);
    printf("Vies restantes : %d\n", joueur.vie);
    printf("================================\n");
}