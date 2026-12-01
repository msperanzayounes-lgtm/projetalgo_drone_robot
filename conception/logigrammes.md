# Logigrammes

Le dossier complet est dans [EcoBots_rendu_mi-parcours.pdf](EcoBots_rendu_mi-parcours.pdf).

## Règles retenues

- Grille de 15 × 30 cases : zone libre, obstacle infranchissable ou centre de collecte. Un déchet est une information posée sur une case libre.
- Drone (touches **Z Q S D**) et robot (touches **I J K L**) se déplacent d'une case à la fois, jamais sur un obstacle ni hors de la grille. **X** pour quitter.
- Le drone détecte les déchets sur sa case et sur les 8 cases voisines. Un déchet non détecté est invisible.
- Le robot ramasse automatiquement un déchet **détecté** sous lui (3 au maximum), puis dépose tout au centre de collecte.
- Un déchet apparaît au hasard tous les 20 tours. Le clavier est lu sans bloquer (`kbhit` / `getch`).
- **Extension 1 – réserve aléatoire** : à chaque lancement, environ 15 % des cases deviennent des obstacles et le centre de collecte est placé au hasard. La réserve est toujours jouable : le robot part du centre, et toute case qu'il ne peut pas atteindre est transformée en obstacle.

## 1. Fonctionnement global de la simulation

![Fonctionnement global](images/01_fonctionnement_global.png)

## 2. Déplacer le drone ou le robot

Un seul algorithme pour les deux engins : il reçoit l'adresse de la position à modifier et le déplacement (−1, 0 ou 1 en ligne et en colonne).

![Déplacer](images/02_deplacer.png)

## 3. Détecter les déchets autour du drone

Double boucle sur le carré 3 × 3 centré sur le drone.

![Détecter les déchets](images/03_detecter_dechets.png)

## 4. Faire apparaître un déchet

Tirage au hasard d'une case jusqu'à en trouver une libre, avec un nombre maximal d'essais.

![Apparition d'un déchet](images/04_apparition_dechet.png)

## 5. Collecte et dépôt par le robot

![Collecte et dépôt](images/05_collecte_depot.png)

## 6. Graphe d'appels prévisionnel

![Graphe d'appels](images/06_graphe_appels.png)

## 7. Générer la réserve aléatoire (extension 1)

Ce logigramme détaille `initialiserSimulation`. La grille est d'abord vidée, puis le centre de collecte est tiré à l'intérieur de la grille (lignes 1 à `LIGNES − 2`, colonnes 1 à `COLONNES − 2`) pour que le carré 3 × 3 qui l'entoure existe toujours. Une double boucle tire ensuite chaque case obstacle avec une probabilité `DENSITE_OBSTACLES` (15 %). Le carré 3 × 3 autour du centre est remis libre : c'est là que démarrent le robot (sur le centre) et le drone (juste au-dessus). Enfin, `retirerZonesIsolees` supprime les zones inaccessibles (logigramme 8).

Dans le code, ces étapes sont réparties entre trois sous-programmes internes à `simulation.c` : `viderSimulation`, `genererReserve` et `retirerZonesIsolees`. Ils ne figurent pas dans `simulation.h`, donc les prototypes du contrat ne changent pas.

![Génération de la réserve](images/07_generation_reserve.png)

## 8. Retirer les zones isolées (extension 1)

Avec des obstacles tirés au hasard, certaines cases libres peuvent se retrouver enfermées : un déchet qui y apparaîtrait ne pourrait jamais être ramassé. Un **parcours en largeur** part du centre de collecte et marque toutes les cases atteignables avec les mêmes déplacements que le robot (haut, bas, gauche, droite : tableaux `dLig` et `dCol`). Une `file` mémorise les cases à explorer. À la fin, toute case non marquée devient un obstacle. Ainsi, chaque case libre est atteignable depuis le centre.

![Retirer les zones isolées](images/08_zones_isolees.png)

## 9. Graphe d'appels final

Ce graphe remplace le graphe prévisionnel (6) pour le rendu final. Il est établi à partir du code réel : chaque flèche va d'un sous-programme appelant vers le sous-programme appelé, et son étiquette est le type retourné par ce dernier. Les couleurs indiquent le module et le responsable, et les cadres en pointillés sont les sous-programmes internes à un module (absents du `.h`).

Par rapport au graphe prévisionnel :
- `initialiserSimulation` appelle maintenant `viderSimulation`, `genererReserve` et `retirerZonesIsolees` (extension 1) ; ce dernier appelle `caseAccessible`, qui est donc utilisé par deux chemins.
- Le module affichage ajoute ses sous-programmes internes : `couleur`, `placerCurseur`, `cacherCurseur` et `afficherBordure`.
- La branche de `mettreAJour` (partie d'Antoine) reste prévisionnelle tant que ses fonctions ne sont pas codées : à mettre à jour s'il ajoute des sous-programmes, par exemple pour l'extension 2.

![Graphe d'appels final](images/09_graphe_appels_final.png)

## Tests de la partie 1

Les tests unitaires de `initialiserSimulation`, `caseAccessible`, `deplacer`, `appliquerCommande` et `detecterDechets` sont dans `tests/test_partie1.c`. Ils vérifient notamment, sur 200 réserves aléatoires, qu'il y a un seul centre, que toutes les cases libres sont atteignables depuis le centre et qu'aucun déchet n'est présent au départ.

```
gcc -Wall -Wextra -o test_partie1 tests/test_partie1.c src/simulation.c -Isrc
```
