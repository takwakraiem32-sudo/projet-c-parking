#ifndef VOITURE_H
#define VOITURE_H

typedef struct voiture {        
    char matricule[100];
    char etat[100];
    struct voiture *suivant;
} voiture;

voiture *creervoiture(const char *matricule, const char *etat);

#endif
