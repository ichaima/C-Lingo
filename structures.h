#ifndef STRUCTURES_H
#define STRUCTURES_H

// Constantes
#define MAX_NOM 50
#define MAX_ENONCE 500
#define MAX_TITRE 100
#define MAX_SOLUTION 2000
#define MAX_TEST 100
#define MAX_LECON 1000  // CHANGÉ : "LEÇON" -> "LECON"

// Catégories d'exercices
typedef enum {
    POINTEURS,
    STRUCTURES,
    RECURSIVITE,
    FICHIERS,
    MATRICES,
    TRI,
    VARIABLES,
    BOUCLES,
    FONCTIONS
} Categorie;

// Structure pour un exercice
typedef struct {
    int id;
    char titre[MAX_TITRE];
    char enonce[MAX_ENONCE];
    Categorie categorie;
    int niveau;                  // 1=facile, 2=moyen, 3=difficile
    int points;                  // Points gagnés si réussi
    char solution[MAX_SOLUTION];
    char tests[3][MAX_TEST];
    char explication[500];       // Explication du concept
} Exercice;

// Structure pour une leçon
typedef struct {
    int id;
    char titre[100];
    char contenu[MAX_LECON];     // CHANGÉ : "LEÇON" -> "LECON"
    char exemple[500];           // Exemple de code
    int exercices_lies[5];       // IDs des exercices liés
    int nb_exercices_lies;
} Lecon;

// Structure pour un badge
typedef struct {
    char nom[50];
    char description[100];
    int obtenu; // 0 = non obtenu, 1 = obtenu
} Badge;

// Structure pour un étudiant
typedef struct {
    char nom[MAX_NOM];
    int score_total;
    int exercices_reussis[100];
    int nb_reussis;
    Badge badges[10];
    int nb_badges;
    int lecons_completees[20];
    int nb_lecons_completees;
} Etudiant;

#endif // STRUCTURES_H
