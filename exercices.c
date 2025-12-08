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
        .solution = "#include <stdio.h>\n\nint carre(int x) {\n    return x * x;\n}\n\nint main() {\n    int num = 5;\n    printf(\"Carre de %d = %d\\n\", num, carre(num));\n    return 0;\n}",
        .tests = {"Fonction correcte", "Calcul exact"},
        .explication = "Une fonction a un type de retour, un nom, des parametres et un corps."
    },
    {
        .id = 7,
        .titre = "Tableau et boucle",
        .enonce = "Creer un tableau de 5 entiers, le remplir et afficher la somme.",
        .categorie = BOUCLES,
        .niveau = 2,
        .points = 15,
        .solution = "#include <stdio.h>\n\nint main() {\n    int tab[5] = {1, 2, 3, 4, 5};\n    int somme = 0;\n    \n    for(int i = 0; i < 5; i++) {\n        somme += tab[i];\n    }\n    \n    printf(\"Somme: %d\\n\", somme);\n    return 0;\n}",
        .tests = {"Tableau correct", "Boucle fonctionnelle"},
        .explication = "Un tableau stocke plusieurs valeurs du meme type. Les indices commencent a 0."
    },
    {
        .id = 8,
        .titre = "Fonction maximum",
        .enonce = "Ecrire une fonction 'maximum' qui prend trois entiers et retourne le plus grand.",
        .categorie = FONCTIONS,
        .niveau = 2,
        .points = 15,
        .solution = "#include <stdio.h>\n\nint maximum(int a, int b, int c) {\n    int max = a;\n    if(b > max) max = b;\n    if(c > max) max = c;\n    return max;\n}\n\nint main() {\n    int a = 5, b = 9, c = 3;\n    printf(\"Maximum: %d\\n\", maximum(a, b, c));\n    return 0;\n}",
        .tests = {"Fonction correcte", "Test des 3 cas"},
        .explication = "Une fonction peut prendre plusieurs parametres. Comparez-les avec des if."
    },

    // ============ NIVEAU 3 : CONCEPTS AVANCES ============
    {
        .id = 9,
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
        .id = 10,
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
        .id = 11,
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
        .id = 12,
        .titre = "Tri a bulles",
        .enonce = "Implementer l'algorithme de tri a bulles sur un tableau d'entiers.",
        .categorie = TRI,
        .niveau = 3,
        .points = 30,
        .solution = "#include <stdio.h>\n\nvoid tri_bulles(int tab[], int taille) {\n    for(int i = 0; i < taille-1; i++) {\n        for(int j = 0; j < taille-i-1; j++) {\n            if(tab[j] > tab[j+1]) {\n                int temp = tab[j];\n                tab[j] = tab[j+1];\n                tab[j+1] = temp;\n            }\n        }\n    }\n}\n\nint main() {\n    int tab[] = {5, 2, 8, 1, 9};\n    int taille = 5;\n    \n    tri_bulles(tab, taille);\n    \n    printf(\"Tableau trie: \");\n    for(int i = 0; i < taille; i++) {\n        printf(\"%d \", tab[i]);\n    }\n    printf(\"\\n\");\n    return 0;\n}",
        .tests = {"Tri fonctionnel", "Echange correct"},
        .explication = "Le tri a bulles compare les elements adjacents et les echange si necessaire."
    },
    {
        .id = 13,
        .titre = "Pointeurs et tableaux",
        .enonce = "Utiliser un pointeur pour parcourir un tableau et afficher ses elements.",
        .categorie = POINTEURS,
        .niveau = 3,
        .points = 20,
        .solution = "#include <stdio.h>\n\nint main() {\n    int tab[] = {10, 20, 30, 40, 50};\n    int *ptr = tab;\n    \n    for(int i = 0; i < 5; i++) {\n        printf(\"Element %d: %d\\n\", i, *(ptr + i));\n    }\n    return 0;\n}",
        .tests = {"Pointeur sur tableau", "Affichage correct"},
        .explication = "Le nom d'un tableau est un pointeur constant sur son premier element."
    },
    {
        .id = 14,
        .titre = "Structure avec pointeurs",
        .enonce = "Creer une structure Voiture avec modele et prix. Utiliser un pointeur pour l'afficher.",
        .categorie = STRUCTURES,
        .niveau = 3,
        .points = 25,
        .solution = "#include <stdio.h>\n#include <string.h>\n\ntypedef struct {\n    char modele[50];\n    float prix;\n} Voiture;\n\nint main() {\n    Voiture v1 = {\"Toyota\", 20000.50};\n    Voiture *ptr = &v1;\n    \n    printf(\"Modele: %s\\n\", ptr->modele);\n    printf(\"Prix: %.2f\\n\", ptr->prix);\n    return 0;\n}",
        .tests = {"Structure correcte", "Pointeur utilise"},
        .explication = "ptr->champ est equivalent a (*ptr).champ pour acceder aux champs d'une structure."
    },
    {
        .id = 15,
        .titre = "Recursivite Fibonacci",
        .enonce = "Ecrire une fonction recursive qui calcule le n-ieme terme de la suite de Fibonacci.",
        .categorie = RECURSIVITE,
        .niveau = 3,
        .points = 30,
        .solution = "#include <stdio.h>\n\nint fibonacci(int n) {\n    if(n <= 1) return n;\n    return fibonacci(n-1) + fibonacci(n-2);\n}\n\nint main() {\n    int n = 7;\n    printf(\"Fibonacci(%d) = %d\\n\", n, fibonacci(n));\n    return 0;\n}",
        .tests = {"Recursivite correcte", "Suite Fibonacci"},
        .explication = "La suite de Fibonacci: F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2)."
    },
    {
        .id = 16,
        .titre = "Tri par selection",
        .enonce = "Implementer l'algorithme de tri par selection sur un tableau d'entiers.",
        .categorie = TRI,
        .niveau = 3,
        .points = 30,
        .solution = "#include <stdio.h>\n\nvoid tri_selection(int tab[], int taille) {\n    for(int i = 0; i < taille-1; i++) {\n        int min_index = i;\n        for(int j = i+1; j < taille; j++) {\n            if(tab[j] < tab[min_index]) {\n                min_index = j;\n            }\n        }\n        int temp = tab[i];\n        tab[i] = tab[min_index];\n        tab[min_index] = temp;\n    }\n}\n\nint main() {\n    int tab[] = {64, 25, 12, 22, 11};\n    int taille = 5;\n    \n    tri_selection(tab, taille);\n    \n    printf(\"Tableau trie: \");\n    for(int i = 0; i < taille; i++) {\n        printf(\"%d \", tab[i]);\n    }\n    printf(\"\\n\");\n    return 0;\n}",
        .tests = {"Tri fonctionnel", "Echange correct"},
        .explication = "Le tri par selection trouve le minimum et le place au debut a chaque iteration."
    },
    {
        .id = 17,
        .titre = "Matrice 2x2",
        .enonce = "Creer une matrice 2x2 d'entiers, la remplir et afficher la somme de chaque ligne.",
        .categorie = MATRICES,
        .niveau = 3,
        .points = 25,
        .solution = "#include <stdio.h>\n\nint main() {\n    int matrice[2][2] = {{1, 2}, {3, 4}};\n    \n    for(int i = 0; i < 2; i++) {\n        int somme = 0;\n        for(int j = 0; j < 2; j++) {\n            somme += matrice[i][j];\n        }\n        printf(\"Somme ligne %d: %d\\n\", i, somme);\n    }\n    return 0;\n}",
        .tests = {"Matrice correcte", "Calcul des sommes"},
        .explication = "Une matrice est un tableau a deux dimensions. Indices: [ligne][colonne]."
    },
    {
        .id = 18,
        .titre = "Manipulation fichiers",
        .enonce = "Creer un fichier texte, ecrire une ligne dedans, puis lire et afficher son contenu.",
        .categorie = FICHIERS,
        .niveau = 3,
        .points = 30,
        .solution = "#include <stdio.h>\n\nint main() {\n    FILE *fichier = fopen(\"test.txt\", \"w\");\n    if(fichier) {\n        fprintf(fichier, \"Bonjour le monde!\\n\");\n        fclose(fichier);\n    }\n    \n    fichier = fopen(\"test.txt\", \"r\");\n    if(fichier) {\n        char ligne[100];\n        fgets(ligne, sizeof(ligne), fichier);\n        printf(\"Contenu: %s\", ligne);\n        fclose(fichier);\n    }\n    return 0;\n}",
        .tests = {"Creation fichier", "Lecture correcte"},
        .explication = "fopen() ouvre un fichier, fprintf() ecrit, fgets() lit, fclose() ferme."
    }
};

int nombre_exercices = 18;

// ============ PARCOURS DE LECONS COMPLET ============

Lecon parcours_lecons[] = {
    {
        .id = 1,
        .titre = "Introduction au C",
        .contenu = "Le C est un langage de programmation cree en 1972.\n"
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
        .exercices_lies = {1, 2, 3, 0, 0},
        .nb_exercices_lies = 3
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
        .exercices_lies = {4, 5, 7, 0, 0},
        .nb_exercices_lies = 3
    },
    {
        .id = 4,
        .titre = "Fonctions",
        .contenu = "Une fonction est un bloc de code qui realise une tache specifique.\n\n"
                  "Structure :\n"
                  "type_retour nom_fonction(parametres) {\n"
                  "    // corps de la fonction\n"
                  "    return valeur;\n"
                  "}\n\n"
                  "Avantages :\n"
                  "- Reutilisation du code\n"
                  "- Modularite\n"
                  "- Lisibilite",
        .exemple = "// Declaration\nint addition(int a, int b);\n\n// Definition\nint addition(int a, int b) {\n    return a + b;\n}\n\n// Appel\nint resultat = addition(5, 3);",
        .exercices_lies = {6, 8, 0, 0, 0},
        .nb_exercices_lies = 2
    },
    {
        .id = 5,
        .titre = "Tableaux",
        .contenu = "Un tableau est une collection de variables du meme type.\n\n"
                  "Declaration : type nom_tableau[taille];\n"
                  "Exemple : int notes[5];\n\n"
                  "Acces : nom_tableau[indice]\n"
                  "Indices commencent a 0 !\n\n"
                  "Initialisation :\n"
                  "int tab[3] = {1, 2, 3};",
        .exemple = "int nombres[5] = {10, 20, 30, 40, 50};\nint somme = 0;\n\nfor(int i = 0; i < 5; i++) {\n    somme += nombres[i];\n}\nprintf(\"Somme: %d\\n\", somme);",
        .exercices_lies = {7, 12, 13, 0, 0},
        .nb_exercices_lies = 3
    },
    {
        .id = 6,
        .titre = "Pointeurs",
        .contenu = "Un pointeur est une variable qui contient l'adresse d'une autre variable.\n\n"
                  "Declaration : type *nom_pointeur;\n"
                  "Exemple : int *ptr;\n\n"
                  "Operateurs :\n"
                  "- & : adresse de\n"
                  "- * : valeur pointee\n\n"
                  "Utilisation :\n"
                  "int x = 10;\n"
                  "int *ptr = &x;  // ptr contient l'adresse de x\n"
                  "printf(\"%d\", *ptr);  // affiche 10",
        .exemple = "int x = 42;\nint *ptr = &x;\nprintf(\"Valeur: %d\\n\", *ptr);\nprintf(\"Adresse: %p\\n\", ptr);",
        .exercices_lies = {9, 13, 14, 0, 0},
        .nb_exercices_lies = 3
    },
    {
        .id = 7,
        .titre = "Structures",
        .contenu = "Une structure permet de regrouper plusieurs variables de types differents.\n\n"
                  "Definition :\n"
                  "struct NomStructure {\n"
                  "    type1 champ1;\n"
                  "    type2 champ2;\n"
                  "};\n\n"
                  "Utilisation avec typedef :\n"
                  "typedef struct {\n"
                  "    char nom[50];\n"
                  "    int age;\n"
                  "} Personne;\n\n"
                  "Acces : variable.champ",
        .exemple = "typedef struct {\n    char nom[50];\n    int age;\n    float taille;\n} Personne;\n\nPersonne p1;\nstrcpy(p1.nom, \"Jean\");\np1.age = 25;\np1.taille = 1.75;",
        .exercices_lies = {10, 14, 0, 0, 0},
        .nb_exercices_lies = 2
    },
    {
        .id = 8,
        .titre = "Recursivite",
        .contenu = "Une fonction recursive est une fonction qui s'appelle elle-meme.\n\n"
                  "Deux parties essentielles :\n"
                  "1. Cas de base : condition d'arret\n"
                  "2. Appel recursif : fonction s'appelle avec parametre modifie\n\n"
                  "Exemple classique : factorielle\n"
                  "n! = n * (n-1)!\n"
                  "0! = 1 (cas de base)",
        .exemple = "int factorielle(int n) {\n    if(n <= 1)  // cas de base\n        return 1;\n    return n * factorielle(n-1);  // appel recursif\n}",
        .exercices_lies = {11, 15, 0, 0, 0},
        .nb_exercices_lies = 2
    },
    {
        .id = 9,
        .titre = "Algorithmes de tri",
        .contenu = "Trier signifie organiser des elements dans un ordre specifique.\n\n"
                  "Tri a bulles :\n"
                  "- Compare les elements adjacents\n"
                  "- Echange si necessaire\n"
                  "- Repete jusqu'a ce que le tableau soit trie\n\n"
                  "Tri par selection :\n"
                  "- Trouve le minimum\n"
                  "- Le place au debut\n"
                  "- Repete pour le reste du tableau",
        .exemple = "// Tri a bulles\nfor(i = 0; i < n-1; i++) {\n    for(j = 0; j < n-i-1; j++) {\n        if(tab[j] > tab[j+1]) {\n            // echanger\n        }\n    }\n}",
        .exercices_lies = {12, 16, 0, 0, 0},
        .nb_exercices_lies = 2
    },
    {
        .id = 10,
        .titre = "Matrices",
        .contenu = "Une matrice est un tableau a deux dimensions.\n\n"
                  "Declaration : type nom_matrice[lignes][colonnes];\n"
                  "Exemple : int mat[3][3];\n\n"
                  "Acces : mat[i][j]  // i=ligne, j=colonne\n\n"
                  "Initialisation :\n"
                  "int mat[2][2] = {{1, 2}, {3, 4}};",
        .exemple = "int matrice[2][3] = {{1, 2, 3}, {4, 5, 6}};\n\nfor(int i = 0; i < 2; i++) {\n    for(int j = 0; j < 3; j++) {\n        printf(\"%d \", matrice[i][j]);\n    }\n    printf(\"\\n\");\n}",
        .exercices_lies = {17, 0, 0, 0, 0},
        .nb_exercices_lies = 1
    },
    {
        .id = 11,
        .titre = "Manipulation de fichiers",
        .contenu = "En C, on peut lire et ecrire dans des fichiers.\n\n"
                  "Fonctions principales :\n"
                  "- fopen() : ouvrir un fichier\n"
                  "- fclose() : fermer un fichier\n"
                  "- fprintf() : ecrire dans un fichier\n"
                  "- fscanf() : lire depuis un fichier\n"
                  "- fgets() : lire une ligne\n\n"
                  "Modes :\n"
                  "- \"r\" : lecture\n"
                  "- \"w\" : ecriture (cree ou ecrase)\n"
                  "- \"a\" : ajout",
        .exemple = "FILE *fichier = fopen(\"test.txt\", \"w\");\nif(fichier != NULL) {\n    fprintf(fichier, \"Bonjour\\n\");\n    fclose(fichier);\n}",
        .exercices_lies = {18, 0, 0, 0, 0},
        .nb_exercices_lies = 1
    }
};

int nombre_lecons = 11;

// ============ BADGES ============

Badge liste_badges[] = {
    {"Premier pas", "A complete votre premier exercice", 0},
    {"Apprenti C", "A complete 5 exercices", 0},
    {"Maitre des bases", "A complete tous les exercices de niveau 1", 0},
    {"Pointeur Pro", "A reussi 2 exercices de pointeurs", 0},
    {"Recursif Confirme", "A reussi l'exercice de factorielle", 0},
    {"Expert C", "Score total de 100 points", 0},
    {"Maitre des fonctions", "A reussi 3 exercices de fonctions", 0},
    {"Roi des structures", "A reussi 2 exercices de structures", 0},
    {"Gourou des tris", "A reussi 2 exercices de tri", 0},
    {"Legende C", "A reussi tous les exercices", 0}
};

int nombre_badges = 10;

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

void afficher_categories() {
    printf("\n=== CATEGORIES DISPONIBLES ===\n");
    printf("1. Variables\n");
    printf("2. Boucles et conditions\n");
    printf("3. Fonctions\n");
    printf("4. Pointeurs\n");
    printf("5. Structures\n");
    printf("6. Recursivite\n");
    printf("7. Tri\n");
    printf("8. Matrices\n");
    printf("9. Fichiers\n");
}
