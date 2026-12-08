#include <stdio.h>
#include <string.h>
#include "statistiques.h"

void afficher_duree(double sec) {
    long s = (long)sec;
    printf("%ldh %02ldmin %02lds", s / 3600, (s % 3600) / 60, s % 60);
}

statistiques calculerstatistiques(parking *p, fileattente *f, historique_stationnement *h) {
    statistiques st = {0};
    double somme_duree = 0, somme_attente = 0;
    int nb_duree = 0, nb_attente = 0;

    for (histo_noeud *n = h->tete; n; n = n->suivant) {
        st.total++;
        if (strcmp(n->etat, "stationne") == 0) st.stationnes++;
        else if (strcmp(n->etat, "en attente") == 0) st.en_attente++;
        else if (strcmp(n->etat, "sorti") == 0) st.sortis++;
        else if (strcmp(n->etat, "annule") == 0) st.annules++;

        if (n->a_attendu) st.ayant_attendu++;

        if (n->a_attendu && n->date_arrivee != 0) {
            somme_attente += difftime(n->date_arrivee, n->date_entree);
            nb_attente++;
        }

        if (strcmp(n->etat, "sorti") == 0 && n->date_arrivee != 0) {
            double d = difftime(n->date_depart, n->date_arrivee);
            somme_duree += d;
            if (nb_duree == 0 || d < st.duree_min) st.duree_min = d;
            if (nb_duree == 0 || d > st.duree_max) st.duree_max = d;
            nb_duree++;
        }
    }
    st.taux_occupation = 100.0 * (CAPMAX - p->capacite) / CAPMAX;
    st.duree_moyenne = nb_duree ? somme_duree / nb_duree : 0;
    st.attente_moyenne = nb_attente ? somme_attente / nb_attente : 0;
    (void)f;
    return st;
}

void afficherstatistiques(parking *p, fileattente *f, historique_stationnement *h) {
    statistiques st = calculerstatistiques(p, f, h);

    printf("\n========== STATISTIQUES ==========\n");
    printf("Demandes d'entree au total : %d\n", st.total);
    printf("Voitures dans le parking   : %d\n", st.stationnes);
    printf("Voitures en attente        : %d\n", st.en_attente);
    printf("Voitures sorties           : %d\n", st.sortis);
    printf("Attentes annulees          : %d\n", st.annules);
    printf("Places libres / capacite   : %d / %d\n", p->capacite, CAPMAX);
    printf("Taux d'occupation          : %.1f %%\n", st.taux_occupation);
    if (st.total > 0)
        printf("Voitures passees par la file : %d (%.1f %%)\n",
               st.ayant_attendu, 100.0 * st.ayant_attendu / st.total);
    if (st.sortis > 0) {
        printf("Duree moyenne de stationnement : "); afficher_duree(st.duree_moyenne); printf("\n");
        printf("Duree minimale                 : "); afficher_duree(st.duree_min);     printf("\n");
        printf("Duree maximale                 : "); afficher_duree(st.duree_max);     printf("\n");
    } else {
        printf("Duree de stationnement : aucune voiture sortie pour l'instant\n");
    }
    if (st.ayant_attendu > 0) {
        printf("Temps d'attente moyen          : "); afficher_duree(st.attente_moyenne); printf("\n");
    }
}


void statvoiture(historique_stationnement *h, const char *matricule) {
    int nb = 0;
    printf("\n--- Historique de %s ---\n", matricule);
    for (histo_noeud *n = h->tete; n; n = n->suivant) {
        if (strcmp(n->matricule, matricule) != 0) continue;
        nb++;
        printf("#%d | %-10s | arrivee: ", nb, n->etat);
        afficher_date(n->date_arrivee);
        printf(" | depart: ");
        afficher_date(n->date_depart);
        if (n->date_arrivee && n->date_depart) {
            printf(" | duree: ");
            afficher_duree(difftime(n->date_depart, n->date_arrivee));
        }
        printf("\n");
    }
    if (nb == 0) printf("Aucune entree pour ce matricule.\n");
    else printf("Nombre de passages : %d\n", nb);
}
