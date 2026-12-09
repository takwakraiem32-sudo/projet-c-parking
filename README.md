# Gestion de parking en C

Application en ligne de commande qui simule la gestion d'un parking de 8 places, réalisée avec des structures de données chaînées.

## Fonctionnalités

- Entrée et sortie des voitures
- Mise en file d'attente quand le parking est plein, avec entrée automatique dès qu'une place se libère (5 MODULES SUPPLEMENTAIES)
- Annulation d'une attente
- Affichage du parking, de la file d'attente et des places numérotées
- Changement de place et libération d'une place par son numéro
- Historique des stationnements (global ou par matricule)
- Statistiques : taux d'occupation, durées de stationnement, temps d'attente moyen

## Structures de données

| Élément | Structure |
|---|---|
| Parking | Pile (LIFO) |
| File d'attente | File (FIFO) |
| Historique | Liste chaînée |
| Places numérotées | Tableau |

## Organisation du code

`main.c` est à la racine du projet, les autres fichiers sont dans le dossier `les structures`.

| Fichiers | Rôle |
|---|---|
| `main.c` | Menu principal (version terminal) |
| `visualisation.c` | Menu et fenêtre graphique (raylib) |
| `config.h` | Capacité du parking (`CAPMAX`) |
| `voiture.h` / `voiture.c` | Structure et création d'une voiture |
| `file_attente.h` / `file_attente.c` | File d'attente |
| `parking.h` / `parking.c` | Entrées et sorties du parking |
| `places.h` / `places.c` | Places numérotées |
| `historique.h` / `historique.c` | Historique et dates |
| `statistiques.h` / `statistiques.c` | Statistiques |

## Compilation et exécution

Prérequis : GCC. Les commandes se lancent depuis la racine du projet.

### Version terminal

```bash
gcc -std=c99 main.c "les structures/voiture.c" "les structures/file_attente.c" "les structures/historique.c" "les structures/parking.c" "les structures/places.c" "les structures/statistiques.c" -I "les structures" -o parking
```

Lancement : `.\parking.exe` sous Windows, `./parking` sous Linux.

### Version graphique

Sous Windows (MSYS2 / MinGW) :

```bash
gcc "les structures/visualisation.c" "les structures/voiture.c" "les structures/file_attente.c" "les structures/historique.c" "les structures/parking.c" "les structures/places.c" "les structures/statistiques.c" -o synchro -lraylib -lopengl32 -lgdi32 -lwinmm -lpthread
```

Sous Linux :

```bash
gcc "les structures/visualisation.c" "les structures/voiture.c" "les structures/file_attente.c" "les structures/historique.c" "les structures/parking.c" "les structures/places.c" "les structures/statistiques.c" -o synchro -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

Lancement : `.\synchro.exe` sous Windows, `./synchro` sous Linux.

Le menu se saisit dans le terminal et la fenêtre se met à jour en même temps. Chaque voiture est dessinée à sa place numérotée. Contrairement à la version terminal, un matricule déjà présent est refusé.

## Menu

```
1. Entrer une voiture
2. Sortir une voiture
3. Annuler une voiture en attente
4. Afficher le parking
5. Afficher la file d'attente
6. Afficher l'historique
7. Statistiques globales
8. Historique d'une voiture
9. Afficher les places
10. Changer la place d'une voiture
11. Liberer une place
0. Quitter
```

## Limites connues

- Le même matricule peut être saisi deux fois.
- Les matricules ne doivent pas contenir d'espaces.
- Les données ne sont pas sauvegardées après la fermeture du programme.
## Auteurs 
-Takoua Kraiem
-Ons Guenaoui
-Hajer Ouenniche
