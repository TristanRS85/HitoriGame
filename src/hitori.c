#include "hitori.h"

config configuration = {.output = NULL,
                        .all = false,
                        .unique = false,
                        .generate = false,
                        .size = 4};

int
main(int argc, char *argv[]) {

  srand(time(NULL));
  configuration.output = stdout;

  static struct option long_options[] = {
      {"help", no_argument, NULL, 'h'},
      {"output", required_argument, NULL, 'o'},
      {"all", no_argument, NULL, 'a'},
      {"unique", no_argument, NULL, 'u'},
      {"generate", optional_argument, NULL, 'g'},
      {0, 0, 0, 0}};

  int opt;
  int option_index = 0;

  // Argument parser
  while ((opt = getopt_long(argc, argv, "ho:aug::", long_options,
                            &option_index)) != -1) {
    switch (opt) {
    case 'h':
      fprintf(stdout, HELP_TXT);
      exit(EXIT_SUCCESS);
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
      configuration.generate = true;
      if (optarg) {
        configuration.size = atoi(optarg);
      }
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
    default:
      fprintf(stderr, "hitori: error: unknown option '-%c'\n", optopt);
      exit(EXIT_FAILURE);
    }
  }

  // Conflict verification
  if (configuration.all) {
    if (configuration.generate) {
      fprintf(stderr, "hitori: error: option 'generate' conflicts with solver "
                      "mode, exiting!\n");
      if (configuration.output != stdout) {
        fclose(configuration.output);
      }
      exit(EXIT_FAILURE);
    }
    if (configuration.unique) {
      fprintf(stderr, "hitori: error: option 'unique' conflicts with solver "
                      "mode, exiting!\n");
      if (configuration.output != stdout) {
        fclose(configuration.output);
      }
      exit(EXIT_FAILURE);
    }
  }

  // Function calls
  if (configuration.generate || configuration.unique) {
    if (optind < argc) {
      fclose(configuration.output);
      fprintf(stderr, "hitori: error: -g and -u dont take a file input\n");
      exit(EXIT_FAILURE);
    }
    if (configuration.unique) {
      grid_t g;
      grid_allocate(&g, configuration.size);
      grid_generate_unique(&g);
      grid_print(&g, configuration.output);
      grid_free(&g);
    } else {
      // generate_grid(grid_t, configuration.size voir suite de signature plus
      // tard...) TODO
      grid_t g;
      grid_allocate(&g, configuration.size);
      grid_generate(&g);
      grid_print(&g, configuration.output);
      grid_free(&g);
    }
  } else {
    if (optind >= argc) {
      fprintf(stderr, "hitori: error: no input grid given!\n");
      exit(EXIT_FAILURE);
    }
    if (configuration.all) {
      // resolve_all(grid_t, voir suite de signature plus tard...) TODO
      grid_t g;
      file_parser(&g, argv[optind]);
      grid_solver(&g, MODE_ALL, configuration.output);
      grid_free(&g);
    } else {
      grid_t g;
      file_parser(&g, argv[optind]);
      if (grid_solver(&g, MODE_FIRST, configuration.output) != NULL) {
        grid_print(&g, configuration.output);
      } else {
        fprintf(configuration.output, "No solution\n");
      }
      grid_free(&g);
    }
  }
  fclose(configuration.output);
}