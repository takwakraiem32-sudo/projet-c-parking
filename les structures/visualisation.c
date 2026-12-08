#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include "parking.h"
#include "places.h"
#include "statistiques.h"
#include "raylib.h"

#define PLACES 8

static parking p;
static fileattente f;
static historique_stationnement h;
static place places[CAPMAX];
static pthread_mutex_t verrou = PTHREAD_MUTEX_INITIALIZER;
static int quitter = 0;


static void *menu(void *arg) {
    char mat[100];
    int choix;
    int num = 0;
    (void)arg;

    for (;;) {
        printf("\n===== GESTION DU PARKING =====\n"
               "1. Entrer une voiture\n"
               "2. Sortir une voiture\n"
               "3. Annuler une voiture en attente\n"
               "4. Afficher le parking\n"
               "5. Afficher la file d'attente\n"
               "6. Afficher l'historique\n"
               "7. Afficher les statistiques \n"
               "8. Historique d'une voiture\n"
               "9. Afficher les places\n"
               "10. Changer la place d'une voiture\n"
               "11. Liberer une place\n"
               "0. Quitter\n"
               "Choix : ");
        fflush(stdout);
        if (scanf("%d", &choix) != 1 || choix == 0) break;

        if (choix == 1 || choix == 2 || choix == 3 || choix == 8 || choix == 10) {
            printf("Matricule : ");
            fflush(stdout);
            if (scanf("%99s", mat) != 1) break;
        }

        if (choix == 10 || choix == 11) {
            printf(choix == 10 ? "Nouvelle place : " : "Numero de place : ");
            fflush(stdout);
            if (scanf("%d", &num) != 1) break;
        }

        pthread_mutex_lock(&verrou);
        switch (choix) {
            case 1:
                if (histo_trouver(&h, mat)) printf("%s est deja presente.\n", mat);
                else ajoutervoitureP(&p, &f, &h, mat);
                break;
            case 2: supprimervoitureP(&p, &f, &h, mat); break;
            case 3:
                if (annulerattente(&f, mat)) {
                    histo_maj(&h, mat, "annule");
                    printf("%s retiree de la file.\n", mat);
                } else printf("%s n'est pas dans la file.\n", mat);
                break;
            case 4: afficherparking(&p); break;
            case 5: afficherfile(&f); break;
            case 6: afficherhistorique(&h); break;
            case 7:afficherstatistiques(&p, &f, &h);break;
            case 8: statvoiture(&h, mat); break;
            case 9: afficherplaces(places); break;
            case 10: changerplace(places, mat, num); break;
            case 11: libererplace(places, &p, &f, &h, num); break;
            default: printf("Choix invalide.\n");
        }
        synchroniserplaces(places, &p);
        fflush(stdout);
        pthread_mutex_unlock(&verrou);
    }

    pthread_mutex_lock(&verrou);
    quitter = 1;
    pthread_mutex_unlock(&verrou);
    return NULL;
}


static void voiture2d(float x, float y, const char *mat, Color c) {
    DrawRectangle(x + 12, y - 5, 20, 55, BLACK);
    DrawRectangle(x + 98, y - 5, 20, 55, BLACK);
    DrawRectangle(x, y, 130, 45, c);
    DrawRectangle(x + 100, y + 6, 18, 33, SKYBLUE);
    DrawText(TextFormat("%.9s", mat), x + 6, y + 15, 16, WHITE);
}

int main(void) {
    pthread_t t;
    voiture *ancien = NULL;
    float anim = 0;
    int fin = 0;
    Color couleurs[] = { RED, BLUE, DARKGREEN, ORANGE, PURPLE };

    initparking(&p);
    initfileattente(&f);
    inithistorique(&h);
    p.capacite = PLACES;
    initplaces(places);

    SetTraceLogLevel(LOG_WARNING);
    InitWindow(700, 520, "Parking");
    SetTargetFPS(60);
    pthread_create(&t, NULL, menu, NULL);

    while (!fin && !WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawText("LE PARKING", 20, 20, 20, YELLOW);

        pthread_mutex_lock(&verrou);
        for (int i = 0; i < PLACES; i++) {
            DrawRectangleLines(30 + (i % 4) * 165, 80 + (i / 4) * 110, 150, 80, WHITE);
            DrawText(TextFormat("%d", i + 1), 34 + (i % 4) * 165, 82 + (i / 4) * 110, 10, YELLOW);
        }

        if (p.sommet != ancien) {
            anim = 500;
            ancien = p.sommet;
        }
        if (anim > 0) anim -= 10;

        for (int i = 0; i < PLACES; i++) {
            if (places[i].matricule[0] == '\0') continue;
            float x = 40 + (i % 4) * 165;
            float y = 97 + (i / 4) * 110;
            if (p.sommet && strcmp(places[i].matricule, p.sommet->matricule) == 0) x += anim;
            voiture2d(x, y, places[i].matricule, couleurs[i % 5]);
        }

        DrawText(TextFormat("File d'attente : %d", f.taille), 30, 340, 24, WHITE);
        int j = 0;
        for (voiture *v = f.tete; v && j < 4; v = v->suivant, j++)
            voiture2d(40 + j * 165, 390, v->matricule, GRAY);

        fin = quitter;
        pthread_mutex_unlock(&verrou);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}