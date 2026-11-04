#ifndef GRIDIO_H
#define GRIDIO_H

/*
    Header files needed by gridio.c
*/

#include "grid.h"

/*
    All function implemented by gridio.c
*/

bool check_char(const char c);
int char_to_value(char c);
void file_parser(grid_t *grid, char *grid_name);

#endif /* GRIDIO_H */