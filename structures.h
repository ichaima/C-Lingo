#ifndef STRUCTURES_H
#define STRUCTURES_H

// Constantes
#define MAX_NOM 50
#define MAX_ENONCE 500
#define MAX_TITRE 100
#define MAX_SOLUTION 1000
#define MAX_TEST 100

// Nouveaux types d'exercices
typedef enum {
    POINTEURS,
    STRUCTURES,
    RECURSIVITE,
    FICHIERS,
    MATRICES,
    TRI
} Categorie;

// Structure enrichie UNIQUE pour Exercice
typedef struct {
    int id;
    char titre[MAX_TITRE];
    char enonce[MAX_ENONCE];
    Categorie categorie;
    int niveau;                  // 1=facile, 2=moyen, 3=difficile
    int points;                  // Points gagnés si réussi
    char solution[MAX_SOLUTION];
    char tests[3][MAX_TEST];     // Tests à vérifier
} Exercice;

// Structure pour un étudiant
typedef struct {
    char nom[MAX_NOM];           // Nom de l'étudiant
    int score_total;             // Score total
    int exercices_reussis[100];  // IDs des exercices réussis
    int nb_reussis;              // Nombre d'exercices réussis
} Etudiant;

#endif // STRUCTURES_H
