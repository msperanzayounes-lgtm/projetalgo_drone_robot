/* ============================================================
   EcoBots - Programme principal
   Responsable : Matteo Speranza Younes
   Le main ne fait qu'enchainer les appels aux deux modules :
   toute la logique est dans simulation.c, tout l'affichage
   et le clavier dans affichage.c.
   ============================================================ */
#include <stdlib.h>
#include <time.h>
#include <windows.h>        /* Sleep */
#include "simulation.h"
#include "affichage.h"

int main(){
    Simulation sim;         /* toutes les donnees, PAS de variable globale */
    int commande;

    srand(time(NULL));      /* une seule fois, au debut */
    initialiserSimulation(&sim);
    afficherReserve(&sim);
    afficherInfos(&sim);

    /* Boucle de simulation : un tour toutes les DUREE_TOUR ms */
    while(sim.enCours){
        commande = lireCommande();           /* CMD_AUCUNE si pas de touche */
        appliquerCommande(&sim, commande);   /* deplacer drone/robot ou quitter */
        mettreAJour(&sim);                   /* detection, collecte, depot, apparition */
        afficherReserve(&sim);
        afficherInfos(&sim);
        Sleep(DUREE_TOUR);
    }

    afficherBilan(&sim);
    return 0;
}
