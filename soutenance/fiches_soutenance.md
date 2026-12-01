# Fiches de préparation à la soutenance – EcoBots

Soutenances : semaines du 04/01 et du 11/01/2027. Ces fiches sont écrites d'après le code réel du dépôt : chaque réponse peut être vérifiée en ouvrant le fichier cité. Le but n'est pas d'apprendre des phrases par cœur, mais de **pouvoir ouvrir son code, montrer l'endroit et l'expliquer avec ses mots**. À l'oral, on peut vous demander de modifier le programme devant l'enseignant : la dernière partie vous entraîne à ça.

Chaque fiche se lit dans cet ordre : lisez d'abord la fiche commune, puis celle de votre partie, puis faites les modifications en direct sans regarder la correction.

---

## Fiche commune : ce que les quatre membres doivent savoir

### Le programme en six phrases

1. Le code est découpé en trois fichiers : `main.c` (la boucle), `simulation.c` (toutes les règles, **aucun** `printf`) et `affichage.c` (tout l'affichage et le clavier).
2. Toutes les données sont dans une seule variable `sim` de type `Simulation`, déclarée dans `main` et transmise **par adresse** : il n'y a aucune variable globale.
3. À chaque tour de boucle : lire une touche sans bloquer, appliquer la commande, mettre à jour les règles, afficher, attendre `DUREE_TOUR` ms (100 ms, donc environ 10 tours par seconde).
4. Le drone détecte les déchets sur sa case et ses 8 voisines ; le robot ramasse automatiquement un déchet **détecté** quand il marche dessus (3 au maximum), puis dépose tout sur le centre `C`.
5. Tous les 20 tours (`DELAI_APPARITION`, soit environ 2 secondes), un déchet apparaît sur une case libre, avec un type tiré au hasard (plastique, verre, métal).
6. Les prototypes de `simulation.h` et `affichage.h` sont un **contrat** : chacun a pu coder son module sans attendre les autres, puis on a assemblé.

### Le tour de boucle, dans l'ordre (`main.c`)

```
commande = lireCommande();          /* affichage.c : touche, ou CMD_AUCUNE */
appliquerCommande(&sim, commande);  /* simulation.c : déplacer ou quitter */
mettreAJour(&sim);                  /* simulation.c : détecter, collecter, déposer, faire apparaître */
afficherReserve(&sim);              /* affichage.c */
afficherInfos(&sim);                /* affichage.c */
Sleep(DUREE_TOUR);
```

### Pourquoi cette organisation (à savoir dire)

- **Séparer moteur et interface** : `simulation.c` ne connaît ni la console ni Windows. On peut donc le tester seul (c'est ce que font `tests/test_partie1.c` et `tests/test_partie2.c`) et le compiler sur un autre système. Seul `affichage.c` dépend de Windows (`<windows.h>`, `<conio.h>`).
- **Pas de variables globales** : n'importe quelle fonction pourrait les modifier, on ne saurait plus qui a changé quoi. Avec `Simulation *sim`, on voit dans le prototype quelles fonctions peuvent modifier les données.
- **Passage par adresse** : la structure fait environ 5,5 Ko (15 × 30 cases de 3 entiers, plus les compteurs). La copier à chaque appel serait coûteux, et surtout les modifications seraient faites sur la copie, donc perdues. Quand une fonction ne fait que lire, on écrit `const Simulation *` (exemple : `caseAccessible`).
- **Le contrat des prototypes** : un prototype fixe le nom, les paramètres et le type retourné. Tant qu'on ne le change pas, le travail des autres ne casse pas.
- **Gardes d'inclusion** (`#ifndef SIMULATION_H` … `#endif`) : un fichier `.h` inclus deux fois ne provoque pas d'erreur de redéfinition.
- **Compilation** : chaque `.c` est compilé, puis l'éditeur de liens assemble le tout. `gcc -Wall -Wextra -o ecobots.exe src\main.c src\simulation.c src\affichage.c -Isrc` (l'option `-Isrc` indique où trouver les `.h`). `compiler.bat` fait cela pour le jeu et pour les deux programmes de tests.

### Si on vous demande qui a écrit le code

Répondez par ce qui est vrai, simplement : le compte rendu (§ 6) déclare l'aide de l'IA (Claude) et les parties concernées. Une bonne réponse : « Cette partie a été écrite avec l'aide d'une IA, déclarée dans notre compte rendu. Nous l'avons relue, compilée et testée, et je peux vous expliquer chaque fonction de ma partie. » Le risque n'est pas d'avoir utilisé une aide, c'est de ne pas pouvoir expliquer ce qu'on présente comme son travail : c'est pour cela que ces fiches existent.

### Questions que tout le monde peut recevoir

- **Quelles sont les limites du programme ?** Les flèches du clavier sont ignorées ; il n'y a pas de condition de fin (on quitte avec `X`) ; le robot ne trouve pas son chemin tout seul ; l'affichage ne marche que sous Windows ; `rand()` n'est pas un générateur de grande qualité.
- **Quelles améliorations imaginez-vous ?** Un score, des déchets de valeurs différentes, un robot qui calcule son chemin (le parcours en largeur de `retirerZonesIsolees` peut servir de base), une sauvegarde de la partie, des obstacles qui bougent.
- **Comment avez-vous travaillé ensemble ?** Un dépôt GitHub, `git pull` avant de commencer, `git add`, `git commit`, `git push` après chaque tâche qui compile, chacun dans ses fichiers, prototypes changés seulement après accord du groupe, pas de `.exe` poussés (le `.gitignore` s'en charge).
- **Comment avez-vous testé ?** Tests unitaires par sous-programme, écrits d'après le contrat (`VERIFIER(condition, message)` compte les vérifications et les échecs), puis des parties complètes sans affichage où l'on vérifie des règles de conservation à chaque tour, puis des essais à l'écran.

---

## Démonstration conseillée (3 minutes)

1. Lancer `compiler.bat`, puis `ecobots.exe`. Montrer la grille : `D` drone, `R` robot, `C` centre, `#` obstacles. Montrer la ligne d'infos et la légende.
2. Quitter (`X`) et relancer : la réserve est différente (extension 1).
3. Pousser le drone contre un obstacle et contre le bord : il ne bouge pas.
4. Attendre le premier déchet (environ 2 s). Il est **invisible** tant que le drone n'est pas à une case ou moins. Approcher le drone : une lettre `P`, `V` ou `M` apparaît, « Détectés » augmente, la ligne « Par type » aussi (extension 2).
5. Amener le robot dessus (`I J K L`) : « Robot : 1/3 », « Collectés » augmente, la lettre disparaît.
6. Remplir le robot (« 3/3 (PLEIN) ») et montrer qu'un quatrième déchet n'est pas ramassé.
7. Ramener le robot sur `C` : « Robot : 0/3 », « Déposés » augmente.
8. Quitter avec `X` : le bilan affiche les totaux puis le tableau par type.

Pour aller plus vite devant l'enseignant, vous pouvez mettre `DELAI_APPARITION` à 5 dans `simulation.h` avant la démonstration (remettez 20 ensuite et recompilez). Dites-le, c'est un réglage prévu.

---

## Fiche Matteo Speranza Younes : programme principal, intégration, GitHub

**À savoir montrer** : `main.c` en entier (il tient sur une page), le `.gitignore`, l'historique `git log`.

- **Pourquoi `srand(time(NULL))` est appelé une seule fois, au début ?** Il initialise le générateur aléatoire avec l'heure, pour que chaque lancement donne une réserve différente. Si on l'appelait à chaque tour, deux appels dans la même seconde redonneraient la même suite de nombres.
- **Pourquoi `main` ne contient aucune règle du jeu ?** Pour qu'on lise la boucle d'un coup d'œil, et que les règles restent testables dans `simulation.c`.
- **Pourquoi afficher une première fois avant la boucle ?** Pour que l'écran ne soit pas vide pendant le premier tour.
- **À quoi sert `Sleep(DUREE_TOUR)` ?** À fixer la vitesse du jeu (environ 10 tours par seconde) et à ne pas utiliser le processeur à 100 %. Il vient de `<windows.h>`.
- **Que fait `while(sim.enCours)` ?** La boucle continue tant que l'utilisateur n'a pas appuyé sur `X` ; `appliquerCommande` met alors `enCours` à 0 et on sort pour afficher le bilan.
- **Comment avez-vous évité les conflits Git ?** Chaque membre travaille dans ses fichiers, `git pull` avant de commencer, petits commits.
- **Qu'avez-vous intégré, et comment avez-vous vérifié que tout s'assemble ?** Compilation des trois fichiers ensemble, sans avertissement avec `-Wall -Wextra`, puis essais à l'écran.

---

## Fiche Marc Ous : module affichage (`affichage.c`, `affichage.h`)

**À savoir montrer** : `afficherReserve` (l'ordre de priorité), `lireCommande` (le `switch`), les trois tableaux de l'extension 2 en haut du fichier.

- **Dans quel ordre dessine-t-on une case ?** Du plus « haut » au plus « bas » : drone `D`, robot `R`, centre `C`, obstacle `#`, déchet détecté (lettre de son type), sinon `.`. Un `else if` s'arrête au premier cas vrai, c'est donc l'ordre des tests qui décide.
- **Pourquoi un déchet non détecté s'affiche-t-il comme `.` ?** C'est la règle du projet : un déchet est invisible tant que le drone ne l'a pas détecté.
- **Pourquoi `placerCurseur(0, 0)` au lieu de `system("cls")` à chaque tour ?** `cls` efface tout l'écran et fait clignoter. On réécrit par-dessus : pas de clignotement. Pendant la partie, `cls` n'est utilisé qu'une fois, au premier appel (variable `static int premierAppel`) ; il n'est utilisé qu'une autre fois, pour afficher le bilan.
- **Que veut dire `static` pour `premierAppel` ?** La variable garde sa valeur d'un appel à l'autre, sans être globale.
- **Pourquoi des espaces en fin de ligne dans `afficherInfos` ?** Pour effacer un texte plus long affiché au tour précédent, par exemple « (PLEIN) » quand le robot se vide.
- **Comment lire une touche sans bloquer ?** `kbhit()` dit si une touche attend ; si oui, `getch()` la lit ; sinon on retourne `CMD_AUCUNE` et le jeu continue sans attendre.
- **Pourquoi `toupper` ? Et que font les touches spéciales ?** `toupper` fait que `z` et `Z` donnent la même commande. Une flèche renvoie deux codes (0 ou 224, puis un second) : on lit le second et on l'ignore.
- **À quoi servent `couleur`, `placerCurseur`, `cacherCurseur`, `afficherBordure` ?** Ce sont des sous-programmes internes : ils ne sont pas dans `affichage.h`, les autres modules n'en ont pas besoin.
- **Comment ajouter un quatrième type de déchet à l'affichage ?** Ajouter une entrée dans `SYMBOLE_TYPE`, `COULEUR_TYPE` et `NOM_TYPE` : ce sont des tableaux indexés par le type, le reste du code ne change pas.

---

## Fiche Arthur Hayot : simulation, partie 1 et extension 1 (réserve aléatoire)

**À savoir montrer** : `initialiserSimulation` et ses trois étapes, `retirerZonesIsolees`, `detecterDechets`, le logigramme 8.

- **Que fait `initialiserSimulation` ?** Trois étapes : `viderSimulation` (toute la grille libre, compteurs à 0), `genererReserve` (obstacles au hasard, centre posé), `retirerZonesIsolees` (supprime les zones inaccessibles). Ensuite le robot est placé sur le centre et le drone juste au-dessus.
- **Pourquoi tirer le centre entre la ligne 1 et `LIGNES − 2` (et pareil pour les colonnes) ?** Pour que le carré 3 × 3 autour du centre existe toujours : on le rend libre pour que le départ soit dégagé.
- **Comment sont tirés les obstacles ?** Pour chaque case, `rand() % 100 < DENSITE_OBSTACLES` (15) : environ 15 cases sur 100 deviennent des obstacles.
- **Pourquoi `retirerZonesIsolees` est-il nécessaire ?** Avec des obstacles au hasard, une zone libre peut être entourée d'obstacles. Un déchet qui y apparaîtrait ne pourrait jamais être ramassé. Le parcours en largeur part du centre et marque toutes les cases atteignables ; toute case non marquée devient un obstacle.
- **Comment marche le parcours en largeur ?** Une file (un tableau avec un indice de début et un indice de fin) contient les cases à explorer. On prend la première, on regarde ses 4 voisines (haut, bas, gauche, droite, grâce aux tableaux `dLig` et `dCol`), et on ajoute à la file celles qui sont accessibles et pas encore visitées. Chaque case entre au plus une fois dans la file, donc la file de `LIGNES × COLONNES` places ne déborde jamais. Le coût est proportionnel au nombre de cases.
- **Pourquoi `caseAccessible` teste-t-il d'abord les bornes ?** Pour ne jamais lire `grille[lig][col]` hors du tableau : le `return 0` des bornes est avant l'accès à la grille.
- **Pourquoi `deplacer` reçoit-il un `Position *` ?** Un seul algorithme sert pour le drone et pour le robot : on lui donne l'adresse de la position à modifier. Il reçoit `const Simulation *` car il lit la grille sans la modifier.
- **Comment `detecterDechets` évite-t-il de sortir de la grille ?** Il parcourt le carré de −1 à +1 autour du drone et saute (`continue`) les cases hors de la grille. Le test `!detecte` évite de compter deux fois le même déchet.
- **La réserve peut-elle être injouable ?** Non : le carré 3 × 3 du départ est libre, et toutes les cases libres sont reliées au centre.
- **Comment avez-vous testé ?** `test_partie1.c` : 200 réserves aléatoires dont on vérifie, avec un deuxième parcours écrit autrement (avec une pile), que toute case libre est atteignable depuis le centre, qu'il y a un seul centre et aucun déchet au départ ; puis les bornes de la grille (avec la vérification mémoire de `gcc`).

---

## Fiche Antoine Quaranta : simulation, partie 2 et extension 2 (types et statistiques)

**À savoir montrer** : `mettreAJour` (l'ordre des appels), `faireApparaitreDechet`, `collecterDechet`, `compterType`, le logigramme 10 et 11.

- **Dans quel ordre `mettreAJour` enchaîne-t-il les étapes, et pourquoi ?** Détecter, collecter, déposer, puis `tour++`, puis faire apparaître un déchet si `tour % DELAI_APPARITION == 0`. On détecte avant de collecter : un déchet sous le robot doit être détecté avant de pouvoir être ramassé, sinon il faudrait un tour de plus.
- **Comment fait-on apparaître un déchet ?** On tire une case au hasard jusqu'à en trouver une libre (`LIBRE`, sans déchet, sans robot dessus), avec au plus `ESSAIS_MAX` (1000) tirages. Si la grille est pleine, la boucle s'arrête quand même et rien n'est posé : jamais de boucle infinie.
- **Un déchet peut-il apparaître sur un obstacle, sur le centre, sur un autre déchet ou sous le robot ?** Non, grâce aux trois conditions du tirage.
- **Quelles sont les conditions de la collecte ?** Un déchet présent sous le robot, détecté, et de la place dans le robot (`charge < CAPACITE_ROBOT`). Sinon rien ne change et le déchet reste sur la case.
- **Que fait le dépôt ?** Seulement si le robot est sur une case `CENTRE` avec `charge > 0` : `nbDeposes` augmente de `charge`, puis `charge` revient à 0.
- **Comment est représenté le type d'un déchet ?** Dans le champ `dechet` : 0 = aucun déchet, sinon 1 (plastique), 2 (verre) ou 3 (métal). Ainsi « y a-t-il un déchet ? » reste `dechet != 0` et tout le code de la version de base marche sans changement.
- **Comment sont comptées les statistiques ?** Deux tableaux de `NB_TYPES + 1` cases, `detectesParType` et `collectesParType` : l'indice est directement le type, la case 0 reste inutilisée. `compterType` ajoute 1 à la bonne case.
- **Pourquoi `compterType` est-il appelé *avant* de remettre `dechet` à 0 dans `collecterDechet` ?** Après l'effacement, on aurait perdu le type du déchet.
- **Pourquoi `compterType` vérifie-t-il `type >= 1 && type <= NB_TYPES` ?** Un type invalide ne doit jamais écrire en dehors du tableau. Le test 5 vérifie ce cas.
- **Pourquoi un tableau passé en paramètre peut-il être modifié par la fonction ?** Un tableau passé en argument est transmis par son adresse : la fonction modifie le tableau d'origine.
- **Quelle règle est vérifiée à chaque tour par le test 6 ?** Aucun déchet ne disparaît (`nbApparus` = déchets présents + `nbCollectes`), tout ce qui est collecté est déposé ou transporté (`nbCollectes` = `nbDeposes` + `charge`), la somme des statistiques par type égale les compteurs globaux, et le robot ne dépasse jamais sa capacité.

---

## Modifications en direct : entraînez-vous

Pour chacune, trouvez les fichiers à changer **avant** de lire la correction, puis recompilez avec `compiler.bat` et vérifiez à l'écran. Pensez aussi aux tests : certains doivent être adaptés, et c'est normal, c'est leur rôle de vous prévenir.

1. **« Le robot porte 5 déchets au lieu de 3. »** Une seule ligne : `#define CAPACITE_ROBOT 5` dans `simulation.h`. L'affichage « x/5 » suit tout seul, car il utilise la constante.
2. **« Un déchet toutes les 10 secondes. »** Un tour dure environ 100 ms, donc 10 secondes = 100 tours : `#define DELAI_APPARITION 100`.
3. **« Il y a plus d'obstacles. »** `DENSITE_OBSTACLES` dans `simulation.c` (par exemple 30). Que se passe-t-il pour les zones isolées ? Il y en a davantage, `retirerZonesIsolees` les ferme.
4. **« Ajoutez un quatrième type : le papier. »** Dans `simulation.h` : `#define PAPIER 4` et `NB_TYPES 4`. Dans `affichage.c` : une entrée de plus dans `SYMBOLE_TYPE`, `COULEUR_TYPE` et `NOM_TYPE`. Rien d'autre dans le moteur : les tableaux de statistiques sont dimensionnés avec `NB_TYPES`. Le test 5 doit être adapté, car il compte seulement trois types.
5. **« Le drone détecte dans un rayon de 2 cases. »** Dans `detecterDechets`, remplacer `−1` et `+1` par `−RAYON` et `+RAYON` (constante à définir). Les tests de détection échouent, puisqu'ils vérifient un rayon de 1 : c'est le signal qu'il faut les mettre à jour.
6. **« Le robot ne ramasse que le plastique. »** Dans `collecterDechet`, ajouter la condition `cas->dechet == PLASTIQUE`. Que devient le déchet de verre qui est sous le robot ? Il reste sur sa case.
7. **« Ajoutez la touche `P` pour quitter aussi. »** Une ligne `case 'P': return CMD_QUITTER;` dans le `switch` de `lireCommande`. Quel fichier ? `affichage.c` seulement : c'est la preuve que le contrat a bien séparé les rôles.
