
#ifndef JOUEUR_H
#define JOUEUR_H

#include "carte.h"

#define MAX_OBJETS 10

typedef struct {
    int x;
    int y;
    int vie;
    int cles;

    // Inventaire dynamique
    char **inventaire;
    int nb_objets;
    int capacite;

} Joueur;

// Fonctions déjà présentes dans le projet
void initialiserJoueur(Joueur *joueur);
void deplacerJoueur(Joueur *joueur, Carte *carte, char direction);

// Nouvelles fonctions de gestion du joueur
int initialiserInventaire(Joueur *joueur);
int ajouterObjet(Joueur *joueur, const char *objet);
void afficherInventaire(Joueur joueur);
int utiliserPotion(Joueur *joueur, int vieMax);
void libererInventaire(Joueur *joueur);

#endif
