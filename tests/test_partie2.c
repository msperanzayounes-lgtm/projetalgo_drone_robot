/* ============================================================
   EcoBots - Tests de la partie 2 du module simulation
   (partie d'Antoine Quaranta) : apparition, collecte, depot,
   regles d'un tour, puis extension 2 (types de dechets et
   statistiques) et parties completes sans affichage.

   Ces tests sont ecrits d'apres le CONTRAT (simulation.h et les
   logigrammes 4 et 5) : ils verifient ce que le programme doit
   faire, pas comment il le fait. Chaque echec affiche ce qui ne
   respecte pas le contrat.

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
    int l, c, t;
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
    for(t = 0; t <= NB_TYPES; t++)
        sim->detectesParType[t] = sim->collectesParType[t] = 0;
    sim->enCours = 1;
}

/* Somme des cases 1 a NB_TYPES d'un tableau de statistiques. */
static int sommeTypes(const int statistiques[]){
    int t, somme = 0;
    for(t = 1; t <= NB_TYPES; t++)
        somme += statistiques[t];
    return somme;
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

/* ---------- Extension 2 : types de dechets et statistiques ---------- */
static void testerTypes(void){
    Simulation sim;
    int essai, l, c, t, nbHorsType, pose;
    int parType[NB_TYPES + 1];
    printf("Test 5 : extension 2 (types de dechets et statistiques)\n");

    /* l'apparition tire un type valide, et les trois types apparaissent */
    preparerTerrain(&sim);
    for(essai = 0; essai < 300; essai++)
        faireApparaitreDechet(&sim);
    for(t = 0; t <= NB_TYPES; t++)
        parType[t] = 0;
    nbHorsType = 0;
    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++){
            int d = sim.grille[l][c].dechet;
            if(d < 0 || d > NB_TYPES) nbHorsType++;
            else parType[d]++;
        }
    VERIFIER(nbHorsType == 0, "chaque dechet pose a un type entre 1 et NB_TYPES");
    VERIFIER(parType[PLASTIQUE] > 50 && parType[VERRE] > 50 && parType[METAL] > 50,
             "les trois types apparaissent, tires au hasard (plus de 50 sur 300 chacun)");
    pose = parType[PLASTIQUE] + parType[VERRE] + parType[METAL];
    VERIFIER(pose == 300 && sim.nbApparus == 300, "300 apparitions = 300 dechets types");

    /* detection : un compteur par type, sans double comptage */
    preparerTerrain(&sim);
    sim.grille[5][6].dechet = PLASTIQUE;      /* voisins du drone en (5,5) */
    sim.grille[4][5].dechet = VERRE;
    sim.grille[4][4].dechet = VERRE;
    sim.grille[6][5].dechet = METAL;
    sim.grille[5][8].dechet = METAL;          /* trop loin : non detecte */
    detecterDechets(&sim);
    VERIFIER(sim.detectesParType[PLASTIQUE] == 1, "1 plastique detecte");
    VERIFIER(sim.detectesParType[VERRE] == 2, "2 verres detectes");
    VERIFIER(sim.detectesParType[METAL] == 1, "1 metal detecte (celui a distance 3 est ignore)");
    VERIFIER(sim.nbDetectes == 4 && sommeTypes(sim.detectesParType) == sim.nbDetectes,
             "la somme des detectes par type vaut nbDetectes");
    detecterDechets(&sim);
    VERIFIER(sim.detectesParType[VERRE] == 2 && sommeTypes(sim.detectesParType) == 4,
             "un dechet deja detecte n'est pas recompte dans son type");
    VERIFIER(sim.detectesParType[0] == 0 && sim.collectesParType[0] == 0,
             "la case 0 des statistiques (aucun dechet) reste a 0");

    /* collecte : le type est compte avant que la case soit videe */
    preparerTerrain(&sim);
    sim.grille[7][7].dechet = METAL; sim.grille[7][7].detecte = 1;
    collecterDechet(&sim);
    VERIFIER(sim.collectesParType[METAL] == 1 && sim.collectesParType[PLASTIQUE] == 0
             && sim.collectesParType[VERRE] == 0, "un metal ramasse est compte dans METAL");
    sim.robot.pos.lig = 7; sim.robot.pos.col = 8;
    sim.grille[7][8].dechet = VERRE; sim.grille[7][8].detecte = 1;
    collecterDechet(&sim);
    sim.robot.pos.lig = 7; sim.robot.pos.col = 9;
    sim.grille[7][9].dechet = PLASTIQUE; sim.grille[7][9].detecte = 1;
    collecterDechet(&sim);
    VERIFIER(sim.collectesParType[PLASTIQUE] == 1 && sim.collectesParType[VERRE] == 1
             && sim.collectesParType[METAL] == 1 && sim.nbCollectes == 3,
             "un dechet de chaque type ramasse : 1 / 1 / 1");
    sim.robot.pos.lig = 7; sim.robot.pos.col = 10;       /* robot plein (3 dechets) */
    sim.grille[7][10].dechet = VERRE; sim.grille[7][10].detecte = 1;
    collecterDechet(&sim);
    VERIFIER(sim.collectesParType[VERRE] == 1 && sim.grille[7][10].dechet == VERRE,
             "robot plein : le type n'est pas compte et le dechet reste");

    /* un dechet non detecte n'est ni ramasse ni compte */
    preparerTerrain(&sim);
    sim.grille[7][7].dechet = VERRE; sim.grille[7][7].detecte = 0;
    collecterDechet(&sim);
    VERIFIER(sommeTypes(sim.collectesParType) == 0, "dechet non detecte : aucune statistique");

    /* chaine complete d'un tour : detection puis collecte, type par type */
    preparerTerrain(&sim);
    sim.drone.lig = 7; sim.drone.col = 8;
    sim.grille[7][7].dechet = VERRE;
    mettreAJour(&sim);
    mettreAJour(&sim);
    VERIFIER(sim.detectesParType[VERRE] == 1 && sim.collectesParType[VERRE] == 1
             && sim.detectesParType[PLASTIQUE] == 0 && sim.collectesParType[METAL] == 0,
             "detecte puis ramasse : les statistiques du bon type augmentent");

    /* le depot ne touche pas aux statistiques par type */
    sim.robot.pos.lig = 2; sim.robot.pos.col = 2;
    mettreAJour(&sim);
    VERIFIER(sim.nbDeposes == 1 && sim.collectesParType[VERRE] == 1,
             "le depot au centre ne modifie pas les statistiques par type");

    /* protection : un type invalide est ignore dans les statistiques, sans ecrire hors tableau */
    preparerTerrain(&sim);
    sim.grille[5][6].dechet = NB_TYPES + 5;
    sim.grille[6][5].dechet = -1;
    detecterDechets(&sim);
    VERIFIER(sim.nbDetectes == 2 && sommeTypes(sim.detectesParType) == 0,
             "un type invalide est compte dans nbDetectes mais jamais dans un tableau par type");
    VERIFIER(sim.enCours == 1 && sim.nbDeposes == 0 && sim.nbCollectes == 0
             && sim.detectesParType[0] == 0,
             "un type invalide n'ecrit pas hors du tableau (les donnees voisines restent intactes)");
}

/* ---------- Parties completes sans affichage : invariants a chaque tour ---------- */
static void testerParties(void){
    Simulation sim;
    int partie, t, l, c, k, erreurs = 0, nbDeposes = 0;
    printf("Test 6 : 30 parties de 3000 tours avec commandes aleatoires\n");

    for(partie = 0; partie < 30; partie++){
        srand(1000 + partie);
        initialiserSimulation(&sim);
        for(t = 0; t < 3000; t++){
            int presents = 0, mauvaisTypes = 0;
            appliquerCommande(&sim, rand() % CMD_QUITTER);   /* toutes sauf CMD_QUITTER */
            if(t % 3 == 0)
                sim.drone = sim.robot.pos;           /* le drone aide le robot : la chaine est testee */
            mettreAJour(&sim);

            for(l = 0; l < LIGNES; l++)
                for(c = 0; c < COLONNES; c++){
                    int d = sim.grille[l][c].dechet;
                    if(d != 0) presents++;
                    if(d < 0 || d > NB_TYPES) mauvaisTypes++;
                    if(sim.grille[l][c].detecte && d == 0) erreurs++;
                    if(d != 0 && sim.grille[l][c].type != LIBRE) erreurs++;
                }
            if(mauvaisTypes != 0) erreurs++;
            if(sim.nbApparus != presents + sim.nbCollectes) erreurs++;       /* rien ne disparait */
            if(sim.nbCollectes != sim.nbDeposes + sim.robot.charge) erreurs++;
            if(sim.robot.charge < 0 || sim.robot.charge > CAPACITE_ROBOT) erreurs++;
            if(sommeTypes(sim.detectesParType) != sim.nbDetectes) erreurs++;
            if(sommeTypes(sim.collectesParType) != sim.nbCollectes) erreurs++;
            for(k = 1; k <= NB_TYPES; k++)
                if(sim.collectesParType[k] > sim.detectesParType[k]) erreurs++;
            if(!caseAccessible(&sim, sim.drone.lig, sim.drone.col)) erreurs++;
            if(!caseAccessible(&sim, sim.robot.pos.lig, sim.robot.pos.col)) erreurs++;
        }
        nbDeposes += sim.nbDeposes;
    }
    VERIFIER(erreurs == 0, "tous les invariants sont respectes a chaque tour");
    VERIFIER(nbDeposes > 0, "des dechets sont bien deposes au centre pendant les parties");
    printf("  %d dechets deposes au total sur les 30 parties\n", nbDeposes);
}

int main(){
    srand(12345);
    testerApparition();
    testerCollecte();
    testerDepot();
    testerMiseAJour();
    testerTypes();
    testerParties();
    printf("\n%d verification(s), %d echec(s)\n", nbTests, nbEchecs);
    return nbEchecs == 0 ? 0 : 1;
}
