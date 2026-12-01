/* ============================================================
   EcoBots - Tests de la partie 2 du module simulation
   (partie d'Antoine Quaranta) : apparition, collecte, depot,
   regles d'un tour.

   Ces tests sont ecrits d'apres le CONTRAT (simulation.h et les
   logigrammes 4 et 5). Tant que les fonctions sont provisoires
   (vides), ils echouent : chaque echec indique ce qu'il reste a
   coder. Ils ne contiennent aucune ligne du code d'Antoine.

   Compilation (depuis la racine du depot) :
     gcc -Wall -Wextra -o test_partie2 tests/test_partie2.c src/simulation.c -Isrc
   Execution :
     test_partie2
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include "simulation.h"

static int nbTests = 0, nbEchecs = 0;

#define VERIFIER(condition, message) do{ \
    nbTests++; \
    if(!(condition)){ nbEchecs++; printf("  ECHEC : %s\n", message); } \
}while(0)

/* Terrain de test : tout libre, drone en (5,5), robot en (7,7), centre en (2,2). */
static void preparerTerrain(Simulation *sim){
    int l, c;
    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++){
            sim->grille[l][c].type = LIBRE;
            sim->grille[l][c].dechet = 0;
            sim->grille[l][c].detecte = 0;
        }
    sim->grille[2][2].type = CENTRE;
    sim->drone.lig = 5;     sim->drone.col = 5;
    sim->robot.pos.lig = 7; sim->robot.pos.col = 7;
    sim->robot.charge = 0;
    sim->tour = 0;
    sim->nbApparus = sim->nbDetectes = sim->nbCollectes = sim->nbDeposes = 0;
    sim->enCours = 1;
}

static int compterDechets(const Simulation *sim){
    int l, c, total = 0;
    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++)
            if(sim->grille[l][c].dechet)
                total++;
    return total;
}

static void testerApparition(void){
    Simulation sim;
    int essai, l, c, nbMauvaises;
    printf("Test 1 : faireApparaitreDechet\n");

    preparerTerrain(&sim);
    faireApparaitreDechet(&sim);
    VERIFIER(compterDechets(&sim) == 1, "un appel pose exactement un dechet");
    VERIFIER(sim.nbApparus == 1, "nbApparus passe a 1");

    /* le dechet n'est jamais pose sur un obstacle, le centre ou le robot */
    preparerTerrain(&sim);
    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++)
            if((l + c) % 3 == 0 && !(l == 2 && c == 2))
                sim.grille[l][c].type = OBSTACLE;
    sim.robot.pos.lig = 7; sim.robot.pos.col = 8;      /* case libre : (7+8)%3 == 0 -> on la libere */
    sim.grille[7][8].type = LIBRE;
    nbMauvaises = 0;
    for(essai = 0; essai < 300; essai++){
        faireApparaitreDechet(&sim);
        for(l = 0; l < LIGNES; l++)
            for(c = 0; c < COLONNES; c++)
                if(sim.grille[l][c].dechet){
                    if(sim.grille[l][c].type != LIBRE) nbMauvaises++;
                    if(l == sim.robot.pos.lig && c == sim.robot.pos.col) nbMauvaises++;
                }
    }
    VERIFIER(nbMauvaises == 0, "jamais de dechet sur un obstacle, le centre ou le robot");
    VERIFIER(sim.nbApparus == compterDechets(&sim),
             "nbApparus correspond au nombre de dechets presents");

    /* le dechet n'ecrase pas un dechet deja present */
    preparerTerrain(&sim);
    for(essai = 0; essai < 50; essai++)
        faireApparaitreDechet(&sim);
    VERIFIER(compterDechets(&sim) == 50, "50 appels = 50 dechets distincts");

    /* plus aucune case libre : l'appel doit se terminer sans rien poser */
    preparerTerrain(&sim);
    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++)
            if(!(l == 2 && c == 2))
                sim.grille[l][c].type = OBSTACLE;
    faireApparaitreDechet(&sim);
    VERIFIER(compterDechets(&sim) == 0 && sim.nbApparus == 0,
             "aucune case libre : rien n'est pose et l'appel se termine");
}

static void testerCollecte(void){
    Simulation sim;
    printf("Test 2 : collecterDechet\n");

    /* dechet detecte sous le robot : il est ramasse */
    preparerTerrain(&sim);
    sim.grille[7][7].dechet = 1; sim.grille[7][7].detecte = 1;
    collecterDechet(&sim);
    VERIFIER(sim.grille[7][7].dechet == 0, "le dechet disparait de la grille");
    VERIFIER(sim.grille[7][7].detecte == 0, "la case n'est plus marquee detectee");
    VERIFIER(sim.robot.charge == 1, "la charge du robot augmente de 1");
    VERIFIER(sim.nbCollectes == 1, "nbCollectes augmente de 1");

    /* dechet NON detecte : invisible, donc pas ramasse */
    preparerTerrain(&sim);
    sim.grille[7][7].dechet = 1; sim.grille[7][7].detecte = 0;
    collecterDechet(&sim);
    VERIFIER(sim.grille[7][7].dechet == 1 && sim.robot.charge == 0 && sim.nbCollectes == 0,
             "un dechet non detecte n'est pas ramasse");

    /* pas de dechet sous le robot */
    preparerTerrain(&sim);
    sim.grille[7][8].dechet = 1; sim.grille[7][8].detecte = 1;
    collecterDechet(&sim);
    VERIFIER(sim.robot.charge == 0 && sim.nbCollectes == 0 && sim.grille[7][8].dechet == 1,
             "un dechet sur une autre case n'est pas ramasse");

    /* robot plein */
    preparerTerrain(&sim);
    sim.robot.charge = CAPACITE_ROBOT;
    sim.grille[7][7].dechet = 1; sim.grille[7][7].detecte = 1;
    collecterDechet(&sim);
    VERIFIER(sim.robot.charge == CAPACITE_ROBOT && sim.grille[7][7].dechet == 1
             && sim.nbCollectes == 0, "robot plein : le dechet reste sur la case");

    /* derniere place disponible */
    preparerTerrain(&sim);
    sim.robot.charge = CAPACITE_ROBOT - 1;
    sim.grille[7][7].dechet = 1; sim.grille[7][7].detecte = 1;
    collecterDechet(&sim);
    VERIFIER(sim.robot.charge == CAPACITE_ROBOT && sim.nbCollectes == 1,
             "il reste une place : le dechet est ramasse");
}

static void testerDepot(void){
    Simulation sim;
    printf("Test 3 : deposerDechets\n");

    /* sur le centre : tout est depose */
    preparerTerrain(&sim);
    sim.robot.pos.lig = 2; sim.robot.pos.col = 2;
    sim.robot.charge = 3;
    deposerDechets(&sim);
    VERIFIER(sim.robot.charge == 0, "le robot est vide apres le depot");
    VERIFIER(sim.nbDeposes == 3, "nbDeposes augmente du nombre de dechets deposes");

    /* depots successifs : les compteurs se cumulent */
    sim.robot.charge = 2;
    deposerDechets(&sim);
    VERIFIER(sim.nbDeposes == 5, "les depots se cumulent");

    /* sur le centre mais a vide */
    preparerTerrain(&sim);
    sim.robot.pos.lig = 2; sim.robot.pos.col = 2;
    deposerDechets(&sim);
    VERIFIER(sim.nbDeposes == 0 && sim.robot.charge == 0, "robot vide : rien ne change");

    /* hors du centre : rien ne se passe */
    preparerTerrain(&sim);
    sim.robot.charge = 2;
    deposerDechets(&sim);
    VERIFIER(sim.robot.charge == 2 && sim.nbDeposes == 0,
             "hors du centre de collecte : pas de depot");
}

static void testerMiseAJour(void){
    Simulation sim;
    int t;
    printf("Test 4 : mettreAJour (regles d'un tour)\n");

    /* le compteur de tours avance */
    preparerTerrain(&sim);
    mettreAJour(&sim);
    VERIFIER(sim.tour == 1, "tour augmente de 1 a chaque appel");

    /* un dechet apparait tous les DELAI_APPARITION tours */
    preparerTerrain(&sim);
    for(t = 0; t < 5 * DELAI_APPARITION; t++)
        mettreAJour(&sim);
    VERIFIER(sim.nbApparus == 5, "5 apparitions en 5 x DELAI_APPARITION tours");

    preparerTerrain(&sim);
    for(t = 0; t < DELAI_APPARITION - 1; t++)
        mettreAJour(&sim);
    VERIFIER(sim.nbApparus == 0, "pas d'apparition avant DELAI_APPARITION tours");

    /* le drone detecte les dechets voisins pendant le tour */
    preparerTerrain(&sim);
    sim.grille[5][6].dechet = 1;                      /* voisin du drone en (5,5) */
    mettreAJour(&sim);
    VERIFIER(sim.grille[5][6].detecte == 1 && sim.nbDetectes >= 1,
             "un dechet voisin du drone est detecte pendant le tour");

    /* chaine complete : detection puis collecte quand le robot est dessus */
    preparerTerrain(&sim);
    sim.drone.lig = 7; sim.drone.col = 8;
    sim.grille[7][7].dechet = 1;                      /* sous le robot, voisin du drone */
    mettreAJour(&sim);
    mettreAJour(&sim);
    VERIFIER(sim.nbCollectes == 1 && sim.robot.charge == 1,
             "detecte puis ramasse par le robot qui est dessus");

    /* depot automatique sur le centre */
    preparerTerrain(&sim);
    sim.robot.pos.lig = 2; sim.robot.pos.col = 2;
    sim.robot.charge = 2;
    mettreAJour(&sim);
    VERIFIER(sim.robot.charge == 0 && sim.nbDeposes == 2,
             "le robot sur le centre depose son chargement pendant le tour");
}

int main(){
    srand(12345);
    testerApparition();
    testerCollecte();
    testerDepot();
    testerMiseAJour();
    printf("\n%d verification(s), %d echec(s)\n", nbTests, nbEchecs);
    return nbEchecs == 0 ? 0 : 1;
}
