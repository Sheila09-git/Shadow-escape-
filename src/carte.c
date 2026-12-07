#include <stdio.h>
#include "carte.h"

void initialiserCarte(Carte *carte) {

    for (int i = 0; i < LIGNES; i++) {
        for (int j = 0; j < COLONNES; j++) {

            if (i == 0 || i == LIGNES - 1 || j == 0 || j == COLONNES - 1) {
                carte->cases[i][j] = '#';
            } else {
                carte->cases[i][j] = ' ';
            }
        }
    }

    carte->cases[1][1] = 'P';
    carte->cases[2][3] = 'K';
    carte->cases[2][12] = 'D';
    carte->cases[5][7] = 'T';
    carte->cases[6][10] = 'E';
    carte->cases[8][13] = 'S';
}

void afficherCarte(Carte carte) {

    for (int i = 0; i < LIGNES; i++) {
        for (int j = 0; j < COLONNES; j++) {
            printf("%c ", carte.cases[i][j]);
        }

        printf("\n");
    }
}