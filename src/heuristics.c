/*

    This file contains all the different heuristics needed to resolve given
   grids

*/

#include "heuristics.h"

/*
    This function checks every black cell and set all adjacent cell to white.
   This is done by looking each cell and if the color is black we look each
   adjacent cell (the offset is calculated via the arrays OFFSET_I and OFFSET_J)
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

/*
    This function checks every line and columns it then slide a window of 3
   elements on each one of these lines/columns it will then check if the cell 0
   and 2 of the window have the same value in this case it will set the cell 1
   to White. Also this function returns true only if the grid gets modify.
*/
bool
sandwiched(grid_t *g) {
  bool modified = false;

  for (int k = 0; k < g->size; k++) {
    for (int i = 0; i < g->size && i + 2 < g->size; i++) {

      if (get_value(i, k, g) == get_value(i + 2, k, g) &&
          get_color(i + 1, k, g) != White) {
        modified = true;
        set_color(i + 1, k, g, White);
      }

      if (get_value(k, i, g) == get_value(k, i + 2, g) &&
          get_color(k, i + 1, g) != White) {
        modified = true;
        set_color(k, i + 1, g, White);
      }
    }
  }
  return modified;
}

/*
    This function checks the neighbor of every cell (i+1 and j+1) and if they
   both have the same value all other occurence of this value in this
   line/column will be Black. This function return true only if the grid was
   modified by this call.
*/
bool
adjacent(grid_t *g) {
  bool modified = false;
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      int val = get_value(i, j, g);

      if (j + 1 < g->size && get_value(i, j + 1, g) == val) {
        for (int x = 0; x < g->size; x++) {
          if (x != j && x != j + 1 && get_value(i, x, g) == val &&
              get_color(i, x, g) != Black) {
            set_color(i, x, g, Black);
            modified = true;
          }
        }
      }

      if (i + 1 < g->size && get_value(i + 1, j, g) == val) {
        for (int x = 0; x < g->size; x++) {
          if (x != i && x != i + 1 && get_value(x, j, g) == val &&
              get_color(x, j, g) != Black) {
            set_color(x, j, g, Black);
            modified = true;
          }
        }
      }
    }
  }
  return modified;
}

bool
solver_v1(grid_t *g) {
  bool cond = true;
  #ifdef DEBUG
            int i = 1;
  #endif

  while (cond) {
    cond = false;

    cond |= propagate_black(g);
    cond |= propagate_white(g);
    cond |= sandwiched(g);
    cond |= adjacent(g);

    #ifdef DEBUG
            fprintf(stdout, "grid at step %d\n", i);
            grid_print(g, stdout);
            i++;
    #endif
  }

  return is_valid(g);
}