#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "exercices.h"

// Déclaration des fonctions
void afficher_exercice(Exercice ex);
void lister_exercices();
Exercice* trouver_exercice(int id);
void marquer_exercice_reussi(int id_exercice, int points);
void attendre_entree();
void filtrer_par_categorie(Categorie cat);
void filtrer_par_niveau(int niveau);
void afficher_statistiques();  // NOUVELLE FONCTION

// Fonction pour attendre Entrée proprement
void attendre_entree() {
    printf("\nAppuyez sur Entree pour continuer...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Vider le buffer
    getchar(); // Attendre la nouvelle Entrée
}

// Fonction pour afficher le menu
void afficher_menu() {
    printf("\n");
    printf("==========================================\n");
    printf("            C-LINGO v2.0\n");
    printf("==========================================\n");
    printf("1. Voir tous les exercices\n");
    printf("2. Filtrer par categorie\n");
    printf("3. Filtrer par niveau de difficulte\n");
    printf("4. Choisir un exercice\n");
    printf("5. Voir ma progression\n");
    printf("6. Voir les statistiques\n");  // NOUVEAU
    printf("7. Quitter\n");  // CHANGÉ DE 6 À 7
    printf("==========================================\n");
    printf("Votre choix : ");
}

// Fonction principale
int main() {
    int choix;

    printf("Bienvenue dans C-Lingo !\n");
    printf("Entrez votre nom : ");
    scanf("%s", etudiant_actuel.nom);

    // Vider le buffer après scanf
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    printf("\nBonjour %s ! Pret a apprendre le C ?\n\n", etudiant_actuel.nom);

    do {
        afficher_menu();

        // Lire le choix avec vérification
        if (scanf("%d", &choix) != 1) {
            printf("Entree invalide !\n");
            while ((c = getchar()) != '\n' && c != EOF); // Vider buffer
            continue;
        }
        while ((c = getchar()) != '\n' && c != EOF); // Vider buffer

        switch(choix) {
            case 1:
                printf("\n>>> TOUS LES EXERCICES (%d disponibles)\n", nombre_exercices);
                lister_exercices();
                attendre_entree();
                break;

            case 2: {
                printf("\n>>> FILTRER PAR CATEGORIE\n");
                printf("1. Pointeurs\n");
                printf("2. Structures\n");
                printf("3. Recursivite\n");
                printf("4. Fichiers\n");
                printf("5. Matrices\n");
                printf("6. Tri\n");
                printf("Choix : ");

                int choix_cat;
                if (scanf("%d", &choix_cat) != 1) {
                    printf("Entree invalide !\n");
                    while ((c = getchar()) != '\n' && c != EOF);
                    attendre_entree();
                    break;
                }
                while ((c = getchar()) != '\n' && c != EOF);

                Categorie cat;
                switch(choix_cat) {
                    case 1: cat = POINTEURS; break;
                    case 2: cat = STRUCTURES; break;
                    case 3: cat = RECURSIVITE; break;
                    case 4: cat = FICHIERS; break;
                    case 5: cat = MATRICES; break;
                    case 6: cat = TRI; break;
                    default:
                        printf("Categorie invalide !\n");
                        attendre_entree();
                        break;
                }

                filtrer_par_categorie(cat);
                attendre_entree();
                break;
            }

            case 3: {
                printf("\n>>> FILTRER PAR NIVEAU\n");
                printf("1. Facile (*)\n");
                printf("2. Moyen (**)\n");
                printf("3. Difficile (***)\n");
                printf("Choix : ");

                int choix_niv;
                if (scanf("%d", &choix_niv) != 1) {
                    printf("Entree invalide !\n");
                    while ((c = getchar()) != '\n' && c != EOF);
                    attendre_entree();
                    break;
                }
                while ((c = getchar()) != '\n' && c != EOF);

                if (choix_niv >= 1 && choix_niv <= 3) {
                    filtrer_par_niveau(choix_niv);
                } else {
                    printf("Niveau invalide !\n");
                }
                attendre_entree();
                break;
            }

            case 4: {
                printf("\n>>> CHOIX D'EXERCICE\n");

                // Afficher les exercices disponibles
                lister_exercices();

                printf("\nEntrez le numero de l'exercice : ");
                int id_exercice;
                if (scanf("%d", &id_exercice) != 1) {
                    printf("Entree invalide !\n");
                    while ((c = getchar()) != '\n' && c != EOF);
                    attendre_entree();
                    break;
                }
                while ((c = getchar()) != '\n' && c != EOF);

                // Trouver l'exercice
                Exercice* ex = trouver_exercice(id_exercice);

                if (ex == NULL) {
                    printf("Exercice non trouve !\n");
                    attendre_entree();
                } else {
                    printf("\n=== EXERCICE SELECTIONNE ===\n");
                    printf("Titre: %s\n", ex->titre);
                    printf("Points: %d\n", ex->points);
                    printf("\nEnonce:\n%s\n", ex->enonce);

                    int sous_choix;
                    do {
                        printf("\nQue voulez-vous faire ?\n");
                        printf("1. Voir la solution\n");
                        printf("2. Essayer de resoudre\n");
                        printf("3. Retour au menu\n");
                        printf("Choix : ");

                        if (scanf("%d", &sous_choix) != 1) {
                            printf("Entree invalide !\n");
                            while ((c = getchar()) != '\n' && c != EOF);
                            continue;
                        }
                        while ((c = getchar()) != '\n' && c != EOF);

                        if (sous_choix == 1) {
                            printf("\n=== SOLUTION ===\n");
                            printf("%s\n", ex->solution);

                            // Demander si l'étudiant a compris
                            printf("\nAvez-vous compris la solution ? (o/n) : ");
                            char reponse;
                            scanf("%c", &reponse);
                            while ((c = getchar()) != '\n' && c != EOF);

                            if (reponse == 'o' || reponse == 'O') {
                                marquer_exercice_reussi(ex->id, ex->points);
                            }
                            attendre_entree();
                            break;

                        } else if (sous_choix == 2) {
                            printf("\n=== MODE RESOLUTION ===\n");
                            printf("Vous allez maintenant ecrire votre solution.\n");
                            printf("Tapez votre code (terminez par 'END' sur une ligne seule) :\n\n");

                            char code_utilisateur[2000] = "";
                            char ligne[200];

                            // Lire le code ligne par ligne
                            printf(">>> Debut de votre code :\n");
                            while (1) {
                                fgets(ligne, sizeof(ligne), stdin);

                                // Vérifier si l'utilisateur a tapé "END"
                                if (strcmp(ligne, "END\n") == 0 || strcmp(ligne, "end\n") == 0) {
                                    break;
                                }

                                // Ajouter la ligne au code
                                strcat(code_utilisateur, ligne);
                            }

                            printf("\n=== VOTRE CODE ===\n");
                            printf("%s\n", code_utilisateur);

                            // Comparaison simple avec la solution
                            printf("\n=== COMPARAISON AVEC LA SOLUTION ===\n");
                            printf("Votre code a ete enregistre.\n");
                            printf("(Pour un vrai correcteur, on utiliserait un compilateur)\n\n");

                            // Demander à l'utilisateur de s'auto-évaluer
                            printf("Pensez-vous avoir reussi ? (o/n) : ");
                            char auto_eval;
                            scanf("%c", &auto_eval);
                            while ((c = getchar()) != '\n' && c != EOF);

                            if (auto_eval == 'o' || auto_eval == 'O') {
                                marquer_exercice_reussi(ex->id, ex->points);
                            } else {
                                printf("\nVous pouvez consulter la solution pour comparer.\n");
                            }

                            attendre_entree();
                            break;

                        } else if (sous_choix == 3) {
                            break; // Retour au menu principal

                        } else {
                            printf("Choix invalide !\n");
                        }
                    } while (sous_choix != 3);
                }
                break;
            }

            case 5:
                printf("\n>>> VOTRE PROGRESSION\n");
                printf("Nom: %s\n", etudiant_actuel.nom);
                printf("Score total: %d points\n", etudiant_actuel.score_total);
                printf("Exercices reussis: %d/%d\n", etudiant_actuel.nb_reussis, nombre_exercices);

                if (etudiant_actuel.nb_reussis > 0) {
                    printf("IDs reussis: ");
                    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
                        printf("%d ", etudiant_actuel.exercices_reussis[i]);
                    }
                    printf("\n");
                }
                attendre_entree();
                break;

            case 6:
                afficher_statistiques();
                attendre_entree();
                break;

            case 7:
                printf("\nMerci d'avoir utilise C-Lingo !\n");
                printf("A bientot %s !\n", etudiant_actuel.nom);
                break;

            default:
                printf("\nChoix invalide ! Choisissez 1-7.\n");
                attendre_entree();
        }

    } while (choix != 7);

    return 0;
}

// ===========================================
// IMPLÉMENTATION DES FONCTIONS
// ===========================================

// Fonction pour afficher un exercice joliment
void afficher_exercice(Exercice ex) {
    printf("\n=========================================\n");
    printf("ID: %d | %s\n", ex.id, ex.titre);
    printf("Categorie: ");

    switch(ex.categorie) {
        case POINTEURS: printf("Pointeurs"); break;
        case STRUCTURES: printf("Structures"); break;
        case RECURSIVITE: printf("Recursivite"); break;
        case FICHIERS: printf("Fichiers"); break;
        case MATRICES: printf("Matrices"); break;
        case TRI: printf("Tri"); break;
    }

    printf(" | Niveau: ");
    for(int i = 0; i < ex.niveau; i++) printf("*");
    printf(" | Points: %d\n", ex.points);
    printf("=========================================\n");
    printf("%s\n", ex.enonce);
}

// Fonction pour lister tous les exercices
void lister_exercices() {
    for(int i = 0; i < nombre_exercices; i++) {
        afficher_exercice(banque_exercices[i]);
    }
}

// Fonction pour trouver un exercice par ID
Exercice* trouver_exercice(int id) {
    for(int i = 0; i < nombre_exercices; i++) {
        if (banque_exercices[i].id == id) {
            return &banque_exercices[i];
        }
    }
    return NULL;
}

// Fonction pour marquer un exercice comme réussi
void marquer_exercice_reussi(int id_exercice, int points) {
    // Vérifier si déjà réussi
    for(int i = 0; i < etudiant_actuel.nb_reussis; i++) {
        if (etudiant_actuel.exercices_reussis[i] == id_exercice) {
            printf("Vous avez deja reussi cet exercice !\n");
            return;
        }
    }

    // Ajouter aux exercices réussis
    etudiant_actuel.exercices_reussis[etudiant_actuel.nb_reussis] = id_exercice;
    etudiant_actuel.nb_reussis++;
    etudiant_actuel.score_total += points;

    printf("\n🎉 FELICITATIONS ! 🎉\n");
    printf("Vous avez gagne %d points !\n", points);
    printf("Nouveau score: %d points\n", etudiant_actuel.score_total);
}

// Fonction pour filtrer par catégorie
void filtrer_par_categorie(Categorie cat) {
    printf("\n=== EXERCICES DE CATEGORIE: ");
    switch(cat) {
        case POINTEURS: printf("POINTEURS"); break;
        case STRUCTURES: printf("STRUCTURES"); break;
        case RECURSIVITE: printf("RECURSIVITE"); break;
        case FICHIERS: printf("FICHIERS"); break;
        case MATRICES: printf("MATRICES"); break;
        case TRI: printf("TRI"); break;
    }
    printf(" ===\n");

    int trouve = 0;
    for(int i = 0; i < nombre_exercices; i++) {
        if (banque_exercices[i].categorie == cat) {
            afficher_exercice(banque_exercices[i]);
            trouve = 1;
        }
    }

    if (!trouve) {
        printf("Aucun exercice dans cette categorie.\n");
    }
}

// Fonction pour filtrer par niveau
void filtrer_par_niveau(int niveau) {
    printf("\n=== EXERCICES DE NIVEAU %d ===\n", niveau);

    int trouve = 0;
    for(int i = 0; i < nombre_exercices; i++) {
        if (banque_exercices[i].niveau == niveau) {
            afficher_exercice(banque_exercices[i]);
            trouve = 1;
        }
    }

    if (!trouve) {
        printf("Aucun exercice de ce niveau.\n");
    }
}

// Fonction pour afficher des statistiques détaillées
void afficher_statistiques() {
    printf("\n=== STATISTIQUES DETAILLEES ===\n");

    int total_points = 0;
    int max_points = 0;
    int exercices_par_categorie[6] = {0};
    int points_par_categorie[6] = {0};

    // Calculer les statistiques
    for(int i = 0; i < nombre_exercices; i++) {
        total_points += banque_exercices[i].points;
        exercices_par_categorie[banque_exercices[i].categorie]++;
        points_par_categorie[banque_exercices[i].categorie] += banque_exercices[i].points;

        if (banque_exercices[i].points > max_points) {
            max_points = banque_exercices[i].points;
        }
    }

    printf("Total exercices: %d\n", nombre_exercices);
    printf("Total points disponibles: %d\n", total_points);
    printf("Exercice le plus valorise: %d points\n", max_points);

    printf("\n--- Repartition par categorie ---\n");
    printf("Pointeurs: %d exercices (%d points)\n",
           exercices_par_categorie[POINTEURS], points_par_categorie[POINTEURS]);
    printf("Structures: %d exercices (%d points)\n",
           exercices_par_categorie[STRUCTURES], points_par_categorie[STRUCTURES]);
    printf("Recursivite: %d exercices (%d points)\n",
           exercices_par_categorie[RECURSIVITE], points_par_categorie[RECURSIVITE]);
    printf("Fichiers: %d exercices (%d points)\n",
           exercices_par_categorie[FICHIERS], points_par_categorie[FICHIERS]);
    printf("Matrices: %d exercices (%d points)\n",
           exercices_par_categorie[MATRICES], points_par_categorie[MATRICES]);
    printf("Tri: %d exercices (%d points)\n",
           exercices_par_categorie[TRI], points_par_categorie[TRI]);
}
