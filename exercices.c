#include <stdio.h>
#include "exercices.h"

// Définition des variables globales
Exercice banque_exercices[] = {
    // ============ NIVEAU 1 (FACILE) ============
    {
        .id = 1,
        .titre = "Calcul de factorielle",
        .enonce = "Ecrire une fonction 'factorielle' qui prend un entier n et retourne n!.\nUtilisez la recursivite.",
        .categorie = RECURSIVITE,
        .niveau = 1,
        .points = 10,
        .solution = "int factorielle(int n) {\n    if (n <= 1) return 1;\n    return n * factorielle(n - 1);\n}",
        .tests = {"factorielle(5) == 120", "factorielle(0) == 1", "factorielle(1) == 1"}
    },

    {
        .id = 2,
        .titre = "Echange de variables",
        .enonce = "Ecrire une fonction 'echanger' qui echange les valeurs de deux entiers.\nUtilisez des pointeurs.",
        .categorie = POINTEURS,
        .niveau = 1,
        .points = 8,
        .solution = "void echanger(int *a, int *b) {\n    int temp = *a;\n    *a = *b;\n    *b = temp;\n}",
        .tests = {"a=5,b=3 -> apres echange a=3,b=5"}
    },

    {
        .id = 3,
        .titre = "Somme d'un tableau",
        .enonce = "Ecrire une fonction 'somme_tableau' qui calcule la somme des elements d'un tableau d'entiers.",
        .categorie = POINTEURS,
        .niveau = 1,
        .points = 10,
        .solution = "int somme_tableau(int *tab, int taille) {\n    int somme = 0;\n    for(int i = 0; i < taille; i++) {\n        somme += tab[i];\n    }\n    return somme;\n}",
        .tests = {"tab={1,2,3}, taille=3 -> retourne 6"}
    },

    // ============ NIVEAU 2 (MOYEN) ============
    {
        .id = 4,
        .titre = "Triangle d'etoiles",
        .enonce = "Ecrire une fonction qui affiche un triangle d'etoiles de hauteur n.\nExemple pour n=3:\n*\n**\n***",
        .categorie = RECURSIVITE,
        .niveau = 2,
        .points = 12,
        .solution = "void triangle(int n) {\n    if (n > 0) {\n        triangle(n-1);\n        for(int i=0; i<n; i++) printf(\"*\");\n        printf(\"\\n\");\n    }\n}",
        .tests = {"triangle(3) affiche 3 lignes"}
    },

    {
        .id = 5,
        .titre = "Structure Etudiant",
        .enonce = "Creer une structure 'Etudiant' avec nom, prenom, age et moyenne.\nEcrire une fonction qui affiche ses informations.",
        .categorie = STRUCTURES,
        .niveau = 2,
        .points = 15,
        .solution = "typedef struct {\n    char nom[50];\n    char prenom[50];\n    int age;\n    float moyenne;\n} Etudiant;\n\nvoid afficher_etudiant(Etudiant e) {\n    printf(\"Nom: %s\\n\", e.nom);\n    printf(\"Prenom: %s\\n\", e.prenom);\n    printf(\"Age: %d\\n\", e.age);\n    printf(\"Moyenne: %.2f\\n\", e.moyenne);\n}",
        .tests = {"Structure correctement definie"}
    },

    {
        .id = 6,
        .titre = "Recherche dans tableau",
        .enonce = "Ecrire une fonction recursive qui recherche un element dans un tableau.\nRetourne 1 si trouve, 0 sinon.",
        .categorie = RECURSIVITE,
        .niveau = 2,
        .points = 15,
        .solution = "int rechercher(int *tab, int taille, int valeur) {\n    if (taille == 0) return 0;\n    if (tab[taille-1] == valeur) return 1;\n    return rechercher(tab, taille-1, valeur);\n}",
        .tests = {"tab={1,2,3}, valeur=2 -> retourne 1"}
    },

    // ============ NIVEAU 3 (DIFFICILE) ============
    {
        .id = 7,
        .titre = "Tri a bulles",
        .enonce = "Implementer l'algorithme de tri a bulles sur un tableau d'entiers.",
        .categorie = TRI,
        .niveau = 3,
        .points = 20,
        .solution = "void tri_bulles(int *tab, int taille) {\n    for(int i = 0; i < taille-1; i++) {\n        for(int j = 0; j < taille-i-1; j++) {\n            if (tab[j] > tab[j+1]) {\n                int temp = tab[j];\n                tab[j] = tab[j+1];\n                tab[j+1] = temp;\n            }\n        }\n    }\n}",
        .tests = {"tab={3,1,2} -> devient {1,2,3}"}
    },

    {
        .id = 8,
        .titre = "Matrice multiplication",
        .enonce = "Ecrire une fonction qui multiplie deux matrices carrees.",
        .categorie = MATRICES,
        .niveau = 3,
        .points = 25,
        .solution = "void multiplier_matrices(int A[3][3], int B[3][3], int C[3][3]) {\n    for(int i = 0; i < 3; i++) {\n        for(int j = 0; j < 3; j++) {\n            C[i][j] = 0;\n            for(int k = 0; k < 3; k++) {\n                C[i][j] += A[i][k] * B[k][j];\n            }\n        }\n    }\n}",
        .tests = {"Matrice 3x3 multiplication"}
    },

    {
        .id = 9,
        .titre = "Gestion fichier",
        .enonce = "Ecrire un programme qui lit un fichier texte et compte le nombre de lignes.",
        .categorie = FICHIERS,
        .niveau = 3,
        .points = 20,
        .solution = "int compter_lignes(char *nom_fichier) {\n    FILE *f = fopen(nom_fichier, \"r\");\n    if (!f) return -1;\n    \n    int lignes = 0;\n    char c;\n    while((c = fgetc(f)) != EOF) {\n        if (c == '\\n') lignes++;\n    }\n    fclose(f);\n    return lignes;\n}",
        .tests = {"Fichier avec 3 lignes -> retourne 3"}
    },

    {
        .id = 10,
        .titre = "Liste chainee",
        .enonce = "Creer une structure de liste chainee d'entiers et une fonction pour ajouter un element.",
        .categorie = STRUCTURES,
        .niveau = 3,
        .points = 30,
        .solution = "typedef struct Noeud {\n    int valeur;\n    struct Noeud *suivant;\n} Noeud;\n\nvoid ajouter_noeud(Noeud **tete, int valeur) {\n    Noeud *nouveau = malloc(sizeof(Noeud));\n    nouveau->valeur = valeur;\n    nouveau->suivant = *tete;\n    *tete = nouveau;\n}",
        .tests = {"Liste fonctionnelle"}
    }
};

int nombre_exercices = 10;
Etudiant etudiant_actuel = {"", 0, {0}, 0};
