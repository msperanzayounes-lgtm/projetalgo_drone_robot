/* ============================================================
   EcoBots - Module affichage (IHM console)
   Seul module qui affiche et qui lit le clavier.
   Responsable : Marc Ous
   ============================================================ */
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "simulation.h"

/* Affiche la grille : . libre, # obstacle, C centre, * dechet detecte,
   D drone, R robot. Un dechet non detecte reste invisible. */
void afficherReserve(const Simulation *sim);

/* Affiche le tour, la charge du robot, les compteurs et l'aide des touches. */
void afficherInfos(const Simulation *sim);

/* Lit une touche SANS bloquer (kbhit / getch) et retourne le code CMD_...
   correspondant, ou CMD_AUCUNE si aucune touche n'a ete appuyee. */
int lireCommande();

/* Affiche le bilan final (dechets apparus, detectes, collectes, deposes). */
void afficherBilan(const Simulation *sim);

#endif
