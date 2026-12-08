#ifndef PLACES_H
#define PLACES_H

#include "parking.h"

typedef struct {
    char matricule[100];          
} place;

void initplaces(place places[]);
int trouverplace(place places[], const char *matricule);
void synchroniserplaces(place places[], parking *p);
void afficherplaces(place places[]);
void changerplace(place places[], const char *matricule, int num);
void libererplace(place places[], parking *p, fileattente *f,
                  historique_stationnement *h, int num);

#endif
