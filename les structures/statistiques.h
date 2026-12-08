#ifndef STATISTIQUES_H
#define STATISTIQUES_H
#include "parking.h"

typedef struct {
    int total;              
    int stationnes;
    int en_attente;
    int sortis;  
    int annules;    
    int ayant_attendu;       
    double taux_occupation;
    double duree_moyenne;
    double duree_min;
    double duree_max;
    double attente_moyenne;
} statistiques;

void afficher_duree(double sec);
statistiques calculerstatistiques(parking *p, fileattente *f, historique_stationnement *h);
void afficherstatistiques(parking *p, fileattente *f, historique_stationnement *h);
void statvoiture(historique_stationnement *h, const char *matricule);

#endif