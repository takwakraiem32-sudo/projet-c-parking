#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "historique.h"

void inithistorique(historique_stationnement *h) {
    h->tete = NULL;
    h->queue = NULL;
}
void historique(historique_stationnement *h, const char *matricule, const char *etat) {
    histo_noeud *n = malloc(sizeof(histo_noeud));
    strcpy(n->matricule, matricule);
    strcpy(n->etat, etat);
    n->date_entree = time(NULL);
    n->date_arrivee = (strcmp(etat, "stationne") == 0) ? n->date_entree : 0;
    n->date_depart = 0;
    n->a_attendu = (strcmp(etat, "en attente") == 0);
    n->suivant = NULL;
    if (h->queue) h->queue->suivant = n; else h->tete = n;
    h->queue = n;
}

histo_noeud *histo_trouver(historique_stationnement *h, const char *matricule) {
    histo_noeud *res = NULL;
    for (histo_noeud *n = h->tete; n; n = n->suivant)
        if (strcmp(n->matricule, matricule) == 0 &&
            strcmp(n->etat, "sorti") != 0 && strcmp(n->etat, "annule") != 0)
            res = n;
    return res;
}

void histo_maj(historique_stationnement *h, const char *matricule, const char *etat) {
    histo_noeud *n = histo_trouver(h, matricule);
    if (!n) return;
    strcpy(n->etat, etat);
    if (strcmp(etat, "stationne") == 0) n->date_arrivee = time(NULL);
    else if (strcmp(etat, "sorti") == 0 || strcmp(etat, "annule") == 0)
        n->date_depart = time(NULL);
}

void afficher_date(time_t t) {
    if (t == 0) { printf("-"); return; }
    char buf[30];
    strftime(buf, sizeof(buf), "%d/%m/%Y %H:%M:%S", localtime(&t));
    printf("%s", buf);
}

void afficherhistorique(historique_stationnement *h) {
    printf("\n--- Historique ---\n");
    if (!h->tete) { printf("(vide)\n"); return; }
    for (histo_noeud *n = h->tete; n; n = n->suivant) {
        printf("%-12s | %-10s | arrivee: ", n->matricule, n->etat);
        afficher_date(n->date_arrivee);
        printf(" | depart: ");
        afficher_date(n->date_depart);
        printf("\n");
    }
}

void libererhistorique(historique_stationnement *h) {
    while (h->tete) { histo_noeud *n = h->tete; h->tete = n->suivant; free(n); }
    h->queue = NULL;
}
