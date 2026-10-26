/*

    This file contains all the different heuristics needed to resolve given
   grids

*/

#include "../include/heuristics.h"

/*
    This function checks every black cell and set all adjacent cell to white.
   This is done by looking each cell and if the color is black we look each
   adjacent cell (the offset is calculated via the arrays OFFSET_I and OFFSET_K)
   and set them to White. The function return true only if at least one cell was
   modified
*/
bool
propagate_black(grid_t *g) {
  bool modified = false;
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      if (get_color(i, j, g) == Black) {
        for (int k = 0; k < 4; k++) {
          int newI = i + OFFSET_I[k];
          int newJ = j + OFFSET_J[k];
          if (newI < 0 || newI >= g->size || newJ < 0 || newJ >= g->size) {
            continue;
          } else if (get_color(newI, newJ, g) != White) {
            set_color(newI, newJ, g, White);
            modified = true;
          }
        }
      }
    }
  }
  return modified;
}
