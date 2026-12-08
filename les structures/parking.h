#ifndef PARKING_H
#define PARKING_H

#include "config.h"
#include "voiture.h"
#include "file_attente.h"
#include "historique.h"


typedef struct {
    voiture *sommet;
    int capacite;
} parking;

void initparking(parking *p);
void ajoutervoitureP(parking *p, fileattente *f, historique_stationnement *h, const char *matricule);
void supprimervoitureP(parking *p, fileattente *f, historique_stationnement *h, const char *matricule);
int estgaree(parking *p, const char *matricule);
void afficherparking(parking *p);
void liberer(parking *p, fileattente *f, historique_stationnement *h);

#endif
