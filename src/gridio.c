/*

  This part of the code is used for the grid parsing

*/

#include "gridio.h"

/*
  Return true if the given character is part of the authorized values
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
  Read the file character by character. Ignore spaces and tabs, and discard the
  rest of a line after '#'. The number of values on the first non-empty line set
  the grid size. Each value on every non-empty line is then converted and stored
  at its row and column. Exit with an error if the file can't be opened,
  contains an unsupported character or has a row with the wrong number of values,
  or doesn't contain a square grid between MIN_GRID_SIZE and MAX_GRID_SIZE.
*/
void
file_parser(grid_t *grid, char *grid_name) {
  if (!grid) {
    fprintf(stderr, "hitori: error: grid pointer cannot be NULL\n");
    exit(EXIT_FAILURE);
  }
  grid->size = 0;
  grid->grid = NULL;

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

        // This consumes all text after a # symbol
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

        if (j >= MAX_GRID_SIZE) {
          if (i == 0) {
            fprintf(stderr, "hitori: error: Grid size cannot exceed %d\n",
                    MAX_GRID_SIZE);
          } else {
            fprintf(stderr,
                    "hitori: error: ‘%s’: line %d is malformed (wrong number "
                    "of columns)\n",
                    grid_name, i + 1);
          }
          grid_free(grid);
          exit(EXIT_FAILURE);
        }
#ifdef DEBUG
        assert(j >= 0 && j < (int) sizeof(line));
#endif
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

      if (j != grid->size || i >= grid->size) {
        fprintf(stderr,
                "hitori: error: ‘%s’: line %d is malformed (wrong number of "
                "columns)\n",
                grid_name, i + 1);
        grid_free(grid);
        exit(EXIT_FAILURE);
      }

      for (int k = 0; k < j; k++) {
#ifdef DEBUG
        assert(i >= 0 && i < grid->size);
        assert(k >= 0 && k < grid->size);
#endif
        set_value(i, k, grid, char_to_value(line[k]));
      }

      i++;
    }

    actualChar = fgetc(fp);
  }

  if (i == 0 || i != grid->size) {
    fprintf(stderr, "hitori: error: wrong number of lines\n");
    grid_free(grid);
    exit(EXIT_FAILURE);
  }

  fclose(fp);
#ifdef DEBUG
  fprintf(stderr, "[DEBUG MODE] grid '%s' loaded\n", grid_name);
#endif
}
