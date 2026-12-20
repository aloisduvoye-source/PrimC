#ifndef GRID_H
#define GRID_H

#define WALL '#'
#define PATH ' '

typedef struct{
	int x;
	int y;
}Pos;

typedef struct{
	int height;
	int width;
	char** data;
}Grid;

Grid createGrid(int h, int w);
void fillGrid(Grid* g, char c);
void printGrid(const Grid* g);
void freeGrid(Grid* g);

int loadGrid(const char* path, Grid* g);

#endif
