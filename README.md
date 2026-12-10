# SHADOW ESCAPE

### Jeu d'évasion dans un donjon – Projet en langage C

## 1. Présentation du projet

Shadow Escape est un jeu d'aventure et de réflexion développé en langage C.

Le joueur incarne un prisonnier enfermé dans un donjon. Son objectif est de trouver une clé, déverrouiller une porte et atteindre la sortie tout en évitant les pièges et les ennemis.

Le jeu fonctionne dans un terminal et propose deux niveaux de difficulté.

## 2. Objectifs du jeu

Pour gagner, le joueur doit :

- Explorer le labyrinthe.
- Trouver la clé permettant d'ouvrir la porte.
- Éviter les pièges et les ennemis.
- Atteindre la sortie du donjon.

Le joueur perd lorsque ses points de vie arrivent à zéro.

## 3. Les niveaux de difficulté

Deux difficultés sont disponibles :

| Difficulté | Vies | Pièges | Ennemis |
| ---------- | ---: | -----: | ------: |
| Facile     |    3 |      1 |       1 |
| Difficile  |    2 |      3 |       2 |

Les pièges et les ennemis sont placés aléatoirement sur des cases accessibles du labyrinthe.

## 4. Les commandes

| Touche | Action                      |
| ------ | --------------------------- |
| Z      | Se déplacer vers le haut    |
| Q      | Se déplacer vers la gauche  |
| S      | Se déplacer vers le bas     |
| D      | Se déplacer vers la droite  |
| V      | Sauvegarder la partie       |
| C      | Charger une partie          |
| X      | Retourner au menu principal |

## 5. Les symboles de la carte

| Symbole | Signification     |
| ------- | ----------------- |
| P       | Joueur            |
| K       | Clé               |
| E       | Ennemi            |
| T       | Piège             |
| D       | Porte verrouillée |
| S       | Sortie            |
| #       | Mur               |
| Espace  | Chemin libre      |

## 6. Architecture du projet

Le projet est organisé en plusieurs dossiers.

### Dossier include/

Il contient les fichiers d'en-tête (.h) qui déclarent les structures et les fonctions utilisées dans le programme.

- carte.h : définition de la structure Carte et des fonctions liées à la carte.
- joueur.h : définition de la structure Joueur et des fonctions de déplacement.
- ennemis.h : déclaration de la fonction de rencontre avec un ennemi.
- inventaire.h : déclaration de la fonction d'affichage de l'inventaire.
- game.h : déclaration de la fonction principale de lancement du jeu.

### Dossier src/

Il contient les fichiers sources (.c).

- main.c : point d'entrée du programme.
- game.c : gestion du menu, du déroulement des parties, des sauvegardes et du chargement.
- carte.c : création et affichage du labyrinthe, placement des objets.
- joueur.c : initialisation et déplacement du joueur.
- ennemis.c : gestion des rencontres avec les ennemis.
- inventaire.c : affichage des clés et des vies restantes.

### Dossier sauvegardes/

Il contient le fichier de sauvegarde de la partie.

### Dossier niveaux/

Il est destiné à accueillir les données des niveaux du jeu.

## 7. Fonctionnement technique

### Gestion de la carte

La carte est représentée par un tableau à deux dimensions de caractères.

Chaque caractère correspond à un élément du labyrinthe.

La carte possède 10 lignes et 15 colonnes.

### Placement des objets

Les clés, les pièges et les ennemis sont placés aléatoirement sur des cases accessibles.

Un parcours en largeur (BFS) permet d'identifier les cases accessibles depuis le
