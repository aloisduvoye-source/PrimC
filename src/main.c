#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include "grid.h"
#include "prim.h"

#define WIDTH 10
#define HEIGHT 10

int main(int argc, char* argv[]){

	// INPUTS
	int height, width;
	if (argc == 1){
		height = 2*HEIGHT + 1;
		width = 2*WIDTH + 1;
	}else if(argc == 3){
		height = 2*atoi(argv[1]) + 1;
		width = 2*atoi(argv[2]) + 1;
	}else{
		printf("wrong input 2 arguments or nothing\n	./exe <height> <width>\n");
		return 1;
	}

	// INIT
	srand(time(NULL));
	Grid grid = createGrid(height, width);
	fillGrid(&grid, WALL);

	// GENERATION
	prim(&grid);

	afficherGrid(grid);
	freeGrid(&grid);
	return 0;
}
