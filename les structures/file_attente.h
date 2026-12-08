#ifndef FILE_ATTENTE_H
#define FILE_ATTENTE_H

#include "voiture.h"
typedef struct {
    voiture *tete;
    voiture *queue;
    int taille;
} fileattente;

void initfileattente(fileattente *f);
void ajoutervoitureF(fileattente *f, voiture *v);         
voiture *supprimervoitureF(fileattente *f);                
int annulerattente(fileattente *f, const char *matricule);
void afficherfile(fileattente *f);

#endif
