/* ============================================================
   EcoBots - Tests unitaires de la partie 1 du module simulation
   (Arthur Hayot) : initialisation, accessibilite, deplacements,
   commandes, detection.

   Compilation (depuis la racine du depot) :
     gcc -Wall -Wextra -o test_partie1 tests/test_partie1.c src/simulation.c -Isrc
   Execution :
     test_partie1
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "simulation.h"

static int nbTests = 0, nbEchecs = 0;

#define VERIFIER(condition, message) do{ \
    nbTests++; \
    if(!(condition)){ nbEchecs++; printf("  ECHEC : %s\n", message); } \
}while(0)

/* Simulation de test : tout libre, drone en (5,5), robot en (7,7). */
static void preparerTerrainVide(Simulation *sim){
    int l, c, t;
    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++){
            sim->grille[l][c].type = LIBRE;
            sim->grille[l][c].dechet = 0;
            sim->grille[l][c].detecte = 0;
        }
    sim->drone.lig = 5;     sim->drone.col = 5;
    sim->robot.pos.lig = 7; sim->robot.pos.col = 7;
    sim->robot.charge = 0;
    sim->tour = 0;
    sim->nbApparus = sim->nbDetectes = sim->nbCollectes = sim->nbDeposes = 0;
    for(t = 0; t <= NB_TYPES; t++)
        sim->detectesParType[t] = sim->collectesParType[t] = 0;
    sim->enCours = 1;
}

/* Verification INDEPENDANTE : nombre de cases non obstacle atteignables
   depuis (lig, col) en deplacements haut/bas/gauche/droite. */
static int compterAtteignables(const Simulation *sim, int lig, int col){
    int vu[LIGNES][COLONNES];
    int pileL[LIGNES * COLONNES], pileC[LIGNES * COLONNES];
    int sommet = 0, total = 0, l, c, k;
    int dl[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};

    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++)
            vu[l][c] = 0;
    vu[lig][col] = 1;
    pileL[sommet] = lig; pileC[sommet] = col; sommet++;
    while(sommet > 0){
        sommet--;
        l = pileL[sommet]; c = pileC[sommet];
        total++;
        for(k = 0; k < 4; k++){
            int nl = l + dl[k], nc = c + dc[k];
            if(nl >= 0 && nl < LIGNES && nc >= 0 && nc < COLONNES
               && sim->grille[nl][nc].type != OBSTACLE && !vu[nl][nc]){
                vu[nl][nc] = 1;
                pileL[sommet] = nl; pileC[sommet] = nc; sommet++;
            }
        }
    }
    return total;
}

static void testerInitialisation(void){
    Simulation sim;
    int essai, l, c;
    long totalObstacles = 0;
    printf("Test 1 : initialiserSimulation (200 reserves aleatoires)\n");

    for(essai = 0; essai < 200; essai++){
        int nbCentres = 0, nbLibres = 0, nbObstacles = 0, dechets = 0;
        int cLig = -1, cCol = -1, t, statistiquesNulles = 1;
        srand(essai);
        memset(&sim, 0xAB, sizeof sim);   /* valeurs absurdes : l'init doit TOUT ecraser */
        initialiserSimulation(&sim);
        for(t = 0; t <= NB_TYPES; t++)
            if(sim.detectesParType[t] != 0 || sim.collectesParType[t] != 0)
                statistiquesNulles = 0;

        for(l = 0; l < LIGNES; l++)
            for(c = 0; c < COLONNES; c++){
                if(sim.grille[l][c].type == CENTRE){ nbCentres++; cLig = l; cCol = c; }
                else if(sim.grille[l][c].type == OBSTACLE) nbObstacles++;
                else nbLibres++;
                if(sim.grille[l][c].dechet || sim.grille[l][c].detecte) dechets++;
            }
        totalObstacles += nbObstacles;

        VERIFIER(nbCentres == 1, "il doit y avoir exactement un centre de collecte");
        VERIFIER(dechets == 0, "aucun dechet au depart");
        VERIFIER(sim.robot.pos.lig == cLig && sim.robot.pos.col == cCol,
                 "le robot demarre sur le centre");
        VERIFIER(caseAccessible(&sim, sim.drone.lig, sim.drone.col),
                 "le drone demarre sur une case accessible");
        VERIFIER(sim.robot.charge == 0 && sim.tour == 0 && sim.nbApparus == 0
                 && sim.nbDetectes == 0 && sim.nbCollectes == 0 && sim.nbDeposes == 0,
                 "compteurs a zero");
        VERIFIER(statistiquesNulles, "statistiques par type a zero");
        VERIFIER(sim.enCours == 1, "simulation en cours");
        if(nbCentres == 1)
            VERIFIER(compterAtteignables(&sim, cLig, cCol) == nbLibres + nbCentres,
                     "toute case non obstacle est atteignable depuis le centre");
    }
    /* densite moyenne : un peu au-dessus de 15 % car les zones isolees deviennent obstacles */
    {
        double moyenne = 100.0 * totalObstacles / (200.0 * LIGNES * COLONNES);
        printf("  densite moyenne d'obstacles : %.1f %%\n", moyenne);
        VERIFIER(moyenne > 10.0 && moyenne < 25.0, "densite moyenne d'obstacles plausible");
    }
}

static void testerCaseAccessible(void){
    Simulation sim;
    printf("Test 2 : caseAccessible\n");
    preparerTerrainVide(&sim);
    sim.grille[3][4].type = OBSTACLE;
    sim.grille[8][9].type = CENTRE;

    VERIFIER(caseAccessible(&sim, 0, 0) == 1, "coin haut-gauche libre");
    VERIFIER(caseAccessible(&sim, LIGNES - 1, COLONNES - 1) == 1, "coin bas-droit libre");
    VERIFIER(caseAccessible(&sim, -1, 0) == 0, "au-dessus de la grille");
    VERIFIER(caseAccessible(&sim, 0, -1) == 0, "a gauche de la grille");
    VERIFIER(caseAccessible(&sim, LIGNES, 0) == 0, "sous la grille");
    VERIFIER(caseAccessible(&sim, 0, COLONNES) == 0, "a droite de la grille");
    VERIFIER(caseAccessible(&sim, 3, 4) == 0, "un obstacle est infranchissable");
    VERIFIER(caseAccessible(&sim, 8, 9) == 1, "le centre est franchissable");
}

static void testerDeplacer(void){
    Simulation sim;
    Position p;
    printf("Test 3 : deplacer\n");
    preparerTerrainVide(&sim);
    sim.grille[5][6].type = OBSTACLE;

    p.lig = 5; p.col = 5;
    deplacer(&sim, &p, 0, 1);
    VERIFIER(p.lig == 5 && p.col == 5, "refuse d'entrer dans un obstacle");
    deplacer(&sim, &p, 1, 0);
    VERIFIER(p.lig == 6 && p.col == 5, "avance sur une case libre");
    deplacer(&sim, &p, 0, -1);
    VERIFIER(p.lig == 6 && p.col == 4, "avance vers la gauche");

    p.lig = 0; p.col = 0;
    deplacer(&sim, &p, -1, 0);
    VERIFIER(p.lig == 0 && p.col == 0, "ne sort pas par le haut");
    deplacer(&sim, &p, 0, -1);
    VERIFIER(p.lig == 0 && p.col == 0, "ne sort pas par la gauche");

    p.lig = LIGNES - 1; p.col = COLONNES - 1;
    deplacer(&sim, &p, 1, 0);
    VERIFIER(p.lig == LIGNES - 1 && p.col == COLONNES - 1, "ne sort pas par le bas");
    deplacer(&sim, &p, 0, 1);
    VERIFIER(p.lig == LIGNES - 1 && p.col == COLONNES - 1, "ne sort pas par la droite");
}

static void testerCommandes(void){
    Simulation sim;
    printf("Test 4 : appliquerCommande\n");

    preparerTerrainVide(&sim);
    appliquerCommande(&sim, CMD_DRONE_HAUT);
    VERIFIER(sim.drone.lig == 4 && sim.drone.col == 5, "drone haut");
    appliquerCommande(&sim, CMD_DRONE_BAS);
    appliquerCommande(&sim, CMD_DRONE_BAS);
    VERIFIER(sim.drone.lig == 6 && sim.drone.col == 5, "drone bas");
    appliquerCommande(&sim, CMD_DRONE_GAUCHE);
    VERIFIER(sim.drone.lig == 6 && sim.drone.col == 4, "drone gauche");
    appliquerCommande(&sim, CMD_DRONE_DROITE);
    appliquerCommande(&sim, CMD_DRONE_DROITE);
    VERIFIER(sim.drone.lig == 6 && sim.drone.col == 6, "drone droite");
    VERIFIER(sim.robot.pos.lig == 7 && sim.robot.pos.col == 7,
             "les commandes du drone ne bougent pas le robot");

    preparerTerrainVide(&sim);
    appliquerCommande(&sim, CMD_ROBOT_HAUT);
    VERIFIER(sim.robot.pos.lig == 6 && sim.robot.pos.col == 7, "robot haut");
    appliquerCommande(&sim, CMD_ROBOT_BAS);
    appliquerCommande(&sim, CMD_ROBOT_BAS);
    VERIFIER(sim.robot.pos.lig == 8 && sim.robot.pos.col == 7, "robot bas");
    appliquerCommande(&sim, CMD_ROBOT_GAUCHE);
    VERIFIER(sim.robot.pos.lig == 8 && sim.robot.pos.col == 6, "robot gauche");
    appliquerCommande(&sim, CMD_ROBOT_DROITE);
    appliquerCommande(&sim, CMD_ROBOT_DROITE);
    VERIFIER(sim.robot.pos.lig == 8 && sim.robot.pos.col == 8, "robot droite");
    VERIFIER(sim.drone.lig == 5 && sim.drone.col == 5,
             "les commandes du robot ne bougent pas le drone");

    preparerTerrainVide(&sim);
    appliquerCommande(&sim, CMD_AUCUNE);
    VERIFIER(sim.drone.lig == 5 && sim.drone.col == 5 && sim.robot.pos.lig == 7
             && sim.robot.pos.col == 7 && sim.enCours == 1, "CMD_AUCUNE ne change rien");
    appliquerCommande(&sim, 99);
    VERIFIER(sim.enCours == 1, "une commande inconnue est ignoree");
    appliquerCommande(&sim, CMD_QUITTER);
    VERIFIER(sim.enCours == 0, "CMD_QUITTER arrete la simulation");
}

static void testerDetection(void){
    Simulation sim;
    int dl, dc;
    printf("Test 5 : detecterDechets\n");

    /* dechets sur la case du drone et sur ses 8 voisines + un dechet a distance 2 */
    preparerTerrainVide(&sim);
    for(dl = -1; dl <= 1; dl++)
        for(dc = -1; dc <= 1; dc++)
            sim.grille[5 + dl][5 + dc].dechet = 1;
    sim.grille[5][7].dechet = 1;      /* trop loin */
    sim.grille[3][5].dechet = 1;      /* trop loin */
    detecterDechets(&sim);
    VERIFIER(sim.nbDetectes == 9, "9 dechets detectes (case + 8 voisines)");
    VERIFIER(sim.grille[4][4].detecte == 1 && sim.grille[6][6].detecte == 1,
             "les diagonales sont detectees");
    VERIFIER(sim.grille[5][7].detecte == 0 && sim.grille[3][5].detecte == 0,
             "un dechet a distance 2 n'est pas detecte");
    detecterDechets(&sim);
    VERIFIER(sim.nbDetectes == 9, "un dechet deja detecte n'est pas recompte");

    /* le drone avance : le dechet a distance 2 devient voisin */
    appliquerCommande(&sim, CMD_DRONE_DROITE);
    detecterDechets(&sim);
    VERIFIER(sim.grille[5][7].detecte == 1 && sim.nbDetectes == 10,
             "apres un pas, le dechet voisin est detecte");

    /* cases sans dechet : rien n'est marque */
    preparerTerrainVide(&sim);
    detecterDechets(&sim);
    VERIFIER(sim.nbDetectes == 0 && sim.grille[5][5].detecte == 0,
             "aucune detection sans dechet");

    /* coin de la grille : pas de sortie de tableau (a verifier avec -fsanitize) */
    preparerTerrainVide(&sim);
    sim.drone.lig = 0; sim.drone.col = 0;
    sim.grille[0][0].dechet = 1; sim.grille[0][1].dechet = 1;
    sim.grille[1][0].dechet = 1; sim.grille[1][1].dechet = 1;
    detecterDechets(&sim);
    VERIFIER(sim.nbDetectes == 4, "coin haut-gauche : 4 cases detectees");

    preparerTerrainVide(&sim);
    sim.drone.lig = LIGNES - 1; sim.drone.col = COLONNES - 1;
    sim.grille[LIGNES - 1][COLONNES - 1].dechet = 1;
    sim.grille[LIGNES - 2][COLONNES - 2].dechet = 1;
    detecterDechets(&sim);
    VERIFIER(sim.nbDetectes == 2, "coin bas-droit : 2 dechets detectes");
}

int main(){
    testerInitialisation();
    testerCaseAccessible();
    testerDeplacer();
    testerCommandes();
    testerDetection();
    printf("\n%d verification(s), %d echec(s)\n", nbTests, nbEchecs);
    return nbEchecs == 0 ? 0 : 1;
}
