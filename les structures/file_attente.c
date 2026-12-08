#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_attente.h"

void initfileattente(fileattente *f) {
    f->tete = NULL;
    f->queue = NULL;
    f->taille = 0;
}

void ajoutervoitureF(fileattente *f, voiture *v) {     
    v->suivant = NULL;
    if (f->queue) f->queue->suivant = v; else f->tete = v;
    f->queue = v;
    f->taille++;
}

voiture *supprimervoitureF(fileattente *f) {
    if (!f->tete) return NULL;
    voiture *v = f->tete;
    f->tete = v->suivant;
    if (!f->tete) f->queue = NULL;
    v->suivant = NULL;
    f->taille--;
    return v;
}
int annulerattente(fileattente *f, const char *matricule) {
    voiture *prec = NULL, *cur = f->tete;
    while (cur && strcmp(cur->matricule, matricule) != 0) {
        prec = cur;
        cur = cur->suivant;
    }
    if (!cur) return 0;
    if (prec) prec->suivant = cur->suivant; else f->tete = cur->suivant;
    if (cur == f->queue) f->queue = prec;
    f->taille--;
    free(cur);
    return 1;
}

void afficherfile(fileattente *f) {
    printf("\n--- File d'attente (%d) ---\n", f->taille);
    if (!f->tete) { printf("(vide)\n"); return; }
    for (voiture *v = f->tete; v; v = v->suivant)
        printf("%s [%s]\n", v->matricule, v->etat);
}
