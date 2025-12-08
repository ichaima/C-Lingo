#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "exercices.h"

// ============ DECLARATIONS ============
void afficher_menu_principal();
void menu_parcours();
void menu_exercices();
void menu_progression();
void afficher_lecon_detail(Lecon *lecon);
void afficher_exercice_detail(Exercice *ex);
void marquer_exercice_reussi(int id_exercice, int points);
void verifier_badges();
void sauvegarder_progression(const char *nom_fichier);
void charger_progression(const char *nom_fichier);
void attendre_entree();
void effacer_ecran();
void mode_pratique(Exercice *ex);
void initialiser_etudiant();
int tester_code_simple(char *code_utilisateur, char *code_solution);
void afficher_statistiques();

// ============ VARIABLES GLOBALES ============
Etudiant etudiant_actuel = {"", 0, {0}, 0, {{"", "", 0}}, 0, {0}, 0};

// ============ FONCTION POUR EFFACER L'ECRAN ============
void effacer_ecran() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// ============ INITIALISER ETUDIANT ============
void initialiser_etudiant() {
    strcpy(etudiant_actuel.nom, "");
    etudiant_actuel.score_total = 0;
    etudiant_actuel.nb_reussis = 0;
    etudiant_actuel.nb_lecons_completees = 0;
    etudiant_actuel.nb_badges = 0;

    // Initialiser le tableau des exercices reussis
    for(int i = 0; i < 100; i++) {
        etudiant_actuel.exercices_reussis[i] = 0;
    }

    // Initialiser le tableau des lecons completees
    for(int i = 0; i < 20; i++) {
        etudiant_actuel.lecons_completees[i] = 0;
    }
}

// ============ TEST SIMPLE DE CODE ============
int tester_code_simple(char *code_utilisateur, char *code_solution) {
    // Version simplifiee du correcteur
    // Compare les mots-cles principaux

    int score = 0;

    // Verifier les includes
    if(strstr(code_utilisateur, "#include") != NULL) score += 10;

    // Verifier main()
    if(strstr(code_utilisateur, "main()") != NULL ||
       strstr(code_utilisateur, "main (") != NULL) score += 20;

    // Verifier printf
    if(strstr(code_utilisateur, "printf") != NULL) score += 10;

    // Verifier return
    if(strstr(code_utilisateur, "return") != NULL) score += 10;

    // Comparaison de longueur (approximative)
    int len_user = strlen(code_utilisateur);
    int len_sol = strlen(code_solution);

    if(len_user > len_sol * 0.5) score += 20; // Au moins 50% de la solution

    // Verifier les accolades
    int count_accolades = 0;
    for(int i = 0; code_utilisateur[i]; i++) {
        if(code_utilisateur[i] == '{' || code_utilisateur[i] == '}') count_accolades++;
    }
    if(count_accolades >= 2) score += 10;

    // Verifier les points-virgules
    int count_pv = 0;
    for(int i = 0; code_utilisateur[i]; i++) {
        if(code_utilisateur[i] == ';') count_pv++;
    }
    if(count_pv >= 2) score += 10;

    // Verifier les parentheses
    int count_parentheses = 0;
    for(int i = 0; code_utilisateur[i]; i++) {
        if(code_utilisateur[i] == '(' || code_utilisateur[i] == ')') count_parentheses++;
    }
    if(count_parentheses >= 2) score += 10;

    return score; // Score sur 100
}

// ============ MAIN ============
int main() {
    int choix;
    char nom_fichier[100];

    do {
        effacer_ecran();
        printf("========================================\n");
        printf("      BIENVENUE DANS C-LINGO!\n");
        printf("  La plateforme pour apprendre le C\n");
        printf("========================================\n\n");

        printf("1. Nouvel utilisateur\n");
        printf("2. Charger une progression existante\n");
        printf("3. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);
        getchar();

        switch(choix) {
            case 1:
                initialiser_etudiant();
                printf("\nEntrez votre nom : ");
                fgets(etudiant_actuel.nom, MAX_NOM, stdin);
                etudiant_actuel.nom[strcspn(etudiant_actuel.nom, "\n")] = 0;

                // Creer un nom de fichier basé sur le nom
                sprintf(nom_fichier, "progression_%s.txt", etudiant_actuel.nom);
                printf("\nBonjour %s! Votre progression sera sauvegardee dans: %s\n",
                       etudiant_actuel.nom, nom_fichier);
                attendre_entree();
                break;

            case 2:
                printf("\nEntrez votre nom : ");
                fgets(etudiant_actuel.nom, MAX_NOM, stdin);
                etudiant_actuel.nom[strcspn(etudiant_actuel.nom, "\n")] = 0;

                sprintf(nom_fichier, "progression_%s.txt", etudiant_actuel.nom);
                charger_progression(nom_fichier);

                if(strlen(etudiant_actuel.nom) > 0) {
                    printf("\nBon retour %s!\n", etudiant_actuel.nom);
                    printf("Votre progression a ete chargee.\n");
                    printf("Score : %d points\n", etudiant_actuel.score_total);
                } else {
                    printf("\nAucune progression trouvee pour ce nom.\n");
                    printf("Creation d'un nouveau profil...\n");
                    initialiser_etudiant();
                    strcpy(etudiant_actuel.nom, nom_fichier);
                }
                attendre_entree();
                break;
        }
    } while(choix == 3);

    if(choix == 3) return 0;

    // Menu principal
    do {
        effacer_ecran();
        afficher_menu_principal();
        scanf("%d", &choix);
        getchar();

        switch(choix) {
            case 1:
                menu_parcours();
                sauvegarder_progression(nom_fichier);
                break;
            case 2:
                menu_exercices();
                sauvegarder_progression(nom_fichier);
                break;
            case 3:
                menu_progression();
                break;
            case 4:
                printf("\nMerci d'avoir utilise C-Lingo!\n");
                printf("A bientot %s!\n", etudiant_actuel.nom);
                sauvegarder_progression(nom_fichier);
                break;
            default:
                printf("Choix invalide!\n");
                attendre_entree();
        }
    } while(choix != 4);

    return 0;
}

// ============ MENU PRINCIPAL ============
void afficher_menu_principal() {
    printf("\n========== MENU PRINCIPAL ==========\n");
    printf("Utilisateur: %s | Score: %d pts\n",
           etudiant_actuel.nom, etudiant_actuel.score_total);
    printf("-----------------------------------\n");
    printf("1. Parcours d'apprentissage\n");
    printf("2. Exercices pratiques\n");
    printf("3. Ma progression\n");
    printf("4. Quitter\n");
    printf("===================================\n");
    printf("Votre choix : ");
}

// ============ MENU PARCOURS ============
void menu_parcours() {
    int choix;
    do {
        effacer_ecran();
        printf("\n========== PARCOURS D'APPRENTISSAGE ==========\n");
        printf("Lecons disponibles (%d lecons):\n", nombre_lecons);

        for(int i = 0; i < nombre_lecons; i++) {
            int completee = 0;
            for(int j = 0; j < etudiant_actuel.nb_lecons_completees; j++) {
                if(etudiant_actuel.lecons_completees[j] == parcours_lecons[i].id) {
                    completee = 1;
                    break;
                }
            }

            printf("%2d. ", parcours_lecons[i].id);
            if(completee)
                printf("[X] ");
            else
                printf("[ ] ");

            printf("%s\n", parcours_lecons[i].titre);
        }

        printf("\n0. Retour au menu principal\n");
        printf("==============================================\n");
        printf("Choisissez une lecon : ");

        scanf("%d", &choix);
        getchar();

        if(choix > 0 && choix <= nombre_lecons) {
            Lecon *lecon = trouver_lecon(choix);
            if(lecon) {
                afficher_lecon_detail(lecon);

                int deja_complete = 0;
                for(int i = 0; i < etudiant_actuel.nb_lecons_completees; i++) {
                    if(etudiant_actuel.lecons_completees[i] == lecon->id) {
                        deja_complete = 1;
                        break;
                    }
                }

                if(!deja_complete) {
                    char reponse;
                    printf("\nVoulez-vous marquer cette lecon comme terminee ? (o/n) : ");
                    scanf("%c", &reponse);
                    getchar();

                    if(reponse == 'o' || reponse == 'O') {
                        etudiant_actuel.lecons_completees[etudiant_actuel.nb_lecons_completees] = lecon->id;
                        etudiant_actuel.nb_lecons_completees++;
                        printf("\n>>> Lecon marquee comme completee!\n");
                    }
                }

                attendre_entree();
            }
        } else if(choix != 0) {
            printf("Lecon non valide!\n");
            attendre_entree();
        }
    } while(choix != 0);
}

// ============ AFFICHAGE LECON DETAILLEE ============
void afficher_lecon_detail(Lecon *lecon) {
    effacer_ecran();
    printf("\n========================================\n");
    printf("LECON %d: %s\n", lecon->id, lecon->titre);
    printf("========================================\n\n");

    printf("%s\n\n", lecon->contenu);

    printf("Exemple de code :\n");
    printf("-----------------\n");
    printf("%s\n\n", lecon->exemple);

    if(lecon->nb_exercices_lies > 0) {
        printf("Exercices pratiques pour cette lecon :\n");
        printf("--------------------------------------\n");
        for(int i = 0; i < lecon->nb_exercices_lies; i++) {
            if(lecon->exercices_lies[i] > 0) {
                Exercice *ex = trouver_exercice(lecon->exercices_lies[i]);
                if(ex) {
                    int deja_reussi = 0;
                    for(int j = 0; j < etudiant_actuel.nb_reussis; j++) {
                        if(etudiant_actuel.exercices_reussis[j] == ex->id) {
                            deja_reussi = 1;
                            break;
                        }
                    }

                    printf("  ");
                    if(deja_reussi)
                        printf("[REUSSI] ");
                    else
                        printf("[      ] ");

                    printf("Exercice %d: %s (%d pts, Niv.%d)\n",
                           ex->id, ex->titre, ex->points, ex->niveau);
                }
            }
        }
    }
}

// ============ MENU EXERCICES ============
void menu_exercices() {
    int choix;
    do {
        effacer_ecran();
        printf("\n========== EXERCICES PRATIQUES ==========\n");
        printf("Exercices reussis: %d/%d | Score: %d pts\n",
               etudiant_actuel.nb_reussis, nombre_exercices, etudiant_actuel.score_total);
        printf("-----------------------------------------\n");
        printf("1. Voir tous les exercices\n");
        printf("2. Par niveau\n");
        printf("3. Par categorie\n");
        printf("4. Exercices non reussis\n");
        printf("5. Statistiques\n");
        printf("6. Retour au menu principal\n");
        printf("=========================================\n");
        printf("Votre choix : ");

        scanf("%d", &choix);
        getchar();

        switch(choix) {
            case 1: {
                effacer_ecran();
                printf("\n=== TOUS LES EXERCICES (%d exercices) ===\n\n", nombre_exercices);
                for(int i = 0; i < nombre_exercices; i++) {
                    int reussi = 0;
                    for(int j = 0; j < etudiant_actuel.nb_reussis; j++) {
                        if(etudiant_actuel.exercices_reussis[j] == banque_exercices[i].id) {
                            reussi = 1;
                            break;
                        }
                    }

                    printf("%2d. ", banque_exercices[i].id);
                    if(reussi)
                        printf("[X] ");
                    else
                        printf("[ ] ");

                    printf("%s (Niv.%d, %d pts)\n",
                           banque_exercices[i].titre,
                           banque_exercices[i].niveau,
                           banque_exercices[i].points);
                }

                printf("\nEntrez le numero d'un exercice (0 pour retour) : ");
                int id_ex;
                scanf("%d", &id_ex);
                getchar();

                if(id_ex > 0) {
                    Exercice *ex = trouver_exercice(id_ex);
                    if(ex) {
                        afficher_exercice_detail(ex);
                    } else {
                        printf("Exercice non trouve!\n");
                        attendre_entree();
                    }
                }
                break;
            }

            case 2: {
                effacer_ecran();
                printf("\n=== EXERCICES PAR NIVEAU ===\n");
                printf("1. Facile (Niveau 1)\n");
                printf("2. Moyen (Niveau 2)\n");
                printf("3. Difficile (Niveau 3)\n");
                printf("0. Retour\n");
                printf("Choix : ");
                int niveau;
                scanf("%d", &niveau);
                getchar();

                if(niveau >= 1 && niveau <= 3) {
                    printf("\nExercices de niveau %d :\n", niveau);
                    int count = 0;
                    for(int i = 0; i < nombre_exercices; i++) {
                        if(banque_exercices[i].niveau == niveau) {
                            int reussi = 0;
                            for(int j = 0; j < etudiant_actuel.nb_reussis; j++) {
                                if(etudiant_actuel.exercices_reussis[j] == banque_exercices[i].id) {
                                    reussi = 1;
                                    break;
                                }
                            }

                            printf("%2d. ", banque_exercices[i].id);
                            if(reussi)
                                printf("[X] ");
                            else
                                printf("[ ] ");

                            printf("%s (%d pts)\n",
                                   banque_exercices[i].titre,
                                   banque_exercices[i].points);
                            count++;
                        }
                    }

                    if(count == 0) {
                        printf("Aucun exercice de ce niveau.\n");
                    } else {
                        printf("\nChoisissez un exercice (0 pour retour) : ");
                        int ex_id;
                        scanf("%d", &ex_id);
                        getchar();

                        if(ex_id > 0) {
                            Exercice *ex = trouver_exercice(ex_id);
                            if(ex && ex->niveau == niveau) {
                                afficher_exercice_detail(ex);
                            } else {
                                printf("Exercice invalide!\n");
                                attendre_entree();
                            }
                        }
                    }
                }
                if(niveau != 0) attendre_entree();
                break;
            }

            case 3: {
                effacer_ecran();
                printf("\n=== EXERCICES PAR CATEGORIE ===\n");
                printf("1. Variables\n");
                printf("2. Boucles et conditions\n");
                printf("3. Fonctions\n");
                printf("4. Pointeurs\n");
                printf("5. Structures\n");
                printf("6. Recursivite\n");
                printf("7. Tri\n");
                printf("8. Matrices\n");
                printf("9. Fichiers\n");
                printf("0. Retour\n");
                printf("Choix : ");

                int cat_choice;
                scanf("%d", &cat_choice);
                getchar();

                if(cat_choice >= 1 && cat_choice <= 9) {
                    Categorie categorie = cat_choice - 1;
                    char* noms_categories[] = {
                        "Variables", "Boucles", "Fonctions", "Pointeurs",
                        "Structures", "Recursivite", "Tri", "Matrices", "Fichiers"
                    };

                    printf("\nExercices de categorie '%s' :\n", noms_categories[categorie]);
                    int count = 0;

                    for(int i = 0; i < nombre_exercices; i++) {
                        if(banque_exercices[i].categorie == categorie) {
                            int reussi = 0;
                            for(int j = 0; j < etudiant_actuel.nb_reussis; j++) {
                                if(etudiant_actuel.exercices_reussis[j] == banque_exercices[i].id) {
                                    reussi = 1;
                                    break;
                                }
                            }

                            printf("%2d. ", banque_exercices[i].id);
                            if(reussi)
                                printf("[X] ");
                            else
                                printf("[ ] ");

                            printf("%s (Niv.%d, %d pts)\n",
                                   banque_exercices[i].titre,
                                   banque_exercices[i].niveau,
                                   banque_exercices[i].points);
                            count++;
                        }
                    }

                    if(count == 0) {
                        printf("Aucun exercice dans cette categorie.\n");
                        attendre_entree();
                    } else {
                        printf("\nChoisissez un exercice (0 pour retour) : ");
                        int ex_id;
                        scanf("%d", &ex_id);
                        getchar();

                        if(ex_id > 0) {
                            Exercice *ex = trouver_exercice(ex_id);
                            if(ex && ex->categorie == categorie) {
                                afficher_exercice_detail(ex);
                            } else {
                                printf("Exercice invalide!\n");
                                attendre_entree();
                            }
                        }
                    }
                }
                break;
            }

            case 4: {
                effacer_ecran();
                printf("\n=== EXERCICES NON REUSSIS ===\n");
                int count = 0;

                for(int i = 0; i < nombre_exercices; i++) {
                    int reussi = 0;
                    for(int j = 0; j < etudiant_actuel.nb_reussis; j++) {
                        if(etudiant_actuel.exercices_reussis[j] == banque_exercices[i].id) {
                            reussi = 1;
                            break;
                        }
                    }

                    if(!reussi) {
                        printf("%2d. %s (Niv.%d, %d pts)\n",
                               banque_exercices[i].id,
                               banque_exercices[i].titre,
                               banque_exercices[i].niveau,
                               banque_exercices[i].points);
                        count++;
                    }
                }

                if(count == 0) {
                    printf("\nBravo! Vous avez reussi tous les exercices!\n");
                } else {
                    printf("\nTotal: %d exercices non reussis\n", count);
                    printf("Choisissez un exercice (0 pour retour) : ");
                    int ex_id;
                    scanf("%d", &ex_id);
                    getchar();

                    if(ex_id > 0) {
                        Exercice *ex = trouver_exercice(ex_id);
                        if(ex) {
                            afficher_exercice_detail(ex);
                        } else {
                            printf("Exercice non trouve!\n");
                            attendre_entree();
                        }
                    }
                }

                if(count > 0) attendre_entree();
                break;
            }

            case 5: {
                afficher_statistiques();
                break;
            }
        }
    } while(choix != 6);
}

// ============ AFFICHER STATISTIQUES ============
void afficher_statistiques() {
    effacer_ecran();
    printf("\n=== STATISTIQUES ===\n");

    // Statistiques par niveau
    printf("\nPar niveau :\n");
    for(int niveau = 1; niveau <= 3; niveau++) {
        int total = 0, reussis = 0;
        for(int i = 0; i < nombre_exercices; i++) {
            if(banque_exercices[i].niveau == niveau) {
                total++;
                for(int j = 0; j < etudiant_actuel.nb_reussis; j++) {
                    if(etudiant_actuel.exercices_reussis[j] == banque_exercices[i].id) {
                        reussis++;
                        break;
                    }
                }
            }
        }
        if(total > 0) {
            float pourcentage = (float)reussis / total * 100;
            printf("  Niveau %d: %d/%d (%.1f%%)\n", niveau, reussis, total, pourcentage);
        }
    }

    // Statistiques par catégorie
    printf("\nPar categorie :\n");
    char* noms_categories[] = {
        "Variables", "Boucles", "Fonctions", "Pointeurs",
        "Structures", "Recursivite", "Tri", "Matrices", "Fichiers"
    };

    for(int cat = 0; cat < 9; cat++) {
        int total = 0, reussis = 0;
        for(int i = 0; i < nombre_exercices; i++) {
            if(banque_exercices[i].categorie == cat) {
                total++;
                for(int j = 0; j < etudiant_actuel.nb_reussis; j++) {
                    if(etudiant_actuel.exercices_reussis[j] == banque_exercices[i].id) {
                        reussis++;
                        break;
                    }
                }
            }
        }
        if(total > 0) {
            float pourcentage = (float)reussis / total * 100;
            printf("  %-15s: %d/%d (%.1f%%)\n", noms_categories[cat], reussis, total, pourcentage);
        }
    }

    attendre_entree();
}

// ============ AFFICHAGE EXERCICE DETAILLE ============
void afficher_exercice_detail(Exercice *ex) {
    int sous_choix;

    do {
        effacer_ecran();
        printf("\n========================================\n");
        printf("EXERCICE %d: %s\n", ex->id, ex->titre);

        // Afficher la categorie
        printf("Categorie: ");
        switch(ex->categorie) {
            case VARIABLES: printf("Variables"); break;
            case BOUCLES: printf("Boucles et conditions"); break;
            case FONCTIONS: printf("Fonctions"); break;
            case POINTEURS: printf("Pointeurs"); break;
            case STRUCTURES: printf("Structures"); break;
            case RECURSIVITE: printf("Recursivite"); break;
            case TRI: printf("Tri"); break;
            case MATRICES: printf("Matrices"); break;
            case FICHIERS: printf("Fichiers"); break;
            default: printf("Autre");
        }

        printf(" | Niveau: %d | Points: %d\n", ex->niveau, ex->points);
        printf("========================================\n\n");

        printf("ENONCE :\n%s\n\n", ex->enonce);

        printf("CONSEIL :\n%s\n\n", ex->explication);

        printf("Que voulez-vous faire ?\n");
        printf("1. Voir la solution\n");
        printf("2. Essayer de resoudre (mode pratique avec correction)\n");
        printf("3. Marquer comme reussi\n");
        printf("4. Retour aux exercices\n");
        printf("Choix : ");

        scanf("%d", &sous_choix);
        getchar();

        switch(sous_choix) {
            case 1:
                effacer_ecran();
                printf("\n=== SOLUTION ===\n");
                printf("%s\n\n", ex->solution);

                char reponse;
                printf("Avez-vous compris la solution ? (o/n) : ");
                scanf("%c", &reponse);
                getchar();

                if(reponse == 'o' || reponse == 'O') {
                    marquer_exercice_reussi(ex->id, ex->points);
                }
                attendre_entree();
                break;

            case 2:
                mode_pratique(ex);
                break;

            case 3:
                marquer_exercice_reussi(ex->id, ex->points);
                break;

            case 4:
                return;
        }
    } while(sous_choix != 4);
}

// ============ MODE PRATIQUE AVEC CORRECTION ============
void mode_pratique(Exercice *ex) {
    effacer_ecran();
    printf("\n=== MODE PRATIQUE AVEC CORRECTION ===\n");
    printf("Exercice: %s\n\n", ex->titre);
    printf("Instructions:\n");
    printf("- Ecrivez votre code pour resoudre l'exercice\n");
    printf("- Le code doit etre complet (avec main())\n");
    printf("- Pour terminer, ecrivez 'FIN' sur une ligne seule\n\n");

    printf("Votre code (terminez par 'FIN' sur une ligne) :\n");
    printf("------------------------------------------------\n");

    char code_utilisateur[5000] = "";
    char ligne[200];

    while(1) {
        printf("> ");
        if(fgets(ligne, sizeof(ligne), stdin) == NULL) break;

        // Supprimer le \n
        ligne[strcspn(ligne, "\n")] = 0;

        if(strcmp(ligne, "FIN") == 0 || strcmp(ligne, "fin") == 0) {
            break;
        }

        strcat(code_utilisateur, ligne);
        strcat(code_utilisateur, "\n");
    }

    printf("\n=== VOTRE CODE ===\n");
    printf("%s\n", code_utilisateur);

    // Evaluation automatique
    printf("\n=== EVALUATION AUTOMATIQUE ===\n");
    int score = tester_code_simple(code_utilisateur, ex->solution);

    printf("Score de conformite: %d/100\n", score);

    if(score >= 70) {
        printf("Niveau: BON - Votre code semble correct!\n");
    } else if(score >= 40) {
        printf("Niveau: MOYEN - Il manque des elements importants\n");
    } else {
        printf("Niveau: INSUFFISANT - Revoyez les bases\n");
    }

    printf("\n=== ANALYSE ===\n");

    // Analyse des elements trouves
    if(strstr(code_utilisateur, "#include") == NULL) {
        printf("- ATTENTION: Il manque #include <stdio.h>\n");
    } else {
        printf("- OK: Les includes sont presents\n");
    }

    if(strstr(code_utilisateur, "main") == NULL) {
        printf("- ERREUR: Il manque la fonction main()\n");
    } else {
        printf("- OK: La fonction main() est presente\n");
    }

    if(strstr(code_utilisateur, "printf") == NULL) {
        printf("- ATTENTION: Vous n'affichez rien a l'ecran\n");
    } else {
        printf("- OK: Vous utilisez printf() pour afficher\n");
    }

    if(strstr(code_utilisateur, "return") == NULL) {
        printf("- ATTENTION: Il manque return 0; dans main()\n");
    } else {
        printf("- OK: Vous retournez une valeur\n");
    }

    printf("\nQue voulez-vous faire maintenant ?\n");
    printf("1. Voir la solution officielle pour comparer\n");
    printf("2. Marquer cet exercice comme reussi\n");
    printf("3. Reessayer\n");
    printf("4. Retour\n");
    printf("Choix : ");

    int choix_apres;
    scanf("%d", &choix_apres);
    getchar();

    switch(choix_apres) {
        case 1:
            printf("\n=== SOLUTION OFFICIELLE ===\n");
            printf("%s\n", ex->solution);

            printf("\nComparaison terminee. Voulez-vous marquer comme reussi ? (o/n) : ");
            char evaluation;
            scanf("%c", &evaluation);
            getchar();

            if(evaluation == 'o' || evaluation == 'O') {
                marquer_exercice_reussi(ex->id, ex->points);
            }
            break;

        case 2:
            marquer_exercice_reussi(ex->id, ex->points);
            break;

        case 3:
            mode_pratique(ex);
            break;
    }
}

// ============ MARQUER EXERCICE REUSSI ============
void marquer_exercice_reussi(int id_exercice, int points) {
    // Verifier si deja reussi
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        if(etudiant_actuel.exercices_reussis[i] == id_exercice) {
            printf("\nVous avez deja reussi cet exercice!\n");
            attendre_entree();
            return;
        }
    }

    // Ajouter aux exercices reussis
    etudiant_actuel.exercices_reussis[etudiant_actuel.nb_reussis] = id_exercice;
    etudiant_actuel.nb_reussis++;
    etudiant_actuel.score_total += points;

    printf("\n>>> FELICITATIONS! <<<\n");
    printf("Vous avez reussi l'exercice et gagne %d points!\n", points);
    printf("Nouveau score total: %d points\n", etudiant_actuel.score_total);

    // Verifier les badges
    verifier_badges();

    attendre_entree();
}

// ============ VERIFIER BADGES ============
void verifier_badges() {
    int badges_variables = 0;
    int badges_fonctions = 0;
    int badges_pointeurs = 0;
    int badges_structures = 0;
    int badges_tri = 0;
    int badges_niveau1 = 0;
    int badges_niveau2 = 0;
    int badges_niveau3 = 0;

    // Compter les exercices par categorie/niveau
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        Exercice *ex = trouver_exercice(etudiant_actuel.exercices_reussis[i]);
        if(ex) {
            if(ex->categorie == VARIABLES) badges_variables++;
            if(ex->categorie == FONCTIONS) badges_fonctions++;
            if(ex->categorie == POINTEURS) badges_pointeurs++;
            if(ex->categorie == STRUCTURES) badges_structures++;
            if(ex->categorie == TRI) badges_tri++;
            if(ex->niveau == 1) badges_niveau1++;
            if(ex->niveau == 2) badges_niveau2++;
            if(ex->niveau == 3) badges_niveau3++;
        }
    }

    // Badge "Premier pas" (1 exercice)
    if(etudiant_actuel.nb_reussis >= 1 && liste_badges[0].obtenu == 0) {
        liste_badges[0].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[0].nom);
        printf("    %s\n", liste_badges[0].description);
    }

    // Badge "Apprenti C" (5 exercices)
    if(etudiant_actuel.nb_reussis >= 5 && liste_badges[1].obtenu == 0) {
        liste_badges[1].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[1].nom);
        printf("    %s\n", liste_badges[1].description);
    }

    // Badge "Maître des bases" (tous les exercices niveau 1)
    if(badges_niveau1 >= 3 && liste_badges[2].obtenu == 0) {
        liste_badges[2].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[2].nom);
        printf("    %s\n", liste_badges[2].description);
    }

    // Badge "Pointeur Pro" (2 exercices pointeurs)
    if(badges_pointeurs >= 2 && liste_badges[3].obtenu == 0) {
        liste_badges[3].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[3].nom);
        printf("    %s\n", liste_badges[3].description);
    }

    // Badge "Récursif Confirmé" (exercice 11 réussi)
    int recursif_reussi = 0;
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        if(etudiant_actuel.exercices_reussis[i] == 11) {
            recursif_reussi = 1;
            break;
        }
    }
    if(recursif_reussi && liste_badges[4].obtenu == 0) {
        liste_badges[4].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[4].nom);
        printf("    %s\n", liste_badges[4].description);
    }

    // Badge "Expert C" (100 points)
    if(etudiant_actuel.score_total >= 100 && liste_badges[5].obtenu == 0) {
        liste_badges[5].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[5].nom);
        printf("    %s\n", liste_badges[5].description);
    }

    // Badge "Maitre des fonctions" (3 exercices fonctions)
    if(badges_fonctions >= 3 && liste_badges[6].obtenu == 0) {
        liste_badges[6].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[6].nom);
        printf("    %s\n", liste_badges[6].description);
    }

    // Badge "Roi des structures" (2 exercices structures)
    if(badges_structures >= 2 && liste_badges[7].obtenu == 0) {
        liste_badges[7].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[7].nom);
        printf("    %s\n", liste_badges[7].description);
    }

    // Badge "Gourou des tris" (2 exercices tri)
    if(badges_tri >= 2 && liste_badges[8].obtenu == 0) {
        liste_badges[8].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[8].nom);
        printf("    %s\n", liste_badges[8].description);
    }

    // Badge "Légende C" (tous les exercices)
    if(etudiant_actuel.nb_reussis >= nombre_exercices && liste_badges[9].obtenu == 0) {
        liste_badges[9].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[9].nom);
        printf("    %s\n", liste_badges[9].description);
    }
}

// ============ MENU PROGRESSION ============
void menu_progression() {
    effacer_ecran();
    printf("\n========== MA PROGRESSION ==========\n");
    printf("Nom: %s\n", etudiant_actuel.nom);
    printf("Score total: %d points\n", etudiant_actuel.score_total);
    printf("Exercices reussis: %d/%d\n", etudiant_actuel.nb_reussis, nombre_exercices);
    printf("Lecons completees: %d/%d\n", etudiant_actuel.nb_lecons_completees, nombre_lecons);

    // Calculer le pourcentage
    if(nombre_exercices > 0) {
        float pourcentage = (float)etudiant_actuel.nb_reussis / nombre_exercices * 100;
        printf("Progression: %.1f%%\n", pourcentage);

        // Barre de progression
        printf("[");
        int largeur = 50;
        int rempli = (int)(pourcentage / 100 * largeur);
        for(int i = 0; i < largeur; i++) {
            if(i < rempli) printf("#");
            else printf(".");
        }
        printf("]\n");
    }

    printf("\n--- Badges obtenus ---\n");
    int nb_badges_obtenus = 0;
    for(int i = 0; i < nombre_badges; i++) {
        if(liste_badges[i].obtenu) {
            printf("✓ %s: %s\n", liste_badges[i].nom, liste_badges[i].description);
            nb_badges_obtenus++;
        }
    }

    if(nb_badges_obtenus == 0) {
        printf("Aucun badge obtenu pour le moment.\n");
        printf("Completez des exercices pour gagner des badges!\n");
    } else {
        printf("\nTotal badges: %d/%d\n", nb_badges_obtenus, nombre_badges);
    }

    // Afficher les exercices reussis
    if(etudiant_actuel.nb_reussis > 0) {
        printf("\n--- Exercices reussis ---\n");
        for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
            Exercice *ex = trouver_exercice(etudiant_actuel.exercices_reussis[i]);
            if(ex) {
                printf("- %s (%d pts, Niv.%d)\n", ex->titre, ex->points, ex->niveau);
            }
        }
    }

    attendre_entree();
}

// ============ SAUVEGARDE PROGRESSION ============
void sauvegarder_progression(const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "w");
    if(fichier == NULL) {
        return;
    }

    fprintf(fichier, "%s\n", etudiant_actuel.nom);
    fprintf(fichier, "%d\n", etudiant_actuel.score_total);
    fprintf(fichier, "%d\n", etudiant_actuel.nb_reussis);

    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        fprintf(fichier, "%d ", etudiant_actuel.exercices_reussis[i]);
    }
    fprintf(fichier, "\n");

    fprintf(fichier, "%d\n", etudiant_actuel.nb_lecons_completees);
    for(int i = 0; i < etudiant_actuel.nb_lecons_completees; i++) {
        fprintf(fichier, "%d ", etudiant_actuel.lecons_completees[i]);
    }
    fprintf(fichier, "\n");

    // Sauvegarder les badges
    for(int i = 0; i < nombre_badges; i++) {
        fprintf(fichier, "%d ", liste_badges[i].obtenu);
    }
    fprintf(fichier, "\n");

    fclose(fichier);
}

// ============ CHARGER PROGRESSION ============
void charger_progression(const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if(fichier == NULL) {
        return;
    }

    // Reinitialiser
    initialiser_etudiant();

    char ligne[200];
    int ligne_num = 0;

    while(fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\n")] = 0;

        switch(ligne_num) {
            case 0: // Nom
                strcpy(etudiant_actuel.nom, ligne);
                break;
            case 1: // Score
                etudiant_actuel.score_total = atoi(ligne);
                break;
            case 2: // Nb exercices reussis
                etudiant_actuel.nb_reussis = atoi(ligne);
                break;
            case 3: { // IDs des exercices reussis
                if(etudiant_actuel.nb_reussis > 0) {
                    char *token = strtok(ligne, " ");
                    int i = 0;
                    while(token != NULL && i < etudiant_actuel.nb_reussis) {
                        etudiant_actuel.exercices_reussis[i] = atoi(token);
                        token = strtok(NULL, " ");
                        i++;
                    }
                }
                break;
            }
            case 4: // Nb lecons completees
                etudiant_actuel.nb_lecons_completees = atoi(ligne);
                break;
            case 5: { // IDs des lecons completees
                if(etudiant_actuel.nb_lecons_completees > 0) {
                    char *token = strtok(ligne, " ");
                    int i = 0;
                    while(token != NULL && i < etudiant_actuel.nb_lecons_completees) {
                        etudiant_actuel.lecons_completees[i] = atoi(token);
                        token = strtok(NULL, " ");
                        i++;
                    }
                }
                break;
            }
            case 6: { // Badges
                char *token = strtok(ligne, " ");
                int i = 0;
                while(token != NULL && i < nombre_badges) {
                    liste_badges[i].obtenu = atoi(token);
                    token = strtok(NULL, " ");
                    i++;
                }
                break;
            }
        }
        ligne_num++;
    }

    fclose(fichier);
}
// ============ ATTENDRE ENTREE ============
void attendre_entree() {
    printf("\nAppuyez sur Entree pour continuer...");
    getchar();
}
