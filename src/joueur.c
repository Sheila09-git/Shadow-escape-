#include "joueur.h"
#include "ennemis.h"
#include <stdio.h>
#include <stdlib.h> 
#include <string.h>


void initialiserJoueur(Joueur *joueur) {
    joueur->x = 1;
    joueur->y = 1;
    joueur->vie = 3;
    joueur->cles = 0;

    if (!initialiserInventaire(joueur)) {
        printf("Erreur lors de l'initialisation de l'inventaire.\n");
    }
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
        if (destination == 'H') {
        if (ajouterObjet(joueur, "Potion")) {
            printf("\nVous avez trouve une potion de soin !\n");
        }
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

#include <string.h>

/* Initialiser l'inventaire du joueur */
int initialiserInventaire(Joueur *joueur) {
    if (joueur == NULL) {
        return 0;
    }

    joueur->nb_objets = 0;
    joueur->capacite = MAX_OBJETS;

    joueur->inventaire = malloc(
        joueur->capacite * sizeof(char *)
    );

    if (joueur->inventaire == NULL) {
        joueur->capacite = 0;
        return 0;
    }

    return 1;
}

/* Ajouter un objet dans l'inventaire */
int ajouterObjet(Joueur *joueur, const char *objet) {
    if (joueur == NULL || objet == NULL ||
        joueur->inventaire == NULL) {
        return 0;
    }

    if (joueur->nb_objets >= joueur->capacite) {
        printf("\nInventaire plein !\n");
        return 0;
    }

    joueur->inventaire[joueur->nb_objets] =
        malloc(strlen(objet) + 1);

    if (joueur->inventaire[joueur->nb_objets] == NULL) {
        return 0;
    }

    strcpy(joueur->inventaire[joueur->nb_objets], objet);

    joueur->nb_objets++;

    printf("\n%s ajoute a l'inventaire !\n", objet);

    return 1;
}


/* Utiliser une potion */
int utiliserPotion(Joueur *joueur, int vieMax) {
    if (joueur == NULL || joueur->inventaire == NULL) {
        return 0;
    }

    for (int i = 0; i < joueur->nb_objets; i++) {
        if (strcmp(joueur->inventaire[i], "Potion") == 0) {

            if (joueur->vie >= vieMax) {
                printf("\nVos vies sont deja au maximum !\n");
                return 0;
            }

            joueur->vie++;

            free(joueur->inventaire[i]);

            for (int j = i; j < joueur->nb_objets - 1; j++) {
                joueur->inventaire[j] = joueur->inventaire[j + 1];
            }

            joueur->nb_objets--;

            printf("\nPotion utilisee ! Vie actuelle : %d\n",
                   joueur->vie);

            return 1;
        }
    }

    printf("\nAucune potion disponible.\n");
    return 0;
}


/* Liberer la memoire de l'inventaire */
void libererInventaire(Joueur *joueur) {
    if (joueur == NULL || joueur->inventaire == NULL) {
        return;
    }

    for (int i = 0; i < joueur->nb_objets; i++) {
        free(joueur->inventaire[i]);
    }

    free(joueur->inventaire);

    joueur->inventaire = NULL;
    joueur->nb_objets = 0;
    joueur->capacite = 0;
}
