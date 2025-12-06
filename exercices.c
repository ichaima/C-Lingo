#include <stdio.h>
#include "exercices.h"

// ============ BANQUE D'EXERCICES ============

Exercice banque_exercices[] = {
    // ============ NIVEAU 1 : BASES ============
    {
        .id = 1,
        .titre = "Hello World",
        .enonce = "Ecrire un programme qui affiche 'Bonjour le monde!'",
        .categorie = FONCTIONS,
        .niveau = 1,
        .points = 5,
        .solution = "#include <stdio.h>\n\nint main() {\n    printf(\"Bonjour le monde!\\n\");\n    return 0;\n}",
        .tests = {"Compilation reussie", "Affiche le bon message"},
        .explication = "printf() est la fonction pour afficher du texte. \\n fait un retour a la ligne."
    },
    {
        .id = 2,
        .titre = "Variables et types",
        .enonce = "Declarer et initialiser trois variables : un entier, un reel et un caractere. Les afficher.",
        .categorie = VARIABLES,
        .niveau = 1,
        .points = 8,
        .solution = "#include <stdio.h>\n\nint main() {\n    int age = 20;\n    float prix = 19.99;\n    char lettre = 'A';\n    \n    printf(\"Age: %d\\n\", age);\n    printf(\"Prix: %.2f\\n\", prix);\n    printf(\"Lettre: %c\\n\", lettre);\n    \n    return 0;\n}",
        .tests = {"Types corrects", "Affichage formate"},
        .explication = "int pour les entiers, float pour les reels, char pour les caracteres."
    },
    {
        .id = 3,
        .titre = "Operations arithmetiques",
        .enonce = "Ecrire un programme qui demande deux nombres et affiche leur somme, produit et quotient.",
        .categorie = VARIABLES,
        .niveau = 1,
        .points = 10,
        .solution = "#include <stdio.h>\n\nint main() {\n    float a, b;\n    \n    printf(\"Entrez deux nombres: \");\n    scanf(\"%f %f\", &a, &b);\n    \n    printf(\"Somme: %.2f\\n\", a + b);\n    printf(\"Produit: %.2f\\n\", a * b);\n    if(b != 0) {\n        printf(\"Quotient: %.2f\\n\", a / b);\n    } else {\n        printf(\"Division par zero impossible\\n\");\n    }\n    \n    return 0;\n}",
        .tests = {"Gestion division par 0", "Calculs corrects"},
        .explication = "Les operateurs de base sont +, -, *, /. scanf() lit l'entree utilisateur."
    },

    // ============ NIVEAU 2 : STRUCTURES DE CONTROLE ============
    {
        .id = 4,
        .titre = "Boucle for simple",
        .enonce = "Afficher les nombres de 1 a 10 avec une boucle for.",
        .categorie = BOUCLES,
        .niveau = 2,
        .points = 12,
        .solution = "#include <stdio.h>\n\nint main() {\n    for(int i = 1; i <= 10; i++) {\n        printf(\"%d \", i);\n    }\n    printf(\"\\n\");\n    return 0;\n}",
        .tests = {"Boucle de 1 a 10", "Affichage correct"},
        .explication = "La boucle for a 3 parties : initialisation, condition, incrementation."
    },
    {
        .id = 5,
        .titre = "Condition if-else",
        .enonce = "Demander un nombre et afficher s'il est positif, negatif ou nul.",
        .categorie = BOUCLES,
        .niveau = 2,
        .points = 12,
        .solution = "#include <stdio.h>\n\nint main() {\n    int n;\n    printf(\"Entrez un nombre: \");\n    scanf(\"%d\", &n);\n    \n    if(n > 0) {\n        printf(\"Positif\\n\");\n    } else if(n < 0) {\n        printf(\"Negatif\\n\");\n    } else {\n        printf(\"Nul\\n\");\n    }\n    \n    return 0;\n}",
        .tests = {"Test des 3 cas", "Condition correcte"},
        .explication = "if teste une condition, else if teste d'autres conditions, else est le cas par defaut."
    },
    {
        .id = 6,
        .titre = "Fonction simple",
        .enonce = "Creer une fonction 'carre' qui retourne le carre d'un nombre.",
        .categorie = FONCTIONS,
        .niveau = 2,
        .points = 15,
        .solution = "#include <stdio.h>\n\n// Declaration\nint carre(int x);\n\nint main() {\n    int num = 5;\n    printf(\"Carre de %d = %d\\n\", num, carre(num));\n    return 0;\n}\n\n// Definition\nint carre(int x) {\n    return x * x;\n}",
        .tests = {"Fonction correcte", "Calcul exact"},
        .explication = "Une fonction a un type de retour, un nom, des parametres et un corps."
    },

    // ============ NIVEAU 3 : CONCEPTS AVANCES ============
    {
        .id = 7,
        .titre = "Pointeurs basiques",
        .enonce = "Declarer un pointeur vers un entier, l'initialiser et afficher la valeur et l'adresse.",
        .categorie = POINTEURS,
        .niveau = 3,
        .points = 20,
        .solution = "#include <stdio.h>\n\nint main() {\n    int x = 10;\n    int *ptr = &x;\n    \n    printf(\"Valeur de x: %d\\n\", x);\n    printf(\"Adresse de x: %p\\n\", (void*)&x);\n    printf(\"Valeur via pointeur: %d\\n\", *ptr);\n    \n    return 0;\n}",
        .tests = {"Pointeur correct", "Affichage adresse"},
        .explication = "Un pointeur stocke une adresse memoire. & donne l'adresse, * dereference."
    },
    {
        .id = 8,
        .titre = "Structure Etudiant",
        .enonce = "Creer une structure Etudiant avec nom, age, moyenne. Creer et afficher un etudiant.",
        .categorie = STRUCTURES,
        .niveau = 3,
        .points = 25,
        .solution = "#include <stdio.h>\n#include <string.h>\n\ntypedef struct {\n    char nom[50];\n    int age;\n    float moyenne;\n} Etudiant;\n\nint main() {\n    Etudiant e1;\n    strcpy(e1.nom, \"Alice\");\n    e1.age = 20;\n    e1.moyenne = 15.5;\n    \n    printf(\"Nom: %s\\n\", e1.nom);\n    printf(\"Age: %d\\n\", e1.age);\n    printf(\"Moyenne: %.2f\\n\", e1.moyenne);\n    \n    return 0;\n}",
        .tests = {"Structure correcte", "Affichage formate"},
        .explication = "Les structures permettent de regrouper plusieurs variables de types differents."
    },
    {
        .id = 9,
        .titre = "Recursivite factorielle",
        .enonce = "Ecrire une fonction recursive qui calcule la factorielle d'un nombre.",
        .categorie = RECURSIVITE,
        .niveau = 3,
        .points = 25,
        .solution = "#include <stdio.h>\n\nint factorielle(int n) {\n    if(n <= 1) return 1;\n    return n * factorielle(n - 1);\n}\n\nint main() {\n    int n = 5;\n    printf(\"Factorielle de %d = %d\\n\", n, factorielle(n));\n    return 0;\n}",
        .tests = {"Recursivite correcte", "Cas de base"},
        .explication = "La recursivite c'est quand une fonction s'appelle elle-meme. Il faut un cas d'arret."
    },
    {
        .id = 10,
        .titre = "Tri a bulles",
        .enonce = "Implementer l'algorithme de tri a bulles sur un tableau d'entiers.",
        .categorie = TRI,
        .niveau = 3,
        .points = 30,
        .solution = "#include <stdio.h>\n\nvoid tri_bulles(int tab[], int taille) {\n    for(int i = 0; i < taille-1; i++) {\n        for(int j = 0; j < taille-i-1; j++) {\n            if(tab[j] > tab[j+1]) {\n                // Echanger\n                int temp = tab[j];\n                tab[j] = tab[j+1];\n                tab[j+1] = temp;\n            }\n        }\n    }\n}\n\nint main() {\n    int tab[] = {5, 2, 8, 1, 9};\n    int taille = 5;\n    \n    tri_bulles(tab, taille);\n    \n    printf(\"Tableau trie: \");\n    for(int i = 0; i < taille; i++) {\n        printf(\"%d \", tab[i]);\n    }\n    printf(\"\\n\");\n    \n    return 0;\n}",
        .tests = {"Tri fonctionnel", "Echange correct"},
        .explication = "Le tri a bulles compare les elements adjacents et les echange si necessaire."
    }
};

int nombre_exercices = 10;

// ============ PARCOURS DE LECONS ============

Lecon parcours_lecons[] = {
    {
        .id = 1,
        .titre = "Introduction au C",
        .contenu = "Le C est un langage de programmation imperative cree en 1972.\n"
                  "Il est toujours largement utilise pour :\n"
                  "- Les systemes d'exploitation\n"
                  "- Les systemes embarques\n"
                  "- Les compilateurs\n"
                  "- Les jeux video\n\n"
                  "Caracteristiques :\n"
                  "- Langage de bas niveau\n"
                  "- Compile (pas interprete)\n"
                  "- Portable\n"
                  "- Efficace et rapide",
        .exemple = "// Mon premier programme C\n#include <stdio.h>\n\nint main() {\n    printf(\"Bonjour!\\n\");\n    return 0;\n}",
        .exercices_lies = {1, 0, 0, 0, 0},
        .nb_exercices_lies = 1
    },
    {
        .id = 2,
        .titre = "Variables et types",
        .contenu = "En C, une variable est un espace memoire nomme.\n\n"
                  "Types de base :\n"
                  "- int : entier (ex: 42, -3, 0)\n"
                  "- float : reel simple precision (ex: 3.14, -2.5)\n"
                  "- double : reel double precision\n"
                  "- char : caractere (ex: 'A', 'b', '9')\n\n"
                  "Declaration : type nom_variable;\n"
                  "Initialisation : type nom_variable = valeur;",
        .exemple = "int age = 25;\nfloat prix = 19.99;\nchar lettre = 'A';\ndouble pi = 3.1415926535;",
        .exercices_lies = {2, 3, 0, 0, 0},
        .nb_exercices_lies = 2
    },
    {
        .id = 3,
        .titre = "Boucles et conditions",
        .contenu = "Les structures de controle permettent de :\n"
                  "- Repeter des instructions (boucles)\n"
                  "- Executer conditionnellement (if/else)\n\n"
                  "Boucles :\n"
                  "for(init; condition; increment) { ... }\n"
                  "while(condition) { ... }\n"
                  "do { ... } while(condition);\n\n"
                  "Conditions :\n"
                  "if(condition) { ... }\n"
                  "else if(autre_condition) { ... }\n"
                  "else { ... }",
        .exemple = "// Boucle for\nfor(int i = 0; i < 5; i++) {\n    printf(\"%d \", i);\n}\n\n// Condition\nif(age >= 18) {\n    printf(\"Majeur\\n\");\n} else {\n    printf(\"Mineur\\n\");\n}",
        .exercices_lies = {4, 5, 0, 0, 0},
        .nb_exercices_lies = 2
    }
};

int nombre_lecons = 3;

// ============ BADGES ============

Badge liste_badges[] = {
    {"Premier pas", "A complete votre premier exercice", 0},
    {"Apprenti C", "A complete 5 exercices", 0},
    {"Maitre des bases", "A complete tous les exercices de niveau 1", 0},
    {"Pointeur Pro", "A reussi 2 exercices de pointeurs", 0},
    {"Recursif Confirme", "A reussi l'exercice de factorielle", 0},
    {"Expert C", "Score total de 100 points", 0}
};

int nombre_badges = 6;

// ============ ETUDIANT ACTUEL ============

Etudiant etudiant_actuel = {"", 0, {0}, 0, {{0}}, 0, {0}, 0};

// ============ FONCTIONS ============

Exercice* trouver_exercice(int id) {
    for(int i = 0; i < nombre_exercices; i++) {
        if(banque_exercices[i].id == id) {
            return &banque_exercices[i];
        }
    }
    return NULL;
}

Lecon* trouver_lecon(int id) {
    for(int i = 0; i < nombre_lecons; i++) {
        if(parcours_lecons[i].id == id) {
            return &parcours_lecons[i];
        }
    }
    return NULL;
}
