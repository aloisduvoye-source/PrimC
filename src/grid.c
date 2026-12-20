#include<stdio.h>
#include<stdlib.h>
#include "grid.h"

Grid createGrid(int h, int w){
	Grid res = {h,w,malloc(sizeof(char*) * h)};
	for (int i = 0; i < h; i++){
		res.data[i] = malloc(sizeof(char) * w);
	}
	return res;
}

void fillGrid(Grid* g, char c){
	for (int i = 0; i<g->height; i++){
		for(int j = 0; j<g->width; j++){
			g->data[i][j] = c;
		}
	}
}

void afficherGrid(Grid g){
	for (int i = 0; i<g.height; i++){
		for(int j = 0; j<g.width; j++){
			putchar(g.data[i][j]);
		}
		putchar('\n');
	}
}

void freeGrid(Grid* g){
	for (int i = 0; i < g->height; i++){
		free(g->data[i]);
	}
	free(g->data);
	g->data = NULL;
}
