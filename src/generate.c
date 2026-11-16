/*

  This part of the code is used for the grid generation

*/

#include "generate.h"

/*
  This function generate a fully random grid. It takes a initialized grid and
  fill it with randomly choosen value between 1 and g->size (f being the maximum
  value) it also set all cells to Grey. It does that by generating a seed based
  on the actual time and it use this seed to generate a random number modulo the
  grid size.
*/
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