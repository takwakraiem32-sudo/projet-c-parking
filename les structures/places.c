#include <stdio.h>
#include <string.h>
#include "places.h"

void initplaces(place places[]) {
    for (int i = 0; i < CAPMAX; i++) places[i].matricule[0] = '\0';
}

int trouverplace(place places[], const char *matricule) {
    for (int i = 0; i < CAPMAX; i++)
        if (strcmp(places[i].matricule, matricule) == 0) return i;
    return -1;
}


void synchroniserplaces(place places[], parking *p) {

    for (int i = 0; i < CAPMAX; i++)
        if (places[i].matricule[0] != '\0' && !estgaree(p, places[i].matricule)) {
            printf("Place %d liberee.\n", i + 1);
            places[i].matricule[0] = '\0';
        }


    for (voiture *v = p->sommet; v; v = v->suivant) {
        if (trouverplace(places, v->matricule) != -1) continue;
        int i = trouverplace(places, "");
        if (i != -1) {
            strcpy(places[i].matricule, v->matricule);
            printf("%s affectee a la place %d.\n", v->matricule, i + 1);
        }
    }
}


void afficherplaces(place places[]) {
    int libres = 0;
    printf("\n--- Places de stationnement ---\n");
    for (int i = 0; i < CAPMAX; i++) {
        if (places[i].matricule[0] == '\0') {
            printf("Place %d : libre\n", i + 1);
            libres++;
        } else {
            printf("Place %d : occupee par %s\n", i + 1, places[i].matricule);
        }
    }
    printf("Places disponibles : %d / %d\n", libres, CAPMAX);
}


void changerplace(place places[], const char *matricule, int num) {
    int ancienne = trouverplace(places, matricule);
    if (ancienne == -1) { printf("Voiture introuvable.\n"); return; }
    if (num < 1 || num > CAPMAX) { printf("Numero de place invalide.\n"); return; }
    if (places[num - 1].matricule[0] != '\0') { printf("Place deja occupee.\n"); return; }

    strcpy(places[num - 1].matricule, matricule);
    places[ancienne].matricule[0] = '\0';
    printf("%s deplacee a la place %d.\n", matricule, num);
}


void libererplace(place places[], parking *p, fileattente *f,
                  historique_stationnement *h, int num) {
    if (num < 1 || num > CAPMAX) { printf("Numero de place invalide.\n"); return; }
    if (places[num - 1].matricule[0] == '\0') { printf("Place deja libre.\n"); return; }
    supprimervoitureP(p, f, h, places[num - 1].matricule);
}
