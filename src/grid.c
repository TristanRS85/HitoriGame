/*

    This file contains the basic function and structure in creating and managing
   hitori grid.

*/

#include "grid.h"
#include <stdio.h>

/*
  Allocate a size by size matrix of bytes (where the 4 MSB represent the colour
  whereas the 4 LSB represent a value from 0x0 to 0xF) inside the grid_t g using
  calloc. Return EXIT_FAILURE and free all already allocated cells if a calloc
  fails.
*/
void
grid_allocate(grid_t *g, int size) {
  if (size > MAX_GRID_SIZE) {
    fprintf(stderr, "hitori: error: Grid size cannot exceed %d\n",
            MAX_GRID_SIZE);
    exit(EXIT_FAILURE);
  }
  if (size < MIN_GRID_SIZE) {
    fprintf(stderr, "hitori: error: Grid size cannot be smaller than %d\n",
            MIN_GRID_SIZE);
    exit(EXIT_FAILURE);
  }
  if (!g) {
    fprintf(stderr,
            "hitori: error: NULL POINTER given; the pointer can't be NULL\n");
    exit(EXIT_FAILURE);
  }

  g->size = size;
  g->grid = calloc(size, sizeof(char *));

  if (!g->grid) {
    fprintf(
        stderr,
        "hitori: error: Failed to allocate space for the grid. Please retry\n");
    exit(EXIT_FAILURE);
  }

  for (int i = 0; i < size; i++) {
    g->grid[i] = calloc(size, sizeof(char));
    if (!g->grid[i]) {
      for (int j = 0; j < i; j++) {
        free(g->grid[j]);
      }
      free(g->grid);
      fprintf(stderr, "hitori: error: Failed to allocate space for the grid. "
                      "Please retry\n");
      exit(EXIT_FAILURE);
    }
  }
}

/*
    free all the allocated space of the grid of grid_t g.
*/
void
grid_free(const grid_t *g) {
  if (!g) {
    return;
  } else if (!g->grid) {
    return;
  }

  for (int i = 0; i < g->size; i++) {
    free(g->grid[i]);
  }
  free(g->grid);
}

/*
  Takes a pointer to an opened file and write the grid associated to the grid_t
  g to the file. Each character of the grid is separated by a single whitespace,
  every character has its color displayed with its ANSI code and each line
  finishes by \n. If the file pointer given is NULL we return EXIT_FAILURE, if
  the grid is empty and if the file descriptor is NULL.
*/
void
grid_print(const grid_t *g, FILE *fd) {
  if (!g) {
    fprintf(stderr,
            "hitori: error: The given grid doesn't exist: NULL POINTER\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  } else if (!g->grid) {
    fprintf(stderr, "hitori: error: The given grid is empty\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  } else if (!fd) {
    fprintf(stderr, "hitori: error: The given file descriptor is NULL\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  }
  int color_info = 0;
  if (fd == stdout) {
    color_info = 1;
  }

  for (int i = 0; i < g->size; i++) {
    char val;
    color_t color;

    for (int j = 0; j < g->size; j++) {
      color = get_color(i, j, g);
      val = get_value(i, j, g);
      int color_id;
      char color_char;

      switch (color) {
      case White:
        color_id = WHITE_COLOR_ID;
        color_char = 'W';
        break;
      case Grey:
        color_id = GREY_COLOR_ID;
        color_char = 'G';
        break;
      case Black:
        color_id = BLACK_COLOR_ID;
        color_char = 'B';
        break;
      }

      if (color_info == 1) {
        fprintf(fd, "\e[%dm %x \e[0m", color_id, val);
      } else {
        fprintf(fd, "%x%c ", val, color_char);
      }
    }
    fprintf(fd, "\n");
  }
  fprintf(fd, "\n");
}

/*
  Take the position i,j of a cell of g and set the color using the value
  associated to Black, Grey and White. It works by erasing the value of the
  previous color then shifting the value of c by 4 and then copying this value
  to the 4 MSB of the byte. The function returns an error if given an incorrect
  index or if the color given is unknown.
*/
void
set_color(int i, int j, grid_t *g, color_t c) {
#ifdef DEBUG
  assert(g != NULL && g->grid != NULL);
  assert(i >= 0 && i < g->size && j >= 0 && j < g->size);
#endif
  if (j >= g->size || i >= g->size || j < 0 || i < 0) {
    fprintf(stderr, "hitori: error: Index out of bounds\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  } else if (c != Grey && c != Black && c != White) {
    fprintf(stderr, "hitori: error: Color value is incorrect\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  }

  g->grid[i][j] &= LOWER_BYTE_MASK;
  g->grid[i][j] |= (c << HALF_BYTE);
}

/*
  Take the position i,j of a cell of g and return the numerical value associated
  to its color (so 0 for Grey, 1 for Black and 2 for White). It's done by
  shifting by 4 the bits representing the color in order to cast the color type
  to check if it's a valid color and then return. get_color returns an error if
  given an incorrect index or if the color of the cell is unknown.
*/
char
get_color(int i, int j, const grid_t *g) {
#ifdef DEBUG
  assert(g != NULL && g->grid != NULL);
  assert(i >= 0 && i < g->size && j >= 0 && j < g->size);
#endif
  if (j >= g->size || i >= g->size || j < 0 || i < 0) {
    fprintf(stderr, "hitori: error: Index out of bounds\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  }

  char val = g->grid[i][j];
  val = val >> HALF_BYTE;

  color_t c = (color_t) val;

  if (c != Grey && c != Black && c != White) {
    fprintf(stderr, "hitori: error: Unknown color\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  }

  return c;
}

/*
  Take the position i,j of a cell of g and set its value to a value between
  0x00 and 0x0F. It's done by resetting the current value and putting the 4 LSB
  of c inside the cell. set_value returns an error if given an incorrect index
  or if the given value of the cell is not between 1 or the grid size.
*/
void
set_value(int i, int j, grid_t *g, char c) {
#ifdef DEBUG
  assert(g != NULL && g->grid != NULL);
  assert(i >= 0 && i < g->size && j >= 0 && j < g->size);
#endif
  if (j >= g->size || i >= g->size || j < 0 || i < 0) {
    fprintf(stderr, "hitori: error: Index out of bounds\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  } else if ((unsigned char) c > g->size || (unsigned char) c == 0) {
    fprintf(
        stderr,
        "hitori: error: The given value must be between 1 and the grid size\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  }

  g->grid[i][j] &= UPPER_BYTE_MASK;
  g->grid[i][j] |= c;
}

/*
  Take the position i,j of a cell of g and return the value associated (so a
  value between 0x00 and 0x0F). It's done by keeping only the 4 LSB in order to
  get the value of the cell. get_value returns an error if given an incorrect
  index.
*/
char
get_value(int i, int j, const grid_t *g) {
#ifdef DEBUG
  assert(g != NULL && g->grid != NULL);
  assert(i >= 0 && i < g->size && j >= 0 && j < g->size);
#endif
  if (j >= g->size || i >= g->size || j < 0 || i < 0) {
    fprintf(stderr, "hitori: error: Index out of bounds\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  }

  char val = g->grid[i][j];
  val &= LOWER_BYTE_MASK;

  return val;
}

/*
  Take the position i,j of a white cell and return true if there only one white
  cell on this line and column that has the same value (i.e herself). This
  function returns an error if it's called on a non-white cell.
*/
bool
unique_white(int i, int j, grid_t *g) {
  if (get_color(i, j, g) != White) {
    fprintf(stderr, "hitori: error: The input must be a white cell\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  }

  int val = get_value(i, j, g);

  for (int k = 0; k < g->size; k++) {
    if (k != j && get_color(i, k, g) == White && get_value(i, k, g) == val)
      return false;
    if (k != i && get_color(k, j, g) == White && get_value(k, j, g) == val)
      return false;
  }

  return true;
}

/*
  This function take the position of a white or grey cell inside of the grid g
  and a pointer to an array of boolean this array has a size by size length with
  all cells set to false. The function will modify this array by setting each
  corresponding visited cell to true we will do that by implementing a simple
  modified DFS algorithm. The function returns an error if a black cell is given
  as an input.
*/
void
is_connected(int i, int j, grid_t *g, bool *seen) {
#ifdef DEBUG
  assert(g != NULL && g->grid != NULL);
  assert(seen != NULL);
  assert(i >= 0 && i < g->size && j >= 0 && j < g->size);
  assert(i * g->size + j < g->size * g->size);
#endif
  if (get_color(i, j, g) == Black) {
    fprintf(stderr, "hitori: error: The input can't be a Black cell\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  }

  seen[i * g->size + j] = true;

  for (int k = 0; k < 4; k++) {
    int newI = i + OFFSET_I[k];
    int newJ = j + OFFSET_J[k];
    if (newI < 0 || newI >= g->size || newJ < 0 || newJ >= g->size) {
      continue;
    }
#ifdef DEBUG
    assert(newI * g->size + newJ < g->size * g->size);
#endif
    if (get_color(newI, newJ, g) == Black || seen[newI * g->size + newJ]) {
      continue;
    }
    is_connected(newI, newJ, g, seen);
  }
}

/*
  This function return true if there's no immediate neighbor is a black cell.
  This function return an error if given a white or grey cell.
*/
bool
no_black_adjacent(int i, int j, grid_t *g) {
  if (get_color(i, j, g) != Black) {
    fprintf(stderr, "hitori: error: The input must be a Black cell\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  }

  for (int k = 0; k < 4; k++) {
    int newI = i + OFFSET_I[k];
    int newJ = j + OFFSET_J[k];
    if (newI < 0 || newI >= g->size || newJ < 0 || newJ >= g->size) {
      continue;
    }
    if (get_color(newI, newJ, g) == Black) {
      return false;
    }
  }
  return true;
}

/*
  This function take a grid and return if the current state of the grid is
  correct. It's done by calling some other function: On each black cell we look
  if there is some adjacent black cell if it's the case we return false. If the
  cell is white we check if it's the only white cell on this line/column on this
  particular value. If the cell is grey or white it will check if it was reached
  by the DFS done on the first white/grey cell ensuring a path between all of
  these cell. The function return an error if the calloc for seen fails.
*/
bool
is_consistent(grid_t *g) {
#ifdef DEBUG
  assert(g != NULL && g->grid != NULL);
  assert(g->size >= MIN_GRID_SIZE && g->size <= MAX_GRID_SIZE);
#endif
  bool *seen = calloc(g->size * g->size, sizeof(bool));
  bool dfsDone = false;

  if (!seen) {
    fprintf(
        stderr,
        "hitori: error: Failed to allocate space for the grid. Please retry\n");
    grid_free(g);
    exit(EXIT_FAILURE);
  }

  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {

      if (get_color(i, j, g) == Black) {
        if (!no_black_adjacent(i, j, g)) {
          free(seen);
          return false;
        }
      } else {   // if the color is Grey or White
#ifdef DEBUG
        assert(i * g->size + j < g->size * g->size);
#endif
        if (!dfsDone) {
          is_connected(i, j, g, seen);
          dfsDone = true;
        }
        if (!seen[i * g->size + j]) {
          free(seen);
          return false;
        }
        if (get_color(i, j, g) == White && !unique_white(i, j, g)) {
          free(seen);
          return false;
        }
      }
    }
  }

  free(seen);
  return true;
}

/*
  Return true if the grid is consistent and if there is no grey cell left.
*/
bool
is_valid(grid_t *g) {

  if (!is_consistent(g)) {
    return false;
  }

  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      if (get_color(i, j, g) == Grey) {
        return false;
      }
    }
  }

  return true;
}

/*
  Take a source grid (gs) and copy it into a destination grid (gd). Both must
  have been initialized with the same size and be a valid pointer.
*/
void
grid_copy(grid_t *gs, grid_t *gd) {
  if (!gs) {
    fprintf(stderr, "hitori: error: gs pointer can't be null\n");
    if (gd) {
      grid_free(gd);
    }
    exit(EXIT_FAILURE);
  }
  if (!gd) {
    fprintf(stderr, "hitori: error: gd pointer can't be null\n");
    grid_free(gs);
    exit(EXIT_FAILURE);
  }
  if (gd->size != gs->size) {
    fprintf(
        stderr,
        "hitori: error: Both grid have to be initialized to the same size\n");
    grid_free(gs);
    grid_free(gd);
    exit(EXIT_FAILURE);
  }

  for (int i = 0; i < gs->size; i++) {
    for (int j = 0; j < gs->size; j++) {
      set_color(i, j, gd, (color_t) get_color(i, j, gs));
      set_value(i, j, gd, get_value(i, j, gs));
    }
  }
}