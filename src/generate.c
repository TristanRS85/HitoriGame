/*

  This part of the code is used for the grid generation

*/

#include "generate.h"

void
grid_generate(grid_t *g) {
  srand(time(NULL));
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      int x = rand() % g->size + 1;
      set_value(i, j, g, (char) x);
      set_color(i, j, g, Grey);
    }
  }
}