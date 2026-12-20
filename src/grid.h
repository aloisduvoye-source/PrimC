#ifndef GRID_H
#define GRID_H

#define WALL '#'
#define PATH ' '
#define FRONTIER 'F'	// case déjà dans la frontière (évite les doublons)

typedef struct{
	int height;
	int width;
	char** data;
}Grid;

typedef struct{
	int y;
	int x;
}Pos;

Grid createGrid(int h, int w);
void fillGrid(Grid* g, char c);
void afficherGrid(Grid g);
void freeGrid(Grid* g);

#endif
