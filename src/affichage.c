/* ============================================================
   EcoBots - Module affichage (IHM console Windows)
   Responsable : Marc Ous
   C'est le SEUL module qui affiche et qui lit le clavier.
   Outils Windows utilises :
     - <conio.h>   : kbhit() et getch() pour lire le clavier
                     sans bloquer le programme
     - <windows.h> : couleurs et position du curseur
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio.h>
#include <windows.h>
#include "affichage.h"

/* ---------- Codes couleur de la console Windows ---------- */
#define GRIS 8
#define VERT 10
#define CYAN 11
#define ROUGE 12
#define MAGENTA 13
#define JAUNE 14
#define BLANC 15

/* ---------- Sous-programmes internes au module ---------- */

/* Change la couleur du texte affiche ensuite. */
void couleur(int c){
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

/* Place le curseur en (colonne x, ligne y) de la console.
   On reecrit l'ecran par-dessus au lieu de l'effacer : pas de clignotement. */
void placerCurseur(int x, int y){
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

/* Cache le curseur clignotant, plus joli pendant la simulation. */
void cacherCurseur(){
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

/* Affiche une ligne de bordure : +------...------+ */
void afficherBordure(){
    int c;
    couleur(GRIS);
    printf("+");
    for(c = 0; c < COLONNES; c++)
        printf("-");
    printf("+\n");
}

/* ---------- Sous-programmes du header ---------- */

void afficherReserve(const Simulation *sim){
    static int premierAppel = 1;   /* static : garde sa valeur d'un appel a l'autre */
    int l, c;
    Case cs;

    if(premierAppel){              /* au tout premier affichage seulement */
        system("cls");
        cacherCurseur();
        premierAppel = 0;
    }
    placerCurseur(0, 0);           /* on repart du coin en haut a gauche */

    afficherBordure();
    for(l = 0; l < LIGNES; l++){
        couleur(GRIS);
        printf("|");
        for(c = 0; c < COLONNES; c++){
            cs = sim->grille[l][c];
            /* Ordre de priorite : ce qui est "au-dessus" s'affiche en premier */
            if(l == sim->drone.lig && c == sim->drone.col){
                couleur(CYAN);   printf("D");       /* le drone vole au-dessus de tout */
            }
            else if(l == sim->robot.pos.lig && c == sim->robot.pos.col){
                couleur(MAGENTA); printf("R");
            }
            else if(cs.type == CENTRE){
                couleur(JAUNE);  printf("C");
            }
            else if(cs.type == OBSTACLE){
                couleur(VERT);   printf("#");
            }
            else if(cs.dechet && cs.detecte){
                couleur(ROUGE);  printf("*");       /* dechet detecte uniquement */
            }
            else{
                couleur(GRIS);   printf(".");       /* libre, ou dechet pas encore detecte */
            }
        }
        couleur(GRIS);
        printf("|\n");
    }
    afficherBordure();
    couleur(BLANC);
}

void afficherInfos(const Simulation *sim){
    /* Les espaces en fin de ligne effacent un ancien texte plus long */
    couleur(BLANC);
    printf("Tour %-6d   Robot : %d/%d dechet(s) %s          \n",
           sim->tour, sim->robot.charge, CAPACITE_ROBOT,
           sim->robot.charge == CAPACITE_ROBOT ? "(PLEIN)" : "       ");
    printf("Detectes : %-4d Collectes : %-4d Deposes : %-4d    \n",
           sim->nbDetectes, sim->nbCollectes, sim->nbDeposes);
    couleur(GRIS);
    printf("Drone : Z Q S D   |   Robot : I J K L   |   X : quitter\n");
    printf("D drone  R robot  C centre  # obstacle  * dechet detecte\n");
    couleur(BLANC);
}

int lireCommande(){
    int touche;
    if(!kbhit())                   /* aucune touche appuyee : on n'attend pas */
        return CMD_AUCUNE;

    touche = getch();
    if(touche == 0 || touche == 224){   /* touche speciale (fleche...) : 2 codes */
        getch();                   /* on lit le 2e code et on l'ignore */
        return CMD_AUCUNE;
    }

    switch(toupper(touche)){       /* toupper : 'z' et 'Z' donnent la meme chose */
        case 'Z': return CMD_DRONE_HAUT;
        case 'S': return CMD_DRONE_BAS;
        case 'Q': return CMD_DRONE_GAUCHE;
        case 'D': return CMD_DRONE_DROITE;
        case 'I': return CMD_ROBOT_HAUT;
        case 'K': return CMD_ROBOT_BAS;
        case 'J': return CMD_ROBOT_GAUCHE;
        case 'L': return CMD_ROBOT_DROITE;
        case 'X': return CMD_QUITTER;
        default : return CMD_AUCUNE;  /* toute autre touche est ignoree */
    }
}

void afficherBilan(const Simulation *sim){
    system("cls");
    couleur(JAUNE);
    printf("===== Bilan de la simulation =====\n\n");
    couleur(BLANC);
    printf("Nombre de tours       : %d\n", sim->tour);
    printf("Dechets apparus       : %d\n", sim->nbApparus);
    printf("Dechets detectes      : %d\n", sim->nbDetectes);
    printf("Dechets collectes     : %d\n", sim->nbCollectes);
    printf("Dechets deposes       : %d\n", sim->nbDeposes);
    printf("Encore dans le robot  : %d\n", sim->robot.charge);
    printf("\nMerci d'avoir protege la reserve !\n");
}
