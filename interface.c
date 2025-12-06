#include <stdio.h>
#include "exercices.h"

// Codes de couleurs pour terminal
#define RESET   "\033[0m"
#define ROUGE   "\033[31m"
#define VERT    "\033[32m"
#define JAUNE   "\033[33m"
#define BLEU    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define GRAS    "\033[1m"

// Affichage d'un exercice avec couleurs
void afficher_exercice_colore(Exercice ex) {
    printf("\n%s", CYAN);
    for(int i = 0; i < 50; i++) printf("=");
    printf(RESET);

    printf("\n%sID: %d | %s%s\n", GRAS, ex.id, ex.titre, RESET);
    printf("Categorie: %s", JAUNE);

    switch(ex.categorie) {
        case POINTEURS: printf("Pointeurs"); break;
        case STRUCTURES: printf("Structures"); break;
        case RECURSIVITE: printf("Recursivite"); break;
        case FICHIERS: printf("Fichiers"); break;
        case MATRICES: printf("Matrices"); break;
        case TRI: printf("Tri"); break;
    }

    printf("%s | Niveau: ", RESET);
    for(int i = 0; i < ex.niveau; i++) printf("%s*%s", JAUNE, RESET);
    printf(" | Points: %s%d%s\n", VERT, ex.points, RESET);

    printf("%s", CYAN);
    for(int i = 0; i < 50; i++) printf("=");
    printf(RESET);

    printf("\n%s%s\n", ex.enonce, RESET);
}

// Affichage de la progression sous forme de barre
void afficher_barre_progression(int actuel, int total) {
    int largeur = 50;
    int rempli = (actuel * largeur) / total;

    printf("\n[");
    for(int i = 0; i < largeur; i++) {
        if (i < rempli) printf("%s#%s", VERT, RESET);
        else printf(".");
    }
    printf("] %d/%d\n", actuel, total);
}

// Affichage d'une leçon
void afficher_lecon(Lecon lecon) {
    printf("\n%s", MAGENTA);
    for(int i = 0; i < 50; i++) printf("=");
    printf(RESET);

    printf("\n%sLEÇON %d: %s%s\n\n", GRAS, lecon.id, lecon.titre, RESET);
    printf("%sExplication:%s\n%s\n\n", BLEU, RESET, lecon.explication);
    printf("%sExemple:%s\n%s\n", VERT, RESET, lecon.exemple);

    printf("%s", MAGENTA);
    for(int i = 0; i < 50; i++) printf("=");
    printf("%s\n", RESET);
}
