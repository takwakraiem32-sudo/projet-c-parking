#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include <time.h>


typedef struct histo_noeud {
    char matricule[100];
    time_t date_entree;
    time_t date_arrivee;
    time_t date_depart;
    int a_attendu;
    char etat[100];
    struct histo_noeud *suivant;
} histo_noeud;

typedef struct {
    histo_noeud *tete;
    histo_noeud *queue;
} historique_stationnement;

void inithistorique(historique_stationnement *h);
void historique(historique_stationnement *h, const char *matricule, const char *etat);
histo_noeud *histo_trouver(historique_stationnement *h, const char *matricule);
void histo_maj(historique_stationnement *h, const char *matricule, const char *etat);
void afficher_date(time_t t);
void afficherhistorique(historique_stationnement *h);
void libererhistorique(historique_stationnement *h);

#endif
