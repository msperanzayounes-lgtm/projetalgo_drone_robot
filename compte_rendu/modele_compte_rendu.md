# Compte rendu final – EcoBots, protection d'une réserve naturelle

Projet Informatique 1 – ECE ING1 – Semestre 1, 2026-2027
Dépôt : https://github.com/msperanzayounes-lgtm/projetalgo_drone_robot
Rendu final : **14/12/2026** – Soutenances : semaines du 04/01 et du 11/01/2027

Équipe : Matteo Speranza Younes, Marc Ous, Arthur Hayot, Antoine Quaranta

> **Mode d'emploi (à supprimer avant le rendu).** Ce modèle est déjà rempli avec tout ce qui se déduit du dépôt : fichiers, sous-programmes, tests, modifications du code, graphe d'appels. Les passages marqués **À COMPLÉTER** ne peuvent venir que de vous : planning réellement suivi, captures d'écran de vos propres essais, bilans personnels, aides reçues. Cherchez le mot « COMPLÉTER » (Ctrl + F) : il ne doit plus apparaître dans le rendu final. Les six rubriques ci-dessous sont celles que le sujet demande dans le compte rendu.

---

## 1. Planning réellement suivi et répartition des tâches

### 1.1 Qui a fait quoi

| Membre | Fichiers | Sous-programmes | Extension |
|---|---|---|---|
| Matteo Speranza Younes | `src/main.c`, dépôt GitHub, intégration | `main` | coordination |
| Marc Ous | `src/affichage.c`, `src/affichage.h` | `afficherReserve`, `afficherInfos`, `lireCommande`, `afficherBilan` ; internes : `couleur`, `placerCurseur`, `cacherCurseur`, `afficherBordure` | affichage des types de déchets et des statistiques (extension 2) |
| Arthur Hayot | `src/simulation.c`, `src/simulation.h` (partie 1), `tests/test_partie1.c` | `initialiserSimulation`, `caseAccessible`, `deplacer`, `appliquerCommande`, `detecterDechets` ; internes : `viderSimulation`, `genererReserve`, `retirerZonesIsolees` | **extension 1 : réserve aléatoire** |
| Antoine Quaranta | `src/simulation.c`, `src/simulation.h` (partie 2), `tests/test_partie2.c` | `faireApparaitreDechet`, `collecterDechet`, `deposerDechets`, `mettreAJour` ; interne : `compterType` | **extension 2 : types de déchets et statistiques** |

Travail commun : logigrammes et dossier de conception (`conception/`), graphe d'appels final, `compiler.bat`, tests d'ensemble.

Le module affichage a été poussé depuis le compte de Matteo, pas de celui de Marc : **À COMPLÉTER**, Marc et Matteo précisent qui a écrit quoi dans `affichage.c`.

**À COMPLÉTER** : si la répartition réelle diffère de ce tableau (quelqu'un a aidé un autre membre, une tâche a changé de main), corrigez-le et dites pourquoi.

### 1.2 Planning prévu et planning réel

Pour retrouver les dates réelles, lancez dans le dépôt : `git log --date=short --format="%ad  %an  %s"`. Chaque commit indique qui a poussé quoi et quand.

| Période | Prévu (README) | Réellement fait | Écart et raison |
|---|---|---|---|
| Semaine du 23/11 | Conception : règles, données, logigrammes, prototypes. Rendu mi-parcours le 29/11 | Dossier de conception poussé le 26/11 (commit `e2c41a7`) et rendu le 29/11 (`conception/EcoBots_rendu_mi-parcours.pdf`) | **À COMPLÉTER** |
| Semaine du 30/11 | Codage de la version de base, chacun son module, tests unitaires | Le 01/12 : squelette du code puis module affichage complet (13 h 45 et 13 h 56, poussés depuis le compte de Matteo) ; partie 1 et ses tests (15 h 19) ; partie 2 et ses tests (15 h 32), poussées depuis le poste d'Arthur | **À COMPLÉTER** |
| Semaine du 07/12 | Intégration, tests d'ensemble, puis extensions | Extensions 1 et 2 déjà codées le 01/12 (15 h 19 et 15 h 44) ; le programme complet compile avec `compiler.bat` ; tests d'ensemble à l'écran encore à faire (§ 4.2) | **À COMPLÉTER** |
| Jusqu'au 14/12 | Tests finaux, captures d'écran, compte rendu. Rendu final le 14/12 | Le 01/12 : logigrammes 7, 8, 10 et 11, graphe d'appels final, modèle de ce compte rendu ; captures, bilans et relecture restent à faire | **À COMPLÉTER** |

Les heures viennent de l'historique Git (`git log`), qui indique le compte qui a poussé, pas forcément la personne qui a écrit le code : **À COMPLÉTER**, dites pourquoi le code était prêt avant la date prévue et qui a réellement fait quoi.

---

## 2. Modifications par rapport au rendu de mi-parcours

Les **prototypes** du contrat (`simulation.h`, `affichage.h`) n'ont pas changé : les modules ont pu être codés séparément, puis assemblés sans conflit. Tout ce qui a changé est à l'intérieur des modules ou s'ajoute au contrat.

| Élément | Mi-parcours | Version finale | Pourquoi |
|---|---|---|---|
| Réserve | grille de 15 × 30 cases (libre, obstacle, centre) | **générée au hasard** à chaque lancement : environ 15 % d'obstacles, centre de collecte tiré au hasard, zones inaccessibles transformées en obstacles par un parcours en largeur (logigrammes 7 et 8) | extension 1 ; garantit qu'un déchet est toujours atteignable |
| Déchet | `dechet` vaut 1 s'il y a un déchet, 0 sinon | `dechet` vaut 0, ou le **type** du déchet : 1 plastique, 2 verre, 3 métal | extension 2 ; 0 garde son sens, donc le reste du code n'a pas changé |
| Statistiques | compteurs globaux `nbApparus`, `nbDetectes`, `nbCollectes`, `nbDeposes` | ajout de `detectesParType` et `collectesParType` (un tableau de `NB_TYPES + 1` cases chacun) | extension 2 |
| Constantes | `LIGNES`, `COLONNES`, `CAPACITE_ROBOT`, `DELAI_APPARITION`, `DUREE_TOUR`, types de case, codes de commandes | ajout de `PLASTIQUE`, `VERRE`, `METAL`, `NB_TYPES` (dans `simulation.h`), de `DENSITE_OBSTACLES` et `ESSAIS_MAX` (dans `simulation.c`) | extensions 1 et 2 ; les deux dernières ne concernent que `simulation.c` |
| Sous-programmes internes | aucun prévu dans le graphe d'appels | `viderSimulation`, `genererReserve`, `retirerZonesIsolees`, `compterType`, `couleur`, `placerCurseur`, `cacherCurseur`, `afficherBordure` (tous `static` ou absents du `.h`) | découper les gros sous-programmes en étapes lisibles |
| Affichage | un déchet détecté est signalé | un déchet détecté est affiché par la **lettre et la couleur de son type** (`P` rouge, `V` blanc, `M` bleu), avec légende, ligne de statistiques par type et tableau dans le bilan final | extension 2 |
| Graphe d'appels | graphe prévisionnel (`06_graphe_appels.png`) | graphe final établi à partir du code réel (`09_graphe_appels_final.png`) | exigé pour le rendu final |

Détail des algorithmes ajoutés : `conception/logigrammes.md`, sections 7, 8, 10 et 11.

**À COMPLÉTER** : tout changement que vous avez fait à la main et qui n'est pas dans ce tableau (règle modifiée, touche changée, bug trouvé en test puis corrigé…). Les bugs corrigés sont intéressants pour la soutenance : citez-en au moins un si vous en avez eu.

---

## 3. Graphe d'appels final

![Graphe d'appels final](../conception/images/09_graphe_appels_final.png)

Chaque flèche va d'un sous-programme appelant vers le sous-programme appelé ; son étiquette est le type retourné par ce dernier. Les couleurs indiquent le module et le responsable, et les cadres en pointillés sont les sous-programmes internes à un module.

Ce qu'il faut savoir lire :
- `main` n'appelle que des sous-programmes des deux modules : il ne contient aucune règle du jeu.
- `mettreAJour` (Antoine) regroupe les règles d'un tour : `detecterDechets`, `collecterDechet`, `deposerDechets`, `faireApparaitreDechet`.
- `caseAccessible` est appelé par deux chemins : `deplacer` (déplacements) et `retirerZonesIsolees` (génération de la réserve).
- `compterType` est appelé par `detecterDechets` et `collecterDechet` pour les statistiques par type.
- Tous les sous-programmes d'affichage passent par `couleur` : c'est le seul endroit qui change la couleur de la console.

Ce graphe remplace le graphe prévisionnel (`06_graphe_appels.png`) du rendu de mi-parcours.

---

## 4. Tests : captures d'écran commentées

### 4.1 Tests unitaires

Compilation et lancement : `compiler.bat`, puis `test_partie1.exe` et `test_partie2.exe`. Les deux programmes affichent le nombre de vérifications et d'échecs ; **0 échec** est attendu. Un exemple de sortie est dans `compte_rendu/sorties_tests.txt` (texte réel produit sous Linux, pas une capture de votre ordinateur).

| Fichier | Test | Ce qui est vérifié |
|---|---|---|
| `test_partie1.c` | 1. `initialiserSimulation` | 200 réserves aléatoires : un seul centre, robot sur le centre, aucun déchet au départ, compteurs et statistiques à zéro, toute case libre atteignable depuis le centre, densité d'obstacles plausible |
| | 2. `caseAccessible` | coins, quatre côtés hors de la grille, obstacle refusé, centre franchissable |
| | 3. `deplacer` | refus d'entrer dans un obstacle, déplacement normal, jamais de sortie de la grille |
| | 4. `appliquerCommande` | les 8 déplacements, commande vide ou inconnue ignorée, `X` arrête la simulation |
| | 5. `detecterDechets` | case du drone + 8 voisines, rien à distance 2, pas de double comptage, coins de la grille |
| `test_partie2.c` | 1. `faireApparaitreDechet` | un déchet par appel, jamais sur un obstacle, le centre ou le robot, pas d'écrasement, fin d'appel s'il n'y a plus de case libre |
| | 2. `collecterDechet` | déchet détecté ramassé, non détecté ou ailleurs ignoré, robot plein, dernière place |
| | 3. `deposerDechets` | tout est déposé sur le centre, dépôts cumulés, rien hors du centre ni à vide |
| | 4. `mettreAJour` | compteur de tours, apparition tous les 20 tours, chaîne détection → collecte → dépôt |
| | 5. extension 2 | types valides tirés au hasard, statistiques par type, type invalide ignoré sans écrire hors du tableau |
| | 6. parties complètes | 30 parties de 3 000 tours avec commandes aléatoires, règles de conservation vérifiées à chaque tour |

**À COMPLÉTER** : capture de `test_partie1.exe`, à enregistrer sous `compte_rendu/images/capture_test_partie1.png`, puis à insérer ici avec `![Capture de test_partie1.exe](images/capture_test_partie1.png)`. Commentaire : qu'est-ce que cette capture prouve ?

**À COMPLÉTER** : même chose pour `test_partie2.exe` (`images/capture_test_partie2.png`), avec son commentaire.

> Si Windows refuse de lancer vos `.exe` (message « App Control » ou « blocage par stratégie »), prenez les captures sur un autre ordinateur ou depuis votre environnement habituel (Code::Blocks, CLion…) : compiler suffit sur le dépôt, il n'y a rien à installer.

### 4.2 Tests d'ensemble sur le programme `ecobots.exe`

Une capture par situation, et une phrase pour dire ce qu'on y voit et pourquoi c'est correct.

| N° | Situation à provoquer | Ce qu'on doit voir | Capture | Commentaire |
|---|---|---|---|---|
| 1 | Lancer le programme | grille aléatoire, robot `R` sur le centre `C`, drone `D` juste au-dessus, tour 0, compteurs à 0 | `images/essai_01_depart.png` | **À COMPLÉTER** |
| 2 | Relancer deux fois | à chaque lancement, une réserve différente (extension 1) | `images/essai_02_aleatoire.png` | **À COMPLÉTER** |
| 3 | Pousser le drone contre un obstacle et contre le bord | il ne bouge pas | `images/essai_03_obstacles.png` | **À COMPLÉTER** |
| 4 | Attendre 20 tours, puis approcher le drone d'un déchet | une lettre `P`, `V` ou `M` apparaît seulement quand le drone est à une case ou moins ; « Détectés » augmente | `images/essai_04_detection.png` | **À COMPLÉTER** |
| 5 | Amener le robot sur le déchet détecté | « Robot : 1/3 », « Collectés » augmente, la lettre disparaît | `images/essai_05_collecte.png` | **À COMPLÉTER** |
| 6 | Collecter trois déchets | « Robot : 3/3 (PLEIN) » ; un quatrième déchet n'est pas ramassé | `images/essai_06_robot_plein.png` | **À COMPLÉTER** |
| 7 | Ramener le robot sur `C` | « Robot : 0/3 », « Déposés » augmente | `images/essai_07_depot.png` | **À COMPLÉTER** |
| 8 | Observer la ligne « Par type » | un compteur détectés/collectés par type (extension 2) | `images/essai_08_types.png` | **À COMPLÉTER** |
| 9 | Quitter avec `X` | bilan final avec le tableau par type | `images/essai_09_bilan.png` | **À COMPLÉTER** |

---

## 5. Bilans

### 5.1 Bilans individuels

Chaque membre écrit **son** bilan, avec ses mots : c'est une évaluation personnelle, personne ne peut la rédiger à sa place. Quelques questions pour démarrer : qu'ai-je codé ou rédigé précisément ? qu'est-ce qui a été difficile, et comment l'ai-je résolu ? qu'ai-je appris que je ne savais pas au début (tableaux à deux dimensions, pointeurs, passage par adresse, découpage en modules, Git…) ? que ferais-je autrement ? Un bilan honnête cite ce qu'on n'a pas bien compris, et précise ce qui vient d'une aide extérieure.

**Matteo Speranza Younes** – coordination, `main.c`, GitHub, intégration : **À COMPLÉTER**

**Marc Ous** – module affichage : **À COMPLÉTER**

**Arthur Hayot** – simulation partie 1, extension 1 (réserve aléatoire) : **À COMPLÉTER**
*Pour s'y retrouver :* `initialiserSimulation` enchaîne trois étapes (`viderSimulation`, `genererReserve`, `retirerZonesIsolees`) ; `deplacer` reçoit l'adresse d'une position (`Position *pos`) et sert au drone comme au robot ; `detecterDechets` parcourt le carré 3 × 3 du drone en ignorant ce qui sort de la grille.

**Antoine Quaranta** – simulation partie 2, extension 2 (types et statistiques) : **À COMPLÉTER**
*Pour s'y retrouver :* `faireApparaitreDechet` tire des cases jusqu'à en trouver une libre (au plus `ESSAIS_MAX` essais) et tire le type avec `1 + rand() % NB_TYPES` ; `collecterDechet` ne ramasse que si le déchet est détecté **et** s'il reste de la place ; `mettreAJour` enchaîne détection, collecte, dépôt, puis fait apparaître un déchet tous les `DELAI_APPARITION` tours.

### 5.2 Bilan collectif

À rédiger ensemble : organisation du groupe (GitHub, Orca, règles de travail), communication, ce qui a bien marché (prototypes figés comme contrat, modules indépendants, tests écrits d'après le contrat), difficultés rencontrées, ce que vous referiez autrement, pistes d'amélioration du programme. **À COMPLÉTER**

---

## 6. Sources et part d'aide humaine ou d'IA

### 6.1 Aide de l'IA (à déclarer précisément)

Une IA a été utilisée dans ce projet : **Claude** (Anthropic), via Claude Code dans l'application Orca, sur le poste d'Arthur Hayot, à sa demande. **À COMPLÉTER** : chaque membre confirme qu'il était d'accord et qu'il a relu et compris le code qui le concerne.

| Travail | Ce que Claude a produit | Qui l'a relu et testé |
|---|---|---|
| Installation | configuration de Git et de GitHub, connexion de Claude à Orca, clone du dépôt | **À COMPLÉTER** |
| `simulation.c` partie 1 + extension 1 | code de `initialiserSimulation`, `caseAccessible`, `deplacer`, `appliquerCommande`, `detecterDechets` et des trois sous-programmes internes | **À COMPLÉTER** |
| `simulation.c` partie 2 + extension 2 | code de `faireApparaitreDechet`, `collecterDechet`, `deposerDechets`, `mettreAJour`, `compterType` ; ajout des champs de statistiques dans `simulation.h` | **À COMPLÉTER** |
| `affichage.c`, extension 2 | lettres, couleurs, ligne de statistiques par type, légende, tableau du bilan (le reste du module est de Marc) | **À COMPLÉTER** |
| Tests | `tests/test_partie1.c`, `tests/test_partie2.c` | **À COMPLÉTER** |
| Documents | logigrammes 7, 8, 10 et 11, graphe d'appels final, mise à jour de `donnees.md` et de `logigrammes.md`, `compiler.bat`, ce modèle de compte rendu | **À COMPLÉTER** |

Le code concerné porte déjà la mention de cette aide dans l'en-tête de `simulation.c` et d'`affichage.c`.
**À COMPLÉTER** : Matteo (`main.c`) et Marc (`affichage.c`) précisent s'ils ont eux-mêmes utilisé une aide (IA ou autre) pour leurs parties ; si non, l'écrire.

### 6.2 Aide humaine

**À COMPLÉTER** : enseignants, camarades extérieurs au groupe, relectures. Si aucune, l'écrire.

### 6.3 Sources documentaires

- Sujet du projet « EcoBots – Protection d'une réserve naturelle » (Projet Informatique 1, ECE ING1, 2026-2027).
- Cours d'informatique ECE : **À COMPLÉTER**, indiquez les chapitres qui ont réellement servi (tableaux à deux dimensions, pointeurs, structures, fichiers `.h` / `.c`…) et retirez cette ligne si vous n'en avez pas utilisé.
- **À COMPLÉTER** : documentation consultée pour la console Windows (`SetConsoleTextAttribute`, `SetConsoleCursorPosition`, `kbhit`, `getch`, `Sleep`) et pour Git / GitHub : titre et lien de chaque page.
- Le parcours en largeur (`retirerZonesIsolees`) est un algorithme classique de parcours de grille avec une file ; il a été réécrit pour ce projet.
