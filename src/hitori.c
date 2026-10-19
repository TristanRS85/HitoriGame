#include "../include/hitori.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

config configuration = {
    .output = NULL, .all = false, .unique = false, .size = -1};

int
main(int argc, char *argv[]) {

  configuration.output = stdout;

  static struct option long_options[] = {
      {"help", no_argument, NULL, 'h'},
      {"output", required_argument, NULL, 'o'},
      {"all", no_argument, NULL, 'a'},
      {"unique", no_argument, NULL, 'u'},
      {"generate", required_argument, NULL, 'g'},
      {0, 0, 0, 0}};

  int opt;
  int option_index = 0;

  while ((opt = getopt_long(argc, argv, "ho:aug:", long_options,
                            &option_index)) != -1) {
    switch (opt) {
    case 'h':
      fprintf(stdout, HELP_TXT);
      break;
    case 'o':
      configuration.output = fopen(optarg, "w");
      break;
    case 'a':
      configuration.all = true;
      break;
    case 'u':
      configuration.unique = true;
      break;
    case 'g':
      configuration.size = atoi(optarg);
      if (configuration.size > MAX_GRID_SIZE ||
          configuration.size < MIN_GRID_SIZE) {
        fprintf(stderr, "hitori: error: Grid size must be between %d and %d\n",
                MIN_GRID_SIZE, MAX_GRID_SIZE);
        if (configuration.output != stdout) {
          fclose(configuration.output);
        }
        exit(EXIT_FAILURE);
      }
      break;
    }
  }

  fclose(configuration.output);
}