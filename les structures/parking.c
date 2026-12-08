#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parking.h"

void initparking(parking *p) {
    p->sommet = NULL;
    p->capacite = CAPMAX;
}


void ajoutervoitureP(parking *p, fileattente *f, historique_stationnement *h, const char *matricule) {
    if (p->capacite == 0) {
        printf("Aucune place n'est disponible ! %s est mise en attente.\n", matricule);
        voiture *v = creervoiture(matricule, "en attente");
        ajoutervoitureF(f, v);
        historique(h, matricule, "en attente");
    } else {
        voiture *nouvelle = creervoiture(matricule, "stationne");
        nouvelle->suivant = p->sommet;
        p->sommet = nouvelle;
        p->capacite--;
        historique(h, matricule, "stationne");
        printf("%s stationnee.\n", matricule);
    }
}


void supprimervoitureP(parking *p, fileattente *f, historique_stationnement *h, const char *matricule) {
    voiture *temp = NULL; 
    voiture *cible = NULL;

    while (p->sommet) {
        voiture *v = p->sommet;
        p->sommet = v->suivant;
        if (strcmp(v->matricule, matricule) == 0) { cible = v; break; }
        v->suivant = temp;
        temp = v;
    }

    while (temp) {
        voiture *v = temp;
        temp = temp->suivant;
        v->suivant = p->sommet;
        p->sommet = v;
    }

    if (!cible) {
        printf("Voiture %s introuvable dans le parking.\n", matricule);
        return;
    }

    histo_maj(h, matricule, "sorti");
    free(cible);
    p->capacite++;
    printf("%s est sortie du parking.\n", matricule);


    voiture *attente = supprimervoitureF(f);
    if (attente) {
        attente->suivant = p->sommet;
        strcpy(attente->etat, "stationne");
        p->sommet = attente;
        p->capacite--;
        histo_maj(h, attente->matricule, "stationne");
        printf("%s quitte la file d'attente et se gare.\n", attente->matricule);
    }
}

int estgaree(parking *p, const char *matricule) {
    for (voiture *v = p->sommet; v; v = v->suivant)
        if (strcmp(v->matricule, matricule) == 0) return 1;
    return 0;
}

void afficherparking(parking *p) {
    printf("\n--- Parking (places libres : %d) ---\n", p->capacite);
    if (!p->sommet) { printf("(vide)\n"); return; }
    for (voiture *v = p->sommet; v; v = v->suivant)
        printf("%s [%s]\n", v->matricule, v->etat);
}


void liberer(parking *p, fileattente *f, historique_stationnement *h) {
    while (p->sommet) { voiture *v = p->sommet; p->sommet = v->suivant; free(v); }
    voiture *v;
    while ((v = supprimervoitureF(f)) != NULL) free(v);
    libererhistorique(h);
}
