/* ============================================================
   EcoBots - Module affichage
   VERSION PROVISOIRE : fonctions minimales pour que le projet
   compile et tourne. A completer par Marc.
   ============================================================ */
#include <stdio.h>
#include "affichage.h"

void afficherReserve(const Simulation *sim){
    /* A COMPLETER (Marc) : double boucle sur la grille, symboles, couleurs. */
    (void)sim;
}

void afficherInfos(const Simulation *sim){
    /* A COMPLETER (Marc) */
    printf("Tour %d\n", sim->tour);
}

int lireCommande(){
    /* A COMPLETER (Marc) : kbhit() / getch() de <conio.h>.
       Provisoire : on quitte tout de suite, pour tester que tout s'enchaine. */
    return CMD_QUITTER;
}

void afficherBilan(const Simulation *sim){
    /* A COMPLETER (Marc) */
    printf("Fin de la simulation apres %d tour(s).\n", sim->tour);
}
