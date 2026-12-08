#include <stdlib.h>
#include <string.h>
#include "voiture.h"

voiture *creervoiture(const char *matricule, const char *etat) {
    voiture *v = malloc(sizeof(voiture));
    strcpy(v->matricule, matricule);
    strcpy(v->etat, etat);
    v->suivant = NULL;
    return v;
}
