#ifndef PRIM_H
#define PRIM_H

#include "grid.h"

// Génère un labyrinthe parfait dans g (doit être rempli de WALL,
// dimensions impaires) avec l'algorithme de Prim randomisé.
void prim(Grid* g);

#endif
