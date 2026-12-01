/* ============================================================
   EcoBots - Module simulation (le "moteur" du programme)
   Ce module ne fait AUCUN printf ni lecture clavier :
   il ne manipule que les donnees de la simulation.
     Partie 1 : Arthur Hayot     (reserve, deplacements, detection)
     Partie 2 : Antoine Quaranta (dechets, collecte, depot)
   ============================================================ */
#ifndef SIMULATION_H
#define SIMULATION_H

/* ---------- Constantes ---------- */
#define LIGNES 15
#define COLONNES 30
#define CAPACITE_ROBOT 3        /* nombre maximal de dechets transportes */
#define DELAI_APPARITION 20     /* un dechet apparait tous les 20 tours */
#define DUREE_TOUR 100          /* pause entre deux tours, en ms */

/* Types de case */
#define LIBRE 0
#define OBSTACLE 1
#define CENTRE 2

/* Types de dechet (extension 2) : la valeur est rangee dans Case.dechet */
#define PLASTIQUE 1
#define VERRE 2
#define METAL 3
#define NB_TYPES 3

/* Codes des commandes clavier */
#define CMD_AUCUNE 0
#define CMD_DRONE_HAUT 1
#define CMD_DRONE_BAS 2
#define CMD_DRONE_GAUCHE 3
#define CMD_DRONE_DROITE 4
#define CMD_ROBOT_HAUT 5
#define CMD_ROBOT_BAS 6
#define CMD_ROBOT_GAUCHE 7
#define CMD_ROBOT_DROITE 8
#define CMD_QUITTER 9

/* ---------- Structures ---------- */
typedef struct {
    int type;          /* LIBRE, OBSTACLE ou CENTRE */
    int dechet;        /* 0 : aucun dechet ; sinon son type (PLASTIQUE, VERRE ou METAL) */
    int detecte;       /* 1 si le dechet a ete detecte par le drone */
} Case;

typedef struct {
    int lig;
    int col;
} Position;

typedef struct {
    Position pos;
    int charge;        /* nombre de dechets transportes */
} Robot;

typedef struct {
    Case grille[LIGNES][COLONNES];
    Position drone;
    Robot robot;
    int tour, nbApparus, nbDetectes, nbCollectes, nbDeposes;
    int detectesParType[NB_TYPES + 1];   /* statistiques par type, indices 1 a NB_TYPES */
    int collectesParType[NB_TYPES + 1];
    int enCours;       /* 1 tant que l'utilisateur n'a pas quitte */
} Simulation;

/* ================= Partie 1 : Arthur ================= */

/* Initialise la reserve, les positions de depart et les compteurs. */
void initialiserSimulation(Simulation *sim);

/* Retourne 1 si la case est dans la grille et n'est pas un obstacle, 0 sinon. */
int caseAccessible(const Simulation *sim, int lig, int col);

/* Deplace la position pointee de (dLig, dCol) si la case visee est accessible. */
void deplacer(const Simulation *sim, Position *pos, int dLig, int dCol);

/* Execute une commande : deplacement du drone ou du robot, ou quitter. */
void appliquerCommande(Simulation *sim, int commande);

/* Marque les dechets presents sur la case du drone et ses 8 voisines. */
void detecterDechets(Simulation *sim);

/* ================= Partie 2 : Antoine ================= */

/* Pose un dechet (de type tire au hasard) sur une case libre tiree au hasard. */
void faireApparaitreDechet(Simulation *sim);

/* Le robot ramasse le dechet detecte sous lui, s'il lui reste de la place. */
void collecterDechet(Simulation *sim);

/* Sur le centre de collecte, le robot depose tout son chargement. */
void deposerDechets(Simulation *sim);

/* Regles d'un tour : detection, collecte, depot, apparition. */
void mettreAJour(Simulation *sim);

#endif
