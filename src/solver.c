/*

  This part of the code is used for the grid solver

*/

#include "solver.h"

void
grid_select_choice(grid_t *g, int *i, int *j) {
  int tab_i[g->size];
  int tab_j[g->size];
  int size = 0;

  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; i++) {

      if (get_color(i, j, g) == Grey) {
        tab_i[size] = i;
        tab_j[size] = j;
        size++;
      }
    }
  }

  int x = rand() % size;

#ifdef DEBUG
  fprintf(stderr, "The modified cell is at index %d,%d", tab_i[x], tab_j[x]);
#endif

  if (x % 2 == 0) {
    set_color(tab_i[x], tab_j[x], g, White);
#ifdef DEBUG
    fprintf(stderr, " and it's color is White\n");
#endif
  } else {
    set_color(tab_i[x], tab_j[x], g, Black);
#ifdef DEBUG
    fprintf(stderr, " and it's color is Black\n");
#endif
  }
}

grid_t *
grid_solver(grid_t *grid, const mode_t mode) {
  bool cond = true;
#ifdef DEBUG
  int i = 1;
#endif

  while (cond) {
    cond = false;

    cond |= propagate_black(grid);
    cond |= propagate_white(grid);
    cond |= sandwiched(grid);
    cond |= adjacent(grid);

#ifdef DEBUG
    fprintf(stdout, "grid at step %d\n", i);
    grid_print(g, stdout);
    i++;
#endif
  }
  // DEEP COPY
  // THEN GUESS A CELL
  // THEN RECURSIVE CALL

  return is_valid(g);
}