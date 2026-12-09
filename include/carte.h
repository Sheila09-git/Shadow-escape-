#ifndef CARTE_H
#define CARTE_H

#define LIGNES 10
#define COLONNES 15

typedef struct {
    char cases[LIGNES][COLONNES];
} Carte;

void initialiserCarte(Carte *carte, int niveau);
void afficherCarte(Carte carte);

#endif