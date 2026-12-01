/* ============================================================
   EcoBots - Module simulation
   VERSION PROVISOIRE : les fonctions sont vides pour que le
   projet compile. Chacun remplace le corps de SES fonctions.
   ============================================================ */
#include <stdlib.h>
#include "simulation.h"

/* ================= Partie 1 : Arthur ================= */

void initialiserSimulation(Simulation *sim){
    /* A COMPLETER (Arthur) : reserve 15x30, obstacles, centre, positions.
       Provisoire : tout libre, compteurs a 0, simulation en cours. */
    int l, c;
    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++){
            sim->grille[l][c].type = LIBRE;
            sim->grille[l][c].dechet = 0;
            sim->grille[l][c].detecte = 0;
        }
    sim->drone.lig = 0;      sim->drone.col = 0;
    sim->robot.pos.lig = 1;  sim->robot.pos.col = 0;
    sim->robot.charge = 0;
    sim->tour = 0;
    sim->nbApparus = 0; sim->nbDetectes = 0;
    sim->nbCollectes = 0; sim->nbDeposes = 0;
    sim->enCours = 1;
}

int caseAccessible(const Simulation *sim, int lig, int col){
    /* A COMPLETER (Arthur) */
    (void)sim; (void)lig; (void)col;
    return 0;
}

void deplacer(const Simulation *sim, Position *pos, int dLig, int dCol){
    /* A COMPLETER (Arthur) */
    (void)sim; (void)pos; (void)dLig; (void)dCol;
}

void appliquerCommande(Simulation *sim, int commande){
    /* A COMPLETER (Arthur) : un switch sur la commande.
       Provisoire : seule la commande QUITTER est geree. */
    if(commande == CMD_QUITTER)
        sim->enCours = 0;
}

void detecterDechets(Simulation *sim){
    /* A COMPLETER (Arthur) */
    (void)sim;
}

/* ================= Partie 2 : Antoine ================= */

void faireApparaitreDechet(Simulation *sim){
    /* A COMPLETER (Antoine) */
    (void)sim;
}

void collecterDechet(Simulation *sim){
    /* A COMPLETER (Antoine) */
    (void)sim;
}

void deposerDechets(Simulation *sim){
    /* A COMPLETER (Antoine) */
    (void)sim;
}

void mettreAJour(Simulation *sim){
    /* A COMPLETER (Antoine) : detection, collecte, depot, apparition.
       Provisoire : on compte seulement les tours. */
    sim->tour++;
}
