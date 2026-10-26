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

/*
    This function checks every white cell and set all same value cell in this
   line/column to black. This is done by looking each cell and if the color is
   white we look each cell in this line and column and if they have the same
   value we set them to Black. The function return true only if at least one
   cell was modified
*/
bool
propagate_white(grid_t *g) {
  bool modified = false;

  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {

      if (get_color(i, j, g) == White) {
        int cellValue = get_value(i, j, g);

        for (int newI = 0; newI < g->size; newI++) {
          if (newI != i && get_value(newI, j, g) == cellValue &&
              get_color(newI, j, g) != Black) {
            modified = true;
            set_color(newI, j, g, Black);
          }
        }
        for (int newJ = 0; newJ < g->size; newJ++) {
          if (newJ != j && get_value(i, newJ, g) == cellValue &&
              get_color(i, newJ, g) != Black) {
            modified = true;
            set_color(i, newJ, g, Black);
          }
        }
      }
    }
  }
  return modified;
}