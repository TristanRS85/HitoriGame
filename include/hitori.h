#ifndef HITORI_H
#define HITORI_H

/*
    Macro definition
*/

#define HELP_TXT                                                               \
  "Usage:    hitori [-a|-o FILE|-h] FILE\n"                                    \
  "          hitori -gSIZE [-u|-o FILE|-v|-h]\n\n"                             \
  "Solve or generate hitori grids of size: 3 to 15\n\n"                        \
  "-a, --all               search for all possible solutions\n"                \
  "-g[N], --generate[=N]   generate a grid of size NxN (default:4)\n"          \
  "-o FILE, --output FILE  write output to FILE\n"                             \
  "-u, --unique            generate a grid with a unique solution\n"           \
  "-h, --help              display this help and exit\n"

/*
    Header files needed by hitori.c
*/

#include "generate.h"
#include "grid.h"
#include "gridio.h"
#include "heuristics.h"
#include "solver.h"
#include <getopt.h>
#include <time.h>

/*
    Structure needed by hitori.c
*/

typedef struct {
  FILE *output;
  bool all;
  bool unique;
  bool generate;
  int size;
} config;

/*
    All function implemented by hitori.c
*/

int main(int argc, char *argv[]);

#endif /* HITORI_H */