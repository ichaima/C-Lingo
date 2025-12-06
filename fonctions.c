#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "exercices.h"

// Fonctions de tri
void trier_exercices_par_points() {
    for(int i = 0; i < nombre_exercices - 1; i++) {
        for(int j = 0; j < nombre_exercices - i - 1; j++) {
            if (banque_exercices[j].points < banque_exercices[j+1].points) {
                Exercice temp = banque_exercices[j];
                banque_exercices[j] = banque_exercices[j+1];
                banque_exercices[j+1] = temp;
            }
        }
    }
}

void trier_exercices_par_difficulte() {
    for(int i = 0; i < nombre_exercices - 1; i++) {
        for(int j = 0; j < nombre_exercices - i - 1; j++) {
            if (banque_exercices[j].niveau < banque_exercices[j+1].niveau) {
                Exercice temp = banque_exercices[j];
                banque_exercices[j] = banque_exercices[j+1];
                banque_exercices[j+1] = temp;
            }
        }
    }
}
