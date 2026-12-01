/* ============================================================
   EcoBots - Module affichage (IHM console)
   Seul module qui affiche et qui lit le clavier.
   Responsable : Marc Ous
   ============================================================ */
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "simulation.h"

/* Affiche la grille : . libre, # obstacle, C centre, D drone, R robot,
   et un dechet detecte sous la lettre de son type (P plastique, V verre,
   M metal). Un dechet non detecte reste invisible. */
void afficherReserve(const Simulation *sim);

/* Affiche le tour, la charge du robot, les compteurs (dont ceux par type
   de dechet), l'aide des touches et la legende. */
void afficherInfos(const Simulation *sim);

/* Lit une touche SANS bloquer (kbhit / getch) et retourne le code CMD_...
   correspondant, ou CMD_AUCUNE si aucune touche n'a ete appuyee. */
int lireCommande();

/* Affiche le bilan final (dechets apparus, detectes, collectes, deposes,
   puis les statistiques detectes/collectes pour chaque type). */
void afficherBilan(const Simulation *sim);

#endif
