#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include "grid.h"

Grid createGrid(int h, int w){
	Grid res = {h, w, malloc(sizeof(char*) * h)};
	for (int i = 0; i < h; i++){
		res.data[i] = malloc(sizeof(char) * w);
	}
	return res;
}

void fillGrid(Grid* g, char c){
	for (int i = 0; i < g->height; i++){
		memset(g->data[i], c, g->width);
	}
}

void printGrid(const Grid* g){
	for (int i = 0; i < g->height; i++){
		fwrite(g->data[i], 1, g->width, stdout);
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

static char* readAll(FILE* file, size_t* size){
	size_t cap = 4096, len = 0, n;
	char* buf = malloc(cap);
	while ((n = fread(buf + len, 1, cap - len, file)) > 0){
		len += n;
		if (len == cap){
			cap *= 2;
			buf = realloc(buf, cap);
		}
	}
	*size = len;
	return buf;
}

static int lineLength(const char* p, const char* end, const char** next){
	const char* eol = memchr(p, '\n', end - p);
	*next = eol ? eol + 1 : end;
	int len = (eol ? eol : end) - p;
	if (len > 0 && p[len - 1] == '\r') len--;
	return len;
}

int loadGrid(const char* path, Grid* g){
	int fromStdin = strcmp(path, "-") == 0;
	FILE* file = fromStdin ? stdin : fopen(path, "r");
	if (file == NULL){
		perror(path);
		return -1;
	}

	size_t size;
	char* text = readAll(file, &size);
	if (!fromStdin) fclose(file);
	const char* end = text + size;
	const char* next;

	int height = 0, width = 0;
	int i = 0;
	for (const char* p = text; p < end; p = next, i++){
		int len = lineLength(p, end, &next);
		if (len > 0) height = i + 1;
		if (len > width) width = len;
	}

	if (height == 0){
		fprintf(stderr, "%s : grille vide\n", fromStdin ? "<stdin>" : path);
		free(text);
		return -1;
	}

	*g = createGrid(height, width);
	fillGrid(g, PATH);
	i = 0;
	for (const char* p = text; i < height; p = next, i++){
		int len = lineLength(p, end, &next);
		memcpy(g->data[i], p, len);
	}

	free(text);
	return 0;
}
