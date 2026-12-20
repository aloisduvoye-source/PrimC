#include<stdlib.h>
#include "prim.h"

#define FRONTIER 'F'	// case déjà dans la frontière (évite les doublons)

// voisins à distance 2 (haut, bas, gauche, droite)
static const int DY[4] = {-2, 2, 0, 0};
static const int DX[4] = { 0, 0,-2, 2};

// vrai si (y,x) est à l'intérieur de la grille (hors bordure)
static int isCell(Grid* g, int y, int x){
	return y > 0 && x > 0 && y < g->height-1 && x < g->width-1;
}

// ajoute à la frontière les voisins de (y,x) encore murés
static void addFrontier(Grid* g, Pos* f, int* n, int y, int x){
	for (int d = 0; d < 4; d++){
		int ny = y + DY[d], nx = x + DX[d];
		if (isCell(g, ny, nx) && g->data[ny][nx] == WALL){
			g->data[ny][nx] = FRONTIER;
			f[(*n)++] = (Pos){.x = nx, .y = ny};
		}
	}
}

void prim(Grid* g){
	Pos* frontier = malloc(sizeof(Pos) * (g->height/2) * (g->width/2));
	int n = 0;

	// cellule de départ aléatoire (coordonnées impaires)
	int sy = 2*(rand() % (g->height/2)) + 1;
	int sx = 2*(rand() % (g->width/2)) + 1;
	g->data[sy][sx] = PATH;
	addFrontier(g, frontier, &n, sy, sx);

	while (n > 0){
		// on retire une cellule aléatoire de la frontière (swap avec la dernière)
		int k = rand() % n;
		Pos c = frontier[k];
		frontier[k] = frontier[--n];

		// ses voisins déjà dans le labyrinthe
		Pos in[4];
		int m = 0;
		for (int d = 0; d < 4; d++){
			int ny = c.y + DY[d], nx = c.x + DX[d];
			if (isCell(g, ny, nx) && g->data[ny][nx] == PATH){
				in[m++] = (Pos){.x = nx, .y = ny};
			}
		}

		// on la relie à l'un d'eux au hasard en cassant le mur entre les deux
		Pos p = in[rand() % m];
		g->data[(c.y + p.y)/2][(c.x + p.x)/2] = PATH;
		g->data[c.y][c.x] = PATH;
		addFrontier(g, frontier, &n, c.y, c.x);
	}
	free(frontier);
}
