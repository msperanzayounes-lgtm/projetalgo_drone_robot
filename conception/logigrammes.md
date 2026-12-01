# Logigrammes

Le dossier complet est dans [EcoBots_rendu_mi-parcours.pdf](EcoBots_rendu_mi-parcours.pdf).

## Règles retenues

- Grille de 15 × 30 cases : zone libre, obstacle infranchissable ou centre de collecte. Un déchet est une information posée sur une case libre.
- Drone (touches **Z Q S D**) et robot (touches **I J K L**) se déplacent d'une case à la fois, jamais sur un obstacle ni hors de la grille. **X** pour quitter.
- Le drone détecte les déchets sur sa case et sur les 8 cases voisines. Un déchet non détecté est invisible.
- Le robot ramasse automatiquement un déchet **détecté** sous lui (3 au maximum), puis dépose tout au centre de collecte.
- Un déchet apparaît au hasard tous les 20 tours. Le clavier est lu sans bloquer (`kbhit` / `getch`).
- **Extension 1 – réserve aléatoire** : à chaque lancement, environ 15 % des cases deviennent des obstacles et le centre de collecte est placé au hasard. La réserve est toujours jouable : le robot part du centre, et toute case qu'il ne peut pas atteindre est transformée en obstacle.
- **Extension 2 – types de déchets et statistiques** : chaque déchet est du plastique (`P`), du verre (`V`) ou du métal (`M`), tiré au hasard quand il apparaît. L'affichage donne à chaque type sa lettre et sa couleur, et le programme compte, pour chaque type, les déchets détectés et collectés (ligne de statistiques pendant la partie, tableau dans le bilan final).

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
- La branche de `mettreAJour` (partie d'Antoine) est maintenant du code réel : `mettreAJour` appelle `detecterDechets`, `collecterDechet`, `deposerDechets` et `faireApparaitreDechet`.
- Extension 2 : un nouveau sous-programme interne, `compterType`, est appelé par `detecterDechets` et par `collecterDechet` pour tenir les statistiques par type.

![Graphe d'appels final](images/09_graphe_appels_final.png)

## 10. Faire apparaître un déchet avec son type (extension 2)

C'est le logigramme 4 complété. Le tirage de la case ne change pas (au plus `ESSAIS_MAX` essais, case libre, sans déchet et sans robot dessus). Quand une case convient, le déchet reçoit en plus un **type tiré au hasard** : `1 + rand() % NB_TYPES` donne 1 (plastique), 2 (verre) ou 3 (métal). Ce type est rangé directement dans le champ `dechet` de la case : 0 signifie toujours « aucun déchet », donc le reste du programme n'a pas à changer.

![Apparition d'un déchet avec son type](images/10_apparition_dechet_type.png)

## 11. Collecte et statistiques par type (extension 2)

Les statistiques sont deux tableaux de `NB_TYPES + 1` cases dans la structure `Simulation` : `detectesParType` et `collectesParType`. La case d'indice 1 compte le plastique, 2 le verre et 3 le métal ; la case 0 reste inutilisée pour que l'indice soit directement le type.

- `detecterDechets` (logigramme 3) appelle `compterType(sim->detectesParType, cas->dechet)` juste après `nbDetectes ← nbDetectes + 1`.
- `collecterDechet` (logigramme 5) appelle `compterType(sim->collectesParType, cas->dechet)` **avant** de remettre `dechet` à 0, sinon le type serait déjà perdu.
- `compterType` ignore un type qui n'est pas entre 1 et `NB_TYPES` : le programme n'écrit donc jamais en dehors du tableau, même si une case contenait une valeur inattendue.

![Collecte et statistiques par type](images/11_collecte_et_statistiques.png)

Côté affichage, `afficherReserve` montre un déchet **détecté** par la lettre et la couleur de son type (`P` rouge, `V` blanc, `M` bleu) ; un déchet non détecté reste invisible. `afficherInfos` ajoute la ligne « Par type (détectés/collectés) » et la légende des lettres, et `afficherBilan` termine par le tableau des statistiques de chaque type.

## Tests

Chaque fichier de tests est autonome : il se compile et se lance seul, puis affiche le nombre de vérifications et d'échecs (0 échec attendu).

- `tests/test_partie1.c` (Arthur) : `initialiserSimulation`, `caseAccessible`, `deplacer`, `appliquerCommande` et `detecterDechets`. Il vérifie notamment, sur 200 réserves aléatoires, qu'il y a un seul centre, que toutes les cases libres sont atteignables depuis le centre, qu'aucun déchet n'est présent au départ et que les statistiques par type démarrent à zéro.
- `tests/test_partie2.c` (Antoine) : `faireApparaitreDechet`, `collecterDechet`, `deposerDechets`, `mettreAJour` (tests 1 à 4), puis l'extension 2 (test 5 : types tirés au hasard, statistiques par type, type invalide ignoré) et 30 parties de 3 000 tours avec des commandes aléatoires, dont les règles de conservation sont contrôlées à chaque tour (test 6) : aucun déchet ne disparaît, la somme des statistiques par type égale les compteurs globaux, le robot ne dépasse jamais sa capacité.

```
gcc -Wall -Wextra -o test_partie1 tests/test_partie1.c src/simulation.c -Isrc
gcc -Wall -Wextra -o test_partie2 tests/test_partie2.c src/simulation.c -Isrc
```

Le script `compiler.bat` à la racine du dépôt compile le programme et les deux fichiers de tests en une seule commande.
