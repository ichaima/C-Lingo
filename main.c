#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "exercices.h"

// ============ DÉCLARATIONS ============
void afficher_menu_principal();
void menu_parcours();
void menu_exercices();
void menu_progression();
void afficher_lecon(Lecon *lecon);
void afficher_exercice(Exercice *ex);
void marquer_exercice_reussi(int id_exercice, int points);
void verifier_badges();
void sauvegarder_progression();
void charger_progression();
void attendre_entree();
void effacer_ecran();

// ============ FONCTION POUR EFFACER L'ÉCRAN ============
void effacer_ecran() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// ============ MAIN ============
int main() {
    effacer_ecran();
    printf("========================================\n");
    printf("      BIENVENUE DANS C-LINGO!\n");
    printf("  La plateforme pour apprendre le C\n");
    printf("========================================\n\n");

    // Charger la progression AVANT de demander le nom
    charger_progression();

    // Si pas de nom chargé, demander le nom
    if(strlen(etudiant_actuel.nom) == 0) {
        printf("Entrez votre nom : ");
        scanf("%s", etudiant_actuel.nom);
        getchar();
        printf("\nBonjour %s! Pret a apprendre le langage C ?\n\n", etudiant_actuel.nom);
    } else {
        printf("Bon retour %s!\n", etudiant_actuel.nom);
        printf("Votre progression a ete chargee.\n\n");
    }

    attendre_entree();

    int choix;
    do {
        effacer_ecran();
        afficher_menu_principal();
        scanf("%d", &choix);
        getchar();

        switch(choix) {
            case 1:
                menu_parcours();
                break;
            case 2:
                menu_exercices();
                break;
            case 3:
                menu_progression();
                break;
            case 4:
                printf("\nMerci d'avoir utilise C-Lingo!\n");
                printf("A bientot %s!\n", etudiant_actuel.nom);
                sauvegarder_progression();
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
        printf("\n========== PARCOURS ==========\n");
        printf("Lecons disponibles :\n");
        for(int i = 0; i < nombre_lecons; i++) {
            printf("%d. %s\n", parcours_lecons[i].id, parcours_lecons[i].titre);
        }
        printf("0. Retour au menu principal\n");
        printf("==============================\n");
        printf("Choisissez une lecon : ");

        scanf("%d", &choix);
        getchar();

        if(choix > 0 && choix <= nombre_lecons) {
            Lecon *lecon = trouver_lecon(choix);
            if(lecon) {
                afficher_lecon(lecon);

                // Marquer comme completee
                int deja_complete = 0;
                for(int i = 0; i < etudiant_actuel.nb_lecons_completees; i++) {
                    if(etudiant_actuel.lecons_completees[i] == lecon->id) {
                        deja_complete = 1;
                        break;
                    }
                }

                if(!deja_complete) {
                    etudiant_actuel.lecons_completees[etudiant_actuel.nb_lecons_completees] = lecon->id;
                    etudiant_actuel.nb_lecons_completees++;
                    printf("\n>>> Lecon marquee comme completee!\n");
                }

                attendre_entree();
            }
        } else if(choix != 0) {
            printf("Lecon non valide!\n");
            attendre_entree();
        }
    } while(choix != 0);
}

// ============ AFFICHAGE LEÇON ============
void afficher_lecon(Lecon *lecon) {
    effacer_ecran();
    printf("\n========================================\n");
    printf("LECON %d: %s\n", lecon->id, lecon->titre);
    printf("========================================\n\n");

    printf("%s\n\n", lecon->contenu);

    printf("Exemple de code :\n");
    printf("%s\n\n", lecon->exemple);

    if(lecon->nb_exercices_lies > 0) {
        printf("Exercices pratiques pour cette lecon :\n");
        for(int i = 0; i < lecon->nb_exercices_lies; i++) {
            if(lecon->exercices_lies[i] > 0) {
                Exercice *ex = trouver_exercice(lecon->exercices_lies[i]);
                if(ex) {
                    printf("- %s (Exercice %d)\n", ex->titre, ex->id);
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
        printf("\n========== EXERCICES ==========\n");
        printf("1. Voir tous les exercices\n");
        printf("2. Par niveau (Facile -> Difficile)\n");
        printf("3. Par categorie\n");
        printf("4. Retour au menu principal\n");
        printf("===============================\n");
        printf("Votre choix : ");

        scanf("%d", &choix);
        getchar();

        switch(choix) {
            case 1:
                effacer_ecran();
                printf("\n=== TOUS LES EXERCICES ===\n");
                for(int i = 0; i < nombre_exercices; i++) {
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
                        afficher_exercice(ex);
                    } else {
                        printf("Exercice non trouve!\n");
                        attendre_entree();
                    }
                }
                break;

            case 2:
                effacer_ecran();
                printf("\n=== PAR NIVEAU ===\n");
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
                                afficher_exercice(ex);
                            } else {
                                printf("Exercice invalide!\n");
                                attendre_entree();
                            }
                        }
                    }
                }
                if(niveau != 0) attendre_entree();
                break;

            case 3:
                effacer_ecran();
                printf("\n=== PAR CATEGORIE ===\n");
                printf("1. Variables\n");
                printf("2. Boucles et conditions\n");
                printf("3. Fonctions\n");
                printf("4. Pointeurs\n");
                printf("5. Structures\n");
                printf("6. Recursivite\n");
                printf("7. Tri\n");
                printf("8. Fichiers\n");
                printf("0. Retour\n");
                printf("Choix : ");
                int cat_choice;
                scanf("%d", &cat_choice);
                getchar();

                if(cat_choice >= 1 && cat_choice <= 8) {
                    Categorie categorie = cat_choice - 1; // Adjust for enum
                    char* noms_categories[] = {
                        "Variables", "Boucles", "Fonctions", "Pointeurs",
                        "Structures", "Recursivite", "Tri", "Fichiers"
                    };

                    printf("\nExercices de categorie '%s' :\n", noms_categories[categorie]);
                    int count = 0;
                    for(int i = 0; i < nombre_exercices; i++) {
                        if(banque_exercices[i].categorie == categorie) {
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
                    }
                }
                if(cat_choice != 0) attendre_entree();
                break;
        }
    } while(choix != 4);
}

// ============ AFFICHAGE EXERCICE ============
void afficher_exercice(Exercice *ex) {
    int sous_choix;

    do {
        effacer_ecran();
        printf("\n========================================\n");
        printf("EXERCICE %d: %s\n", ex->id, ex->titre);
        printf("Categorie: ");

        // Afficher la catégorie
        switch(ex->categorie) {
            case VARIABLES: printf("Variables"); break;
            case BOUCLES: printf("Boucles"); break;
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

        printf("EXPLICATION :\n%s\n\n", ex->explication);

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

                printf("Avez-vous compris la solution ? (o/n) : ");
                char reponse;
                scanf("%c", &reponse);
                getchar();

                if(reponse == 'o' || reponse == 'O') {
                    marquer_exercice_reussi(ex->id, ex->points);
                }
                attendre_entree();
                break;

            case 2:
                printf("\n=== MODE PRATIQUE ===\n");
                printf("Ecrire votre code ici :\n");
                printf("(Entrez votre code ligne par ligne, 'FIN' pour terminer)\n\n");

                char code_utilisateur[2000] = "";
                char ligne[200];
                printf("> ");

                while(1) {
                    fgets(ligne, sizeof(ligne), stdin);

                    if(strcmp(ligne, "FIN\n") == 0 || strcmp(ligne, "fin\n") == 0) {
                        break;
                    }

                    strcat(code_utilisateur, ligne);
                    printf("> ");
                }

                printf("\n=== VOTRE CODE ===\n");
                printf("%s\n", code_utilisateur);

                printf("\nComparaison avec la solution...\n");
                printf("(Pour une correction automatique complete, il faudrait compiler votre code)\n\n");

                printf("Pensez-vous avoir reussi ? (o/n) : ");
                char evaluation;
                scanf("%c", &evaluation);
                getchar();

                if(evaluation == 'o' || evaluation == 'O') {
                    marquer_exercice_reussi(ex->id, ex->points);
                } else {
                    printf("\nVous pouvez consulter la solution pour comparer.\n");
                    attendre_entree();
                }
                break;

            case 3:
                marquer_exercice_reussi(ex->id, ex->points);
                break;

            case 4:
                return; // Retour au menu exercices

            default:
                printf("Choix invalide!\n");
                attendre_entree();
        }
    } while(sous_choix != 4);
}

// ============ MARQUER EXERCICE RÉUSSI ============
void marquer_exercice_reussi(int id_exercice, int points) {
    // Verifier si deja reussi
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        if(etudiant_actuel.exercices_reussis[i] == id_exercice) {
            printf("Vous avez deja reussi cet exercice!\n");
            attendre_entree();
            return;
        }
    }

    // Ajouter aux exercices reussis
    etudiant_actuel.exercices_reussis[etudiant_actuel.nb_reussis] = id_exercice;
    etudiant_actuel.nb_reussis++;
    etudiant_actuel.score_total += points;

    printf("\n>>> FELICITATIONS! <<<\n");
    printf("Vous avez gagne %d points!\n", points);
    printf("Nouveau score total: %d points\n", etudiant_actuel.score_total);

    // Verifier les badges
    verifier_badges();

    attendre_entree();
}

// ============ VÉRIFIER BADGES ============
// ============ VÉRIFIER BADGES ============
void verifier_badges() {
    int badges_variables = 0;
    int badges_pointeurs = 0;
    int badges_niveau1 = 0;

    // Compter les exercices par catégorie/niveau
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        Exercice *ex = trouver_exercice(etudiant_actuel.exercices_reussis[i]);
        if(ex) {
            if(ex->categorie == VARIABLES) badges_variables++;
            if(ex->categorie == POINTEURS) badges_pointeurs++;
            if(ex->niveau == 1) badges_niveau1++;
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
    // Vous avez 3 exercices niveau 1 (ID: 1, 2, 3)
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

    // Badge "Récursif Confirmé" (exercice 9 réussi)
    int recursif_reussi = 0;
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        if(etudiant_actuel.exercices_reussis[i] == 9) {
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
    }

    printf("\n--- Badges obtenus ---\n");
    int nb_badges_obtenus = 0;
    for(int i = 0; i < nombre_badges; i++) {
        if(liste_badges[i].obtenu) {
            printf("[BADGE] %s: %s\n", liste_badges[i].nom, liste_badges[i].description);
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
                printf("- %s (%d pts)\n", ex->titre, ex->points);
            }
        }
    }

    attendre_entree();
}

// ============ SAUVEGARDE PROGRESSION ============
void sauvegarder_progression() {
    FILE *fichier = fopen("progression.txt", "w");
    if(fichier == NULL) {
        printf("Erreur: impossible de creer le fichier de sauvegarde.\n");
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

    fclose(fichier);
    printf("Progression sauvegardee dans 'progression.txt'\n");
}

// ============ CHARGER PROGRESSION ============
// ============ CHARGER PROGRESSION ============
void charger_progression() {
    FILE *fichier = fopen("progression.txt", "r");
    if(fichier == NULL) {
        // Pas de fichier, première utilisation
        return;
    }

    // Réinitialiser l'étudiant actuel
    strcpy(etudiant_actuel.nom, "");
    etudiant_actuel.score_total = 0;
    etudiant_actuel.nb_reussis = 0;
    etudiant_actuel.nb_lecons_completees = 0;
    etudiant_actuel.nb_badges = 0;

    // Lire ligne par ligne
    char ligne[100];
    int ligne_num = 0;

    while(fgets(ligne, sizeof(ligne), fichier) != NULL) {
        // Retirer le \n
        ligne[strcspn(ligne, "\n")] = 0;

        switch(ligne_num) {
            case 0: // Nom
                strcpy(etudiant_actuel.nom, ligne);
                break;
            case 1: // Score
                etudiant_actuel.score_total = atoi(ligne);
                break;
            case 2: // Nb exercices réussis
                etudiant_actuel.nb_reussis = atoi(ligne);
                break;
            case 3: // IDs des exercices réussis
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
            case 4: // Nb leçons complétées
                etudiant_actuel.nb_lecons_completees = atoi(ligne);
                break;
            case 5: // IDs des leçons complétées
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
        ligne_num++;
    }

    fclose(fichier);

    // Réinitialiser tous les badges à 0
    for(int i = 0; i < nombre_badges; i++) {
        liste_badges[i].obtenu = 0;
    }

    // Recalculer les badges basés sur la progression
    if(etudiant_actuel.nb_reussis > 0) {
        verifier_badges();
    }
}

// ============ ATTENDRE ENTREE ============
void attendre_entree() {
    printf("\nAppuyez sur Entree pour continuer...");
    getchar();
}
