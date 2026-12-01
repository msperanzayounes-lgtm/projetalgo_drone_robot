/* ============================================================
   EcoBots - Module simulation
   Partie 1 (Arthur Hayot) : reserve, deplacements, detection
                             + extension 1 : reserve aleatoire
   Partie 2 (Antoine Quaranta) : dechets, collecte, depot, tour
                             + extension 2 : types de dechets et statistiques
   Aide de l'IA : les deux parties ont ete ecrites avec l'aide de
   Claude (IA), a la demande des membres de l'equipe, puis relues
   par eux. A declarer dans le compte rendu (sources et aide).
   ============================================================ */
#include <stdlib.h>
#include "simulation.h"

/* ---------- Extension 1 : reserve aleatoire ---------- */
#define DENSITE_OBSTACLES 15   /* % de cases obstacles tirees au hasard */

/* ---------- Sous-programmes internes (static : prives a ce fichier) ---------- */

/* Met toutes les cases a LIBRE, sans dechet, et remet les compteurs a 0. */
static void viderSimulation(Simulation *sim){
    int l, c, t;
    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++){
            sim->grille[l][c].type = LIBRE;
            sim->grille[l][c].dechet = 0;
            sim->grille[l][c].detecte = 0;
        }
    sim->robot.charge = 0;
    sim->tour = 0;
    sim->nbApparus = 0;
    sim->nbDetectes = 0;
    sim->nbCollectes = 0;
    sim->nbDeposes = 0;
    for(t = 0; t <= NB_TYPES; t++){      /* extension 2 : statistiques par type */
        sim->detectesParType[t] = 0;
        sim->collectesParType[t] = 0;
    }
    sim->enCours = 1;
}

/* Extension 2 : ajoute 1 a la statistique d'un type de dechet
   (un type hors de 1..NB_TYPES est ignore : jamais d'ecriture hors tableau). */
static void compterType(int statistiques[], int type){
    if(type >= 1 && type <= NB_TYPES)
        statistiques[type]++;
}

/* Tire les obstacles au hasard, puis pose le centre de collecte.
   Le carre 3x3 autour du centre est garanti libre : c'est la que
   partent le drone et le robot. */
static void genererReserve(Simulation *sim, Position centre){
    int l, c;
    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++)
            if(rand() % 100 < DENSITE_OBSTACLES)
                sim->grille[l][c].type = OBSTACLE;

    for(l = centre.lig - 1; l <= centre.lig + 1; l++)
        for(c = centre.col - 1; c <= centre.col + 1; c++)
            sim->grille[l][c].type = LIBRE;
    sim->grille[centre.lig][centre.col].type = CENTRE;
}

/* Parcours en largeur depuis le centre : toute case non obstacle que
   le robot ne peut pas atteindre est transformee en obstacle. Ainsi
   un dechet n'apparait jamais dans une zone fermee. */
static void retirerZonesIsolees(Simulation *sim, Position centre){
    static const int dLig[4] = {-1, 1, 0, 0};
    static const int dCol[4] = {0, 0, -1, 1};
    int visite[LIGNES][COLONNES];
    Position file[LIGNES * COLONNES];
    int debut = 0, fin = 0;
    int l, c, k;
    Position p;

    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++)
            visite[l][c] = 0;

    visite[centre.lig][centre.col] = 1;
    file[fin++] = centre;
    while(debut < fin){
        p = file[debut++];
        for(k = 0; k < 4; k++){
            l = p.lig + dLig[k];
            c = p.col + dCol[k];
            if(caseAccessible(sim, l, c) && !visite[l][c]){
                visite[l][c] = 1;
                file[fin].lig = l;
                file[fin].col = c;
                fin++;
            }
        }
    }

    for(l = 0; l < LIGNES; l++)
        for(c = 0; c < COLONNES; c++)
            if(!visite[l][c])
                sim->grille[l][c].type = OBSTACLE;
}

/* ================= Partie 1 : Arthur ================= */

void initialiserSimulation(Simulation *sim){
    Position centre;

    viderSimulation(sim);

    /* centre de collecte tire au hasard, a l'interieur de la grille
       pour que le carre 3x3 qui l'entoure existe toujours */
    centre.lig = 1 + rand() % (LIGNES - 2);
    centre.col = 1 + rand() % (COLONNES - 2);

    genererReserve(sim, centre);
    retirerZonesIsolees(sim, centre);

    /* le robot demarre sur le centre, le drone juste au-dessus */
    sim->robot.pos = centre;
    sim->drone.lig = centre.lig - 1;
    sim->drone.col = centre.col;
}

int caseAccessible(const Simulation *sim, int lig, int col){
    if(lig < 0 || lig >= LIGNES || col < 0 || col >= COLONNES)
        return 0;
    return sim->grille[lig][col].type != OBSTACLE;
}

void deplacer(const Simulation *sim, Position *pos, int dLig, int dCol){
    int lig = pos->lig + dLig;
    int col = pos->col + dCol;
    if(caseAccessible(sim, lig, col)){
        pos->lig = lig;
        pos->col = col;
    }
}

void appliquerCommande(Simulation *sim, int commande){
    switch(commande){
        case CMD_DRONE_HAUT:    deplacer(sim, &sim->drone, -1, 0); break;
        case CMD_DRONE_BAS:     deplacer(sim, &sim->drone, 1, 0);  break;
        case CMD_DRONE_GAUCHE:  deplacer(sim, &sim->drone, 0, -1); break;
        case CMD_DRONE_DROITE:  deplacer(sim, &sim->drone, 0, 1);  break;
        case CMD_ROBOT_HAUT:    deplacer(sim, &sim->robot.pos, -1, 0); break;
        case CMD_ROBOT_BAS:     deplacer(sim, &sim->robot.pos, 1, 0);  break;
        case CMD_ROBOT_GAUCHE:  deplacer(sim, &sim->robot.pos, 0, -1); break;
        case CMD_ROBOT_DROITE:  deplacer(sim, &sim->robot.pos, 0, 1);  break;
        case CMD_QUITTER:       sim->enCours = 0; break;
        default: break;         /* CMD_AUCUNE : rien a faire */
    }
}

void detecterDechets(Simulation *sim){
    int l, c;
    Case *cas;
    for(l = sim->drone.lig - 1; l <= sim->drone.lig + 1; l++)
        for(c = sim->drone.col - 1; c <= sim->drone.col + 1; c++){
            if(l < 0 || l >= LIGNES || c < 0 || c >= COLONNES)
                continue;       /* voisine hors de la grille */
            cas = &sim->grille[l][c];
            if(cas->dechet != 0 && !cas->detecte){
                cas->detecte = 1;
                sim->nbDetectes++;
                compterType(sim->detectesParType, cas->dechet);
            }
        }
}

/* ================= Partie 2 : Antoine ================= */

#define ESSAIS_MAX 1000        /* tirages maximaux pour trouver une case libre */

void faireApparaitreDechet(Simulation *sim){
    int essais, lig, col, trouve = 0;

    /* tirage au hasard jusqu'a une case libre, sans dechet, sans robot dessus */
    for(essais = 0; essais < ESSAIS_MAX && !trouve; essais++){
        lig = rand() % LIGNES;
        col = rand() % COLONNES;
        if(sim->grille[lig][col].type == LIBRE
           && sim->grille[lig][col].dechet == 0
           && !(lig == sim->robot.pos.lig && col == sim->robot.pos.col))
            trouve = 1;
    }
    if(trouve){
        /* extension 2 : le type est tire au hasard parmi PLASTIQUE, VERRE, METAL */
        sim->grille[lig][col].dechet = 1 + rand() % NB_TYPES;
        sim->grille[lig][col].detecte = 0;
        sim->nbApparus++;
    }
}

void collecterDechet(Simulation *sim){
    Case *cas = &sim->grille[sim->robot.pos.lig][sim->robot.pos.col];

    /* il faut un dechet DETECTE sous le robot et une place libre dans sa soute */
    if(cas->dechet != 0 && cas->detecte && sim->robot.charge < CAPACITE_ROBOT){
        compterType(sim->collectesParType, cas->dechet);   /* avant d'effacer le type */
        cas->dechet = 0;
        cas->detecte = 0;
        sim->robot.charge++;
        sim->nbCollectes++;
    }
}

void deposerDechets(Simulation *sim){
    const Case *cas = &sim->grille[sim->robot.pos.lig][sim->robot.pos.col];

    if(cas->type == CENTRE && sim->robot.charge > 0){
        sim->nbDeposes += sim->robot.charge;
        sim->robot.charge = 0;
    }
}

void mettreAJour(Simulation *sim){
    detecterDechets(sim);
    collecterDechet(sim);
    deposerDechets(sim);

    sim->tour++;
    if(sim->tour % DELAI_APPARITION == 0)
        faireApparaitreDechet(sim);
}
