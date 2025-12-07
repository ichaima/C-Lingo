#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "exercices.h"

// ============ DÉCLARATIONS ============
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

// ============ VARIABLES GLOBALES ============
Etudiant etudiant_actuel = {"", 0, {0}, 0, {{"", "", 0}}, 0, {0}, 0};

// ============ FONCTION POUR EFFACER L'ÉCRAN ============
void effacer_ecran() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// ============ INITIALISER ÉTUDIANT ============
void initialiser_etudiant() {
    strcpy(etudiant_actuel.nom, "");
    etudiant_actuel.score_total = 0;
    etudiant_actuel.nb_reussis = 0;
    etudiant_actuel.nb_lecons_completees = 0;
    etudiant_actuel.nb_badges = 0;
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

                // Créer un nom de fichier basé sur le nom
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

        for(int i = 0; i < nombre_lecons; i++) {
            int completee = 0;
            for(int j = 0; j < etudiant_actuel.nb_lecons_completees; j++) {
                if(etudiant_actuel.lecons_completees[j] == parcours_lecons[i].id) {
                    completee = 1;
                    break;
                }
            }

            if(completee)
                printf("[X] ");
            else
                printf("[ ] ");

            printf("%d. %s\n", parcours_lecons[i].id, parcours_lecons[i].titre);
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

// ============ AFFICHAGE LEÇON DÉTAILLÉE ============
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

                    if(deja_reussi)
                        printf("[REUSSI] ");
                    else
                        printf("[      ] ");

                    printf("%s (Exercice %d, %d pts)\n", ex->titre, ex->id, ex->points);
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
        printf("Exercices reussis: %d/%d\n",
               etudiant_actuel.nb_reussis, nombre_exercices);
        printf("-----------------------------------------\n");
        printf("1. Voir tous les exercices\n");
        printf("2. Par niveau (Facile -> Difficile)\n");
        printf("3. Par categorie\n");
        printf("4. Exercices non reussis\n");
        printf("5. Retour au menu principal\n");
        printf("=========================================\n");
        printf("Votre choix : ");

        scanf("%d", &choix);
        getchar();

        switch(choix) {
            case 1: {
                effacer_ecran();
                printf("\n=== TOUS LES EXERCICES ===\n\n");
                for(int i = 0; i < nombre_exercices; i++) {
                    int reussi = 0;
                    for(int j = 0; j < etudiant_actuel.nb_reussis; j++) {
                        if(etudiant_actuel.exercices_reussis[j] == banque_exercices[i].id) {
                            reussi = 1;
                            break;
                        }
                    }

                    if(reussi)
                        printf("[REUSSI] ");
                    else
                        printf("[      ] ");

                    printf("%d. %s (Niv.%d, %d pts)\n",
                           banque_exercices[i].id,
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

                            if(reussi)
                                printf("[REUSSI] ");
                            else
                                printf("[      ] ");

                            printf("%d. %s (%d pts)\n",
                                   banque_exercices[i].id,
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
                char* noms_categories[] = {
                    "Variables", "Boucles", "Fonctions", "Pointeurs",
                    "Structures", "Recursivite", "Tri", "Fichiers"
                };

                for(int i = 0; i < 8; i++) {
                    printf("%d. %s\n", i+1, noms_categories[i]);
                }
                printf("0. Retour\n");
                printf("Choix : ");

                int cat_choice;
                scanf("%d", &cat_choice);
                getchar();

                if(cat_choice >= 1 && cat_choice <= 8) {
                    Categorie categorie = cat_choice - 1;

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

                            if(reussi)
                                printf("[REUSSI] ");
                            else
                                printf("[      ] ");

                            printf("%d. %s (Niv.%d, %d pts)\n",
                                   banque_exercices[i].id,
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
                        printf("%d. %s (Niv.%d, %d pts)\n",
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
                    printf("\nChoisissez un exercice (0 pour retour) : ");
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
        }
    } while(choix != 5);
}

// ============ AFFICHAGE EXERCICE DÉTAILLÉ ============
void afficher_exercice_detail(Exercice *ex) {
    int sous_choix;

    do {
        effacer_ecran();
        printf("\n========================================\n");
        printf("EXERCICE %d: %s\n", ex->id, ex->titre);
        printf("Categorie: ");

        // Afficher la catégorie
        switch(ex->categorie) {
            case VARIABLES: printf("Variables"); break;
            case BOUCLES: printf("Boucles et conditions"); break;
            case FONCTIONS: printf("Fonctions"); break;
            case POINTEURS: printf("Pointeurs"); break;
            case STRUCTURES: printf("Structures"); break;
            case RECURSIVITE: printf("Recursivite"); break;
            case TRI: printf("Tri"); break;
            case FICHIERS: printf("Fichiers"); break;
            default: printf("Autre");
        }

        printf(" | Niveau: %d | Points: %d\n", ex->niveau, ex->points);
        printf("========================================\n\n");

        printf("ENONCE :\n%s\n\n", ex->enonce);

        printf("CONSEIL :\n%s\n\n", ex->explication);

        printf("Que voulez-vous faire ?\n");
        printf("1. Voir la solution\n");
        printf("2. Essayer de resoudre (mode pratique)\n");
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

// ============ MODE PRATIQUE ============
void mode_pratique(Exercice *ex) {
    effacer_ecran();
    printf("\n=== MODE PRATIQUE ===\n");
    printf("Exercice: %s\n\n", ex->titre);
    printf("Instructions:\n");
    printf("1. Ecrivez votre code pour resoudre l'exercice\n");
    printf("2. Le code doit etre complet avec main()\n");
    printf("3. Pour terminer, ecrivez 'FIN' sur une ligne\n\n");

    printf("Votre code (terminez par 'FIN' sur une ligne separee) :\n");
    printf("--------------------------------------------------------\n");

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

    printf("\n=== CODE SOUMIS ===\n");
    printf("%s\n", code_utilisateur);

    printf("\nQue voulez-vous faire ?\n");
    printf("1. Tester mon code (compilation)\n");
    printf("2. Comparer avec la solution\n");
    printf("3. Abandonner et voir la solution\n");
    printf("Choix : ");

    int choix_test;
    scanf("%d", &choix_test);
    getchar();

    switch(choix_test) {
        case 1:
            printf("\nFonctionnalite de compilation en cours de developpement...\n");
            printf("Pour l'instant, vous pouvez copier votre code dans un fichier .c\n");
            printf("et le compiler avec gcc.\n");
            attendre_entree();
            break;

        case 2:
            printf("\n=== COMPARAISON AVEC LA SOLUTION ===\n");
            printf("\nVotre code :\n");
            printf("------------\n%s\n", code_utilisateur);

            printf("\nSolution proposee :\n");
            printf("-------------------\n%s\n", ex->solution);

            printf("\nAnalysez les differences.\n");

            char evaluation;
            printf("\nPensez-vous que votre solution est correcte ? (o/n) : ");
            scanf("%c", &evaluation);
            getchar();

            if(evaluation == 'o' || evaluation == 'O') {
                marquer_exercice_reussi(ex->id, ex->points);
            } else {
                printf("\nContinuez a travailler ! La pratique rend parfait.\n");
                attendre_entree();
            }
            break;

        case 3:
            printf("\n=== SOLUTION OFFICIELLE ===\n");
            printf("%s\n", ex->solution);

            printf("\nPrenez le tempo d'etudier cette solution.\n");
            printf("Voulez-vous marquer cet exercice comme compris ? (o/n) : ");
            scanf("%c", &evaluation);
            getchar();

            if(evaluation == 'o' || evaluation == 'O') {
                marquer_exercice_reussi(ex->id, ex->points);
            }
            break;
    }
}

// ============ MARQUER EXERCICE RÉUSSI ============
void marquer_exercice_reussi(int id_exercice, int points) {
    // Vérifier si déjà réussi
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        if(etudiant_actuel.exercices_reussis[i] == id_exercice) {
            printf("\nVous avez deja reussi cet exercice!\n");
            attendre_entree();
            return;
        }
    }

    // Ajouter aux exercices réussis
    etudiant_actuel.exercices_reussis[etudiant_actuel.nb_reussis] = id_exercice;
    etudiant_actuel.nb_reussis++;
    etudiant_actuel.score_total += points;

    printf("\n>>> FELICITATIONS! <<<\n");
    printf("Vous avez reussi l'exercice et gagne %d points!\n", points);
    printf("Nouveau score total: %d points\n", etudiant_actuel.score_total);

    // Vérifier les badges
    verifier_badges();

    attendre_entree();
}

// ============ VÉRIFIER BADGES ============
void verifier_badges() {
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
    int nb_niveau1 = 0;
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        Exercice *ex = trouver_exercice(etudiant_actuel.exercices_reussis[i]);
        if(ex && ex->niveau == 1) {
            nb_niveau1++;
        }
    }

    if(nb_niveau1 >= 3 && liste_badges[2].obtenu == 0) { // 3 exercices niveau 1
        liste_badges[2].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[2].nom);
        printf("    %s\n", liste_badges[2].description);
    }

    // Badge "Pointeur Pro" (exercice 7 réussi)
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        if(etudiant_actuel.exercices_reussis[i] == 7 && liste_badges[3].obtenu == 0) {
            liste_badges[3].obtenu = 1;
            printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[3].nom);
            printf("    %s\n", liste_badges[3].description);
            break;
        }
    }

    // Badge "Récursif Confirmé" (exercice 9 réussi)
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        if(etudiant_actuel.exercices_reussis[i] == 9 && liste_badges[4].obtenu == 0) {
            liste_badges[4].obtenu = 1;
            printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[4].nom);
            printf("    %s\n", liste_badges[4].description);
            break;
        }
    }

    // Badge "Expert C" (100 points)
    if(etudiant_actuel.score_total >= 100 && liste_badges[5].obtenu == 0) {
        liste_badges[5].obtenu = 1;
        printf("\n>>> NOUVEAU BADGE : %s\n", liste_badges[5].nom);
        printf("    %s\n", liste_badges[5].description);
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

    // Calculer et afficher la barre de progression
    if(nombre_exercices > 0) {
        float pourcentage = (float)etudiant_actuel.nb_reussis / nombre_exercices * 100;
        printf("\nProgression globale: %.1f%%\n", pourcentage);

        // Barre de progression
        printf("[");
        int bar_length = 50;
        int filled = (int)(pourcentage / 100 * bar_length);
        for(int i = 0; i < bar_length; i++) {
            if(i < filled) printf("#");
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

    // Statistiques par niveau
    printf("\n--- Statistiques par niveau ---\n");
    for(int niveau = 1; niveau <= 3; niveau++) {
        int total_niveau = 0;
        int reussi_niveau = 0;

        for(int i = 0; i < nombre_exercices; i++) {
            if(banque_exercices[i].niveau == niveau) {
                total_niveau++;
                for(int j = 0; j < etudiant_actuel.nb_reussis; j++) {
                    if(etudiant_actuel.exercices_reussis[j] == banque_exercices[i].id) {
                        reussi_niveau++;
                        break;
                    }
                }
            }
        }

        if(total_niveau > 0) {
            printf("Niveau %d: %d/%d (%.0f%%)\n",
                   niveau, reussi_niveau, total_niveau,
                   (float)reussi_niveau / total_niveau * 100);
        }
    }

    attendre_entree();
}

// ============ SAUVEGARDE PROGRESSION ============
void sauvegarder_progression(const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "w");
    if(fichier == NULL) {
        return; // Pas d'erreur affichée pour éviter de perturber l'utilisateur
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

    fclose(fichier);
}

// ============ CHARGER PROGRESSION ============
void charger_progression(const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if(fichier == NULL) {
        return; // Pas de fichier existant
    }

    // Lire les données
    char ligne[100];

    // Nom
    if(fgets(ligne, sizeof(ligne), fichier) != NULL) {
        ligne[strcspn(ligne, "\n")] = 0;
        strcpy(etudiant_actuel.nom, ligne);
    }

    // Score
    if(fgets(ligne, sizeof(ligne), fichier) != NULL) {
        etudiant_actuel.score_total = atoi(ligne);
    }

    // Nb exercices réussis
    if(fgets(ligne, sizeof(ligne), fichier) != NULL) {
        etudiant_actuel.nb_reussis = atoi(ligne);
    }

    // IDs des exercices réussis
    if(fgets(ligne, sizeof(ligne), fichier) != NULL && etudiant_actuel.nb_reussis > 0) {
        ligne[strcspn(ligne, "\n")] = 0;
        char *token = strtok(ligne, " ");
        int i = 0;
        while(token != NULL && i < etudiant_actuel.nb_reussis) {
            etudiant_actuel.exercices_reussis[i] = atoi(token);
            token = strtok(NULL, " ");
            i++;
        }
    }

    // Nb leçons complétées
    if(fgets(ligne, sizeof(ligne), fichier) != NULL) {
        etudiant_actuel.nb_lecons_completees = atoi(ligne);
    }

    // IDs des leçons complétées
    if(fgets(ligne, sizeof(ligne), fichier) != NULL && etudiant_actuel.nb_lecons_completees > 0) {
        ligne[strcspn(ligne, "\n")] = 0;
        char *token = strtok(ligne, " ");
        int i = 0;
        while(token != NULL && i < etudiant_actuel.nb_lecons_completees) {
            etudiant_actuel.lecons_completees[i] = atoi(token);
            token = strtok(NULL, " ");
            i++;
        }
    }

    fclose(fichier);

    // Recalculer les badges
    for(int i = 0; i < nombre_badges; i++) {
        liste_badges[i].obtenu = 0;
    }
    verifier_badges();
}

// ============ ATTENDRE ENTREE ============
void attendre_entree() {
    printf("\nAppuyez sur Entree pour continuer...");
    getchar();
}
