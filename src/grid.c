/*

    This file contains the basic function and structure in creating and managing
   hitori grid.

*/

#include "../include/grid.h"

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
            "hitori: error: NULL POINTER given yhe pointer can't be NULL\n");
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
  g to the file. Each caracter of the grid is separated by an unique whitespace,
  every caracter has his color displayed with his ANSI code and each line finish
  by \n. If the file pointer given is NULL we return EXIT_FAILURE, if the grid
  is empty and if the file descriptor is NULL.
*/
void
grid_print(const grid_t *g, FILE *fd) {
  if (!g) {
    fprintf(stderr,
            "hitori: error: The given grid doesnt exist NULL POINTER\n");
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

  for (int i = 0; i < g->size; i++) {
    char val;
    color_t color;

    for (int j = 0; j < g->size; j++) {
      color = get_color(i, j, g);
      val = get_value(i, j, g);
      int color_id;

      switch (color) {
      case White:
        color_id = WHITE_COLOR_ID;
        break;
      case Grey:
        color_id = GREY_COLOR_ID;
        break;
      case Black:
        color_id = BLACK_COLOR_ID;
        break;
      }

      fprintf(fd, "%s\e[%dm%x\e[0m", j == 0 ? "" : " ", color_id, val);
    }
    fprintf(fd, "\n");
  }
}

/*
  Take the position i,j of a cell of g and set the color using the value
  associated to Black, Grey and White. It works by erasing the value of the
  previous color then shifting the value of c by 4 and then copying this value
  to the 4 MSB of the byte. The function return an error if given an incorect
  index or if the color given is unknown.
*/
void
set_color(int i, int j, grid_t *g, color_t c) {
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
  to his color (so 0 for Grey, 1 for Black and 2 for White). It's done by
  shifting by 4 the bits representing the color in order to cast the color type
  to check if it's a valid color and then return. get_color returns an error if
  given an incorect index or if the color of the cell is unknown.
*/
char
get_color(int i, int j, const grid_t *g) {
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
  Take the position i,j of a cell of g and set it's value to a value between
  0x00 and 0x0F. It's done by reseting the curent value and putting the 4 LSB of
  c inside the cell. set_value returns an error if given an incorect index or if
  the given value of the cell is not between 1 or the grid size.
*/
void
set_value(int i, int j, grid_t *g, char c) {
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
  get the value of the cell. get_value returns an error if given an incorect
  index.
*/
char
get_value(int i, int j, const grid_t *g) {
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
  function return an error if it's called on a non white cell.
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
  coresponding visited cell to true we will do that by implementing a simple
  modified DFS algorithm. The function return an error if a black cell is given
  as an input.
*/
void
is_connected(int i, int j, grid_t *g, bool *seen) {
  if (get_color(i, j, g) == Black) {
    fprintf(stderr, "hitori: error: The input cant be a Black cell\n");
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

  This part of the code is used for the grid parsing

*/

/*
  Return true if the given caracter is part of the autorized values
  (1,2,3,4,5,6,7,8,9,a,b,c,d,e,f)
*/
bool
check_char(const char c) {
  return (c == '1' || c == '2' || c == '3' || c == '4' || c == '5' ||
          c == '6' || c == '7' || c == '8' || c == '9' || c == 'a' ||
          c == 'b' || c == 'c' || c == 'd' || c == 'e' || c == 'f');
}

/*
  Return the int associated to a value for instance 'a' -> 0x0A '2' -> 0x02
*/
int
char_to_value(char c) {
  if (c >= 'a') {
    return c - 'a' + 10;
  }
  return c - '0';
}

/*
  Somehow works pretty sure plenty of edge case are not treated have to comeback
  l8tr
*/
void
file_parser(grid_t *grid, char *grid_name) {
  char line[MAX_GRID_SIZE];
  FILE *fp = fopen(grid_name, "r");
  if (fp == NULL) {
    fprintf(stderr, "hitori: error: cannot open %s\n", grid_name);
    exit(EXIT_FAILURE);
  }
  int actualChar = fgetc(fp);

  int i = 0;
  while (actualChar != EOF) {
    int j = 0;

    while (actualChar != '\n' && actualChar != EOF) {
      if (actualChar != ' ' && actualChar != '\t') {

        // This consume all text after a # symbol
        if (actualChar == '#') {
          while (actualChar != '\n' && actualChar != EOF) {
            actualChar = fgetc(fp);
          }
          break;

        } else if (!check_char(actualChar)) {
          fprintf(stderr,
                  "hitori: error: ‘%s’: wrong character ‘%c’ at line %d\n",
                  grid_name, actualChar, i + 1);
          grid_free(grid);
          exit(EXIT_FAILURE);
        }

        if (i == 0 && j > MAX_GRID_SIZE) {
          fprintf(stderr, "hitori: error: Grid size cannot exceed %d\n",
                  MAX_GRID_SIZE);
          grid_free(grid);
          exit(EXIT_FAILURE);
        }
        line[j] = actualChar;
        j++;
      }
      actualChar = fgetc(fp);
    }

    // This error is only checked if we are on the first line of the file and if
    // there is a valid value on this line
    if (i == 0 && j != 0 && j < MIN_GRID_SIZE) {
      fprintf(stderr, "hitori: error: Grid size cannot be smaller than %d\n",
              MIN_GRID_SIZE);
      grid_free(grid);
      exit(EXIT_FAILURE);
    }

    // if this line contains a real value we increment the line counter
    if (j != 0) {
      if (i == 0) {
        grid_allocate(grid, j);
      }

      if (j != grid->size) {
        fprintf(stderr,
                "hitori: error: ‘%s’: line %d is malformed (wrong number of "
                "columns)\n",
                grid_name, i + 1);
        grid_free(grid);
        exit(EXIT_FAILURE);
      }

      for (int k = 0; k < j; k++) {
        set_value(i, k, grid, char_to_value(line[k]));
      }

      i++;
    }

    actualChar = fgetc(fp);
  }

  if (i != grid->size) {
    fprintf(stderr, "hitori: error: wrong number of lines\n");
    grid_free(grid);
    exit(EXIT_FAILURE);
  }
}