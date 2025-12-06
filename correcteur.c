#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "exercices.h"

// Fonction pour compiler et exécuter du code C
int tester_code_c(char *code_utilisateur, char *tests[], int nb_tests) {
    printf("\n=== TEST DU CODE ===\n");

    // 1. Créer un fichier temporaire
    FILE *fichier = fopen("test_code.c", "w");
    if (!fichier) {
        printf("Erreur: impossible de creer le fichier de test.\n");
        return 0;
    }

    // 2. Écrire le code dans le fichier
    fprintf(fichier, "#include <stdio.h>\n");
    fprintf(fichier, "#include <stdlib.h>\n\n");
    fprintf(fichier, "%s\n\n", code_utilisateur);

    // 3. Ajouter une fonction main pour tester
    fprintf(fichier, "int main() {\n");
    fprintf(fichier, "    printf(\"\\n=== RESULTATS DES TESTS ===\\n\");\n");

    for(int i = 0; i < nb_tests && i < 3; i++) {
        if (strlen(tests[i]) > 0) {
            fprintf(fichier, "    // Test %d: %s\n", i+1, tests[i]);
            fprintf(fichier, "    printf(\"Test %d: %s\\n\");\n", i+1, tests[i]);
        }
    }

    fprintf(fichier, "    return 0;\n");
    fprintf(fichier, "}\n");
    fclose(fichier);

    // 4. Compiler le code
    printf("Compilation en cours...\n");
    int resultat_compilation = system("gcc -o test_program test_code.c 2> erreurs.txt");

    if (resultat_compilation != 0) {
        printf("❌ Erreur de compilation !\n");
        printf("Veuillez verifier votre syntaxe.\n");

        // Afficher les erreurs
        FILE *erreurs = fopen("erreurs.txt", "r");
        if (erreurs) {
            char ligne[200];
            while (fgets(ligne, sizeof(ligne), erreurs)) {
                printf("%s", ligne);
            }
            fclose(erreurs);
        }

        remove("test_code.c");
        remove("erreurs.txt");
        return 0;
    }

    // 5. Exécuter le programme
    printf("✅ Compilation reussie !\n");
    printf("Execution du programme...\n\n");
    system("./test_program");

    // 6. Nettoyer les fichiers temporaires
    remove("test_code.c");
    remove("test_program");
    remove("erreurs.txt");

    return 1;
}

// Fonction pour comparer deux codes
int comparer_codes(char *code1, char *code2) {
    // Simple comparaison de longueur (à améliorer)
    int similarite = 0;
    int len1 = strlen(code1);
    int len2 = strlen(code2);

    if (len1 > 0 && len2 > 0) {
        // Calcul simple de similarité
        similarite = 100 - (abs(len1 - len2) * 100 / (len1 > len2 ? len1 : len2));
    }

    return similarite;
}
