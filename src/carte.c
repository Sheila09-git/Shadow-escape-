#include <stdio.h>
#include <stdlib.h>
#include "carte.h"

static void placerObjets(Carte *carte, char objet, int nombre,
                         int traverserPorte, int limiteX) {

    int visites[LIGNES][COLONNES] = {0};
    int fileX[LIGNES * COLONNES];
    int fileY[LIGNES * COLONNES];

    int debut = 0;
    int fin = 0;

    int positions[LIGNES * COLONNES][2];
    int total = 0;

    fileX[fin] = 1;
    fileY[fin] = 1;
    fin++;

    visites[1][1] = 1;

    while (debut < fin) {

        int x = fileX[debut];
        int y = fileY[debut];
        debut++;

        if (carte->cases[y][x] == ' ' && x < limiteX) {
            positions[total][0] = x;
            positions[total][1] = y;
            total++;
        }

        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};

        for (int i = 0; i < 4; i++) {

            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx < 0 || nx >= COLONNES ||
                ny < 0 || ny >= LIGNES) {
                continue;
            }

            if (visites[ny][nx]) {
                continue;
            }

            char destination = carte->cases[ny][nx];

            if (destination == '#') {
                continue;
            }

            if (destination == 'D' && !traverserPorte) {
                continue;
            }

            visites[ny][nx] = 1;

            fileX[fin] = nx;
            fileY[fin] = ny;
            fin++;
        }
    }

    for (int i = 0; i < nombre && total > 0; i++) {

        int choix = rand() % total;

        int x = positions[choix][0];
        int y = positions[choix][1];

        carte->cases[y][x] = objet;

        positions[choix][0] = positions[total - 1][0];
        positions[choix][1] = positions[total - 1][1];

        total--;
    }
}

void initialiserCarte(Carte *carte, int difficulte) {

    char niveau[LIGNES][COLONNES + 1] = {
        "###############",
        "#  #   # #    #",
        "#  #   # #    #",
        "#  # # # #    #",
        "#    # #      #",
        "# ###  D   ## #",
        "#    # #  ##  #",
        "# ###  # #  S #",
        "#      # #    #",
        "###############"
    };

    for (int i = 0; i < LIGNES; i++) {
        for (int j = 0; j < COLONNES; j++) {
            carte->cases[i][j] = niveau[i][j];
        }
    }

    carte->cases[1][1] = 'P';

    placerObjets(carte, 'K', 1, 0, 7);

   if (difficulte == 1) {

    placerObjets(carte, 'T', 1, 1, COLONNES - 1);
    placerObjets(carte, 'E', 1, 1, COLONNES - 1);
    placerObjets(carte, 'H', 2, 1, COLONNES - 1);

} else {

    placerObjets(carte, 'T', 3, 1, COLONNES - 1);
    placerObjets(carte, 'E', 2, 1, COLONNES - 1);
    placerObjets(carte, 'H', 1, 1, COLONNES - 1);
}
}

void afficherCarte(Carte carte) {

    for (int i = 0; i < LIGNES; i++) {

        for (int j = 0; j < COLONNES; j++) {
            printf("%c ", carte.cases[i][j]);
        }

        printf("\n");
    }
}