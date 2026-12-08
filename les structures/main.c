#include <stdio.h>
#include "parking.h"
#include "places.h"
#include "statistiques.h"

int main(void) {
    parking p;
    fileattente f;
    historique_stationnement h;
    char mat[100];
    int choix;
    place places[CAPMAX];
    int num;
    initplaces(places);
    initparking(&p);
    initfileattente(&f);
    inithistorique(&h);

    do {
        printf("\n===== GESTION DU PARKING =====\n"
               "1. Entrer une voiture\n"
               "2. Sortir une voiture\n"
               "3. Annuler une voiture en attente\n"
               "4. Afficher le parking\n"
               "5. Afficher la file d'attente\n"
               "6. Afficher l'historique\n"
               "7. Statistiques globales\n"
               "8. Historique d'une voiture\n"
               "9. Afficher les places\n"
               "10. Changer la place d'une voiture\n"
               "11. Liberer une place\n"
               "0. Quitter\n"
               "Choix : ");
        if (scanf("%d", &choix) != 1) break;

        switch (choix) {
            case 1:
                printf("Matricule : "); scanf("%99s", mat);
                ajoutervoitureP(&p, &f, &h, mat);
                break;
            case 2:
                printf("Matricule : "); scanf("%99s", mat);
                supprimervoitureP(&p, &f, &h, mat);
                break;
            case 3:
                printf("Matricule : "); scanf("%99s", mat);
                if (annulerattente(&f, mat)) {
                    histo_maj(&h, mat, "annule");
                    printf("%s retiree de la file.\n", mat);
                } else printf("%s n'est pas dans la file.\n", mat);
                break;
            case 4: afficherparking(&p); break;
            case 5: afficherfile(&f); break;
            case 6: afficherhistorique(&h); break;
            case 7: afficherstatistiques(&p, &f, &h); break;
            case 8:
                printf("Matricule : "); scanf("%99s", mat);
                statvoiture(&h, mat); break;
            case 9: afficherplaces(places); break;
            case 10:
                printf("Matricule : "); scanf("%99s", mat);
                printf("Nouvelle place : ");
                if (scanf("%d", &num) == 1) changerplace(places, mat, num);
                break;
            case 11:
                printf("Numero de place : ");
                if (scanf("%d", &num) == 1) libererplace(places, &p, &f, &h, num);
                break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }
        synchroniserplaces(places, &p);
    } while (choix != 0);

    liberer(&p, &f, &h);
    return 0;
}
