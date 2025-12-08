#ifndef EXERCICES_H
#define EXERCICES_H

#include "structures.h"

// Declarations des variables globales
extern Exercice banque_exercices[];
extern int nombre_exercices;
extern Lecon parcours_lecons[];
extern int nombre_lecons;
extern Badge liste_badges[];
extern int nombre_badges;
extern Etudiant etudiant_actuel;

// Declarations des fonctions
Exercice* trouver_exercice(int id);
Lecon* trouver_lecon(int id);
void initialiser_badges();
void afficher_categories();

#endif // EXERCICES_H
