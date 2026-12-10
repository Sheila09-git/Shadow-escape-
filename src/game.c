#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "carte.h"
#include "joueur.h"
#include "inventaire.h"

int sauvegarderPartie(Joueur joueur, Carte carte, int difficulte) {

    FILE *fichier = fopen("sauvegardes/partie.txt", "w");

    if (fichier == NULL) {
        printf("\nErreur lors de la sauvegarde !\n");
        return 0;
    }

    fprintf(fichier, "%d %d %d %d %d\n",
            joueur.x, joueur.y, joueur.vie,
            joueur.cles, difficulte);

    for (int i = 0; i < LIGNES; i++) {
        for (int j = 0; j < COLONNES; j++) {
            fprintf(fichier, "%d ", carte.cases[i][j]);
        }
        fprintf(fichier, "\n");
    }

    fclose(fichier);

    printf("\nPartie sauvegardee avec succes !\n");
    return 1;
}
static int carteValide(Carte carte, int joueurX, int joueurY) {

    int joueurs = 0;
    int sorties = 0;
    int cles = 0;
    int portes = 0;
    int pieges = 0;
    int ennemis = 0;

    for (int y = 0; y < LIGNES; y++) {
        for (int x = 0; x < COLONNES; x++) {

            char symbole = carte.cases[y][x];

            if (symbole != '#' && symbole != ' ' &&
                symbole != 'P' && symbole != 'K' &&
                symbole != 'T' && symbole != 'E' &&
                symbole != 'D' && symbole != 'S') {
                return 0;
            }

            if (y == 0 || y == LIGNES - 1 ||
                x == 0 || x == COLONNES - 1) {
                if (symbole != '#') {
                    return 0;
                }
            }

            if (symbole == 'P') joueurs++;
            if (symbole == 'S') sorties++;
            if (symbole == 'K') cles++;
            if (symbole == 'D') portes++;
            if (symbole == 'T') pieges++;
            if (symbole == 'E') ennemis++;
        }
    }

    return joueurs == 1 &&
           sorties == 1 &&
           cles <= 1 &&
           portes <= 1 &&
           pieges <= 3 &&
           ennemis <= 2 &&
           carte.cases[joueurY][joueurX] == 'P';
}
int chargerPartie(Joueur *joueur, Carte *carte, int *difficulte) {

    FILE *fichier = fopen("sauvegardes/partie.txt", "r");

    if (fichier == NULL) {
        printf("\nAucune sauvegarde disponible !\n");
        return 0;
    }

    Joueur joueurTemporaire;
    Carte carteTemporaire;
    int difficulteTemporaire;

    if (fscanf(fichier, "%d %d %d %d %d",
               &joueurTemporaire.x,
               &joueurTemporaire.y,
               &joueurTemporaire.vie,
               &joueurTemporaire.cles,
               &difficulteTemporaire) != 5) {

        fclose(fichier);
        printf("\nSauvegarde invalide !\n");
        return 0;
    }

    for (int i = 0; i < LIGNES; i++) {
        for (int j = 0; j < COLONNES; j++) {

            int valeur;

            if (fscanf(fichier, "%d", &valeur) != 1 ||
                valeur < 0 || valeur > 127) {

                fclose(fichier);
                printf("\nSauvegarde invalide !\n");
                return 0;
            }

            carteTemporaire.cases[i][j] = (char)valeur;
        }
    }

    fclose(fichier);

    int viesMax = difficulteTemporaire == 1 ? 3 : 2;

            if (joueurTemporaire.x <= 0 ||
        joueurTemporaire.x >= COLONNES - 1 ||
        joueurTemporaire.y <= 0 ||
        joueurTemporaire.y >= LIGNES - 1 ||
        difficulteTemporaire < 1 ||
        difficulteTemporaire > 2 ||
        joueurTemporaire.vie <= 0 ||
        joueurTemporaire.vie > viesMax ||
        joueurTemporaire.cles < 0 ||
        !carteValide(carteTemporaire,
                     joueurTemporaire.x,
                     joueurTemporaire.y)) {

        printf("\nDonnees de sauvegarde incorrectes !\n");
        return 0;
    }

    *joueur = joueurTemporaire;
    *carte = carteTemporaire;
    *difficulte = difficulteTemporaire;

    printf("\nPartie chargee avec succes !\n");

    return 1;
}
static void jouerPartie(Joueur *joueur, Carte *carte, int difficulte) {

    char direction;

    printf("\n========== SHADOW ESCAPE ==========\n");

    if (difficulte == 1) {
        printf("Difficulte : FACILE\n");
    } else {
        printf("Difficulte : DIFFICILE\n");
    }

    printf("\nVotre mission : trouver la cle,");
    printf("\ndeverrouiller la porte et atteindre la sortie.\n");

    printf("\nZ : Monter");
    printf("\nQ : Gauche");
    printf("\nS : Descendre");
    printf("\nD : Droite");
    printf("\nV : Sauvegarder");
    printf("\nC : Charger");
    printf("\nX : Menu principal\n");

    while (joueur->vie > 0) {

        printf("\n");
        afficherCarte(*carte);

        printf("\nVies : %d | Cles : %d\n",
               joueur->vie, joueur->cles);

        printf("Votre mouvement : ");

        if (scanf(" %c", &direction) != 1) {
            return;
        }

        if (direction >= 'A' && direction <= 'Z') {
            direction += 32;
        }

        if (direction == 'x') {
            printf("\nRetour au menu principal.\n");
            return;
        }

        if (direction == 'v') {
            sauvegarderPartie(*joueur, *carte, difficulte);
            continue;
        }

        if (direction == 'c') {
            int nouvelleDifficulte = difficulte;

            if (chargerPartie(joueur, carte, &nouvelleDifficulte)) {
                difficulte = nouvelleDifficulte;
            }

            continue;
        }

        deplacerJoueur(joueur, carte, direction);
        afficherInventaire(*joueur);

        if (joueur->x == 12 && joueur->y == 7) {

            printf("\n====================================\n");
            printf("       FELICITATIONS ! VOUS AVEZ GAGNE !\n");
            printf("====================================\n");

            return;
        }
    }

    printf("\nGAME OVER !\n");
}
static void afficherRegles(void) {

    printf("\n====================================\n");
    printf("          REGLES DU JEU             \n");
    printf("====================================\n");

    printf("\nOBJECTIF :\n");
    printf("Trouver la cle, ouvrir la porte et atteindre la sortie.\n");

    printf("\nCOMMANDES :\n");
    printf("Z : Monter\n");
    printf("Q : Aller a gauche\n");
    printf("S : Descendre\n");
    printf("D : Aller a droite\n");

    printf("\nATTENTION :\n");
    printf("- Les murs bloquent votre passage.\n");
    printf("- La porte necessite une cle.\n");
    printf("- Les pieges font perdre une vie.\n");
    printf("- Les ennemis vous font perdre une vie.\n");
    printf("- Vous perdez si vos vies tombent a zero.\n");

    printf("\nSAUVEGARDE :\n");
    printf("V : Sauvegarder une partie\n");
    printf("C : Charger une partie\n");
    printf("X : Retourner au menu principal\n");

    printf("\n====================================\n");
}
void lancerJeu(void) {

    srand((unsigned int)time(NULL));

    char choix;
    char difficulteChoisie;

    Carte carte;
    Joueur joueur;

    int difficulte;

    while (1) {

        printf("\n");
        printf("====================================\n");
        printf("                                    \n");
        printf("           SHADOW ESCAPE            \n");
        printf("                                    \n");
        printf("       ECHAPPEZ-VOUS DU DONJON      \n");
        printf("                                    \n");
        printf("====================================\n");

        printf("\n             MENU PRINCIPAL         \n");
        printf("\n");
        printf("       1. Nouvelle partie\n");
        printf("       2. Charger une partie\n");
        printf("       3. Regles du jeu\n");
        printf("       4. Quitter\n");

        printf("\n====================================\n");
        printf("Votre choix : ");

        if (scanf(" %c", &choix) != 1) {
            return;
        }

        if (choix == '1') {

            printf("\n===== CHOIX DE LA DIFFICULTE =====\n");
            printf("1. Facile (3 vies)\n");
            printf("2. Difficile (2 vies)\n");
            printf("Votre choix : ");

            if (scanf(" %c", &difficulteChoisie) != 1) {
                return;
            }

            if (difficulteChoisie != '1' &&
                difficulteChoisie != '2') {

                printf("\nDifficulte invalide !\n");
                continue;
            }

            difficulte = difficulteChoisie - '0';

            initialiserCarte(&carte, difficulte);
            initialiserJoueur(&joueur);

            joueur.vie = difficulte == 1 ? 3 : 2;

            jouerPartie(&joueur, &carte, difficulte);

        } else if (choix == '2') {

            if (chargerPartie(&joueur, &carte, &difficulte)) {
                jouerPartie(&joueur, &carte, difficulte);
            }

        } else if (choix == '3') {

            afficherRegles();

        } else if (choix == '4') {

            printf("\nMerci d'avoir joue a Shadow Escape !\n");
            return;

        } else {

            printf("\nChoix invalide ! Reessayez.\n");
        }
    }
}