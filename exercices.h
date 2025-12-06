#ifndef EXERCICES_H
#define EXERCICES_H

#include "structures.h"

// Déclarations des variables globales
extern Exercice banque_exercices[];
extern int nombre_exercices;
extern Lecon parcours_lecons[];
extern int nombre_lecons;
extern Badge liste_badges[];
extern int nombre_badges;
extern Etudiant etudiant_actuel;

// Déclarations des fonctions
Exercice* trouver_exercice(int id);
Lecon* trouver_lecon(int id);

// AJOUTEZ CES DÉCLARATIONS :
void sauvegarder_progression();
void charger_progression();
void verifier_badges();

#endif // EXERCICES_H
