#include "grid.h"
#include "gridio.h"
#include "heuristics.h"

#include <assert.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

/*
  Tests for the grid.c functions.
*/

static void
test_grid_allocate_and_free(void) {
  grid_t grid;
  grid_allocate(&grid, 3);

  assert(grid.size == 3);
  assert(grid.grid != NULL);
  for (int i = 0; i < grid.size; i++) {
    for (int j = 0; j < grid.size; j++) {
      assert(get_color(i, j, &grid) == Grey);
    }
  }

  grid_free(&grid);
  grid_free(NULL);
}

static void
test_grid_values_and_colors(void) {
  grid_t grid;
  grid_allocate(&grid, 3);

  set_value(1, 1, &grid, 2);
  assert(get_value(1, 1, &grid) == 2);
  assert(get_color(1, 1, &grid) == Grey);

  set_color(1, 1, &grid, Black);
  assert(get_color(1, 1, &grid) == Black);
  assert(get_value(1, 1, &grid) == 2);

  set_color(1, 1, &grid, White);
  assert(get_color(1, 1, &grid) == White);
  assert(get_value(1, 1, &grid) == 2);
  grid_free(&grid);
}

static void
test_grid_print(void) {
  grid_t grid;
  grid_allocate(&grid, 3);
  for (int i = 0; i < grid.size; i++) {
    for (int j = 0; j < grid.size; j++) {
      set_value(i, j, &grid, (char) (j + 1));
    }
  }
  set_color(0, 0, &grid, White);
  set_color(0, 1, &grid, Black);

  FILE *output = tmpfile();
  assert(output != NULL);
  grid_print(&grid, output);
  assert(fflush(output) == 0);
  assert(fseek(output, 0, SEEK_SET) == 0);

  char printed[512] = {0};
  assert(fread(printed, 1, sizeof(printed) - 1, output) > 0);
  assert(strstr(printed, "\033[47m 1 \033[0m") != NULL);
  assert(strstr(printed, "\033[40m 2 \033[0m") != NULL);
  assert(strstr(printed, "\033[243m 3 \033[0m") != NULL);

  fclose(output);
  grid_free(&grid);
}

static void
test_grid_consistency_and_connectivity(void) {
  grid_t grid;
  grid_allocate(&grid, 3);
  const char values[3][3] = {
      {1, 2, 3},
      {2, 3, 1},
      {3, 1, 2},
  };
  for (int i = 0; i < grid.size; i++) {
    for (int j = 0; j < grid.size; j++) {
      set_value(i, j, &grid, values[i][j]);
      set_color(i, j, &grid, White);
    }
  }

  assert(unique_white(0, 0, &grid));
  assert(is_consistent(&grid));
  assert(is_valid(&grid));

  bool seen[9] = {false};
  set_color(1, 1, &grid, Black);
  is_connected(0, 0, &grid, seen);
  for (int i = 0; i < 9; i++) {
    assert(seen[i] == (i != 4));
  }
  assert(no_black_adjacent(1, 1, &grid));

  set_color(0, 1, &grid, Black);
  assert(!no_black_adjacent(1, 1, &grid));
  assert(!is_consistent(&grid));
  assert(!is_valid(&grid));
  grid_free(&grid);
}

static void
test_grid_duplicate_white_and_grey(void) {
  grid_t grid;
  grid_allocate(&grid, 3);
  const char values[3][3] = {
      {1, 2, 3},
      {2, 3, 1},
      {3, 1, 2},
  };
  for (int i = 0; i < grid.size; i++) {
    for (int j = 0; j < grid.size; j++) {
      set_value(i, j, &grid, values[i][j]);
      set_color(i, j, &grid, White);
    }
  }

  set_value(0, 1, &grid, 1);
  assert(!unique_white(0, 0, &grid));
  assert(!is_consistent(&grid));

  set_value(0, 1, &grid, 2);
  set_color(0, 1, &grid, Grey);
  assert(is_consistent(&grid));
  assert(!is_valid(&grid));
  grid_free(&grid);
}

/*
  Tests for the heuristics.c functions.
*/

static void
fill_test_grid(grid_t *grid) {
  const char values[3][3] = {
      {1, 2, 3},
      {2, 3, 1},
      {3, 1, 2},
  };
  for (int i = 0; i < grid->size; i++) {
    for (int j = 0; j < grid->size; j++) {
      set_value(i, j, grid, values[i][j]);
    }
  }
}

static void
test_propagate_black(void) {
  grid_t grid;
  grid_allocate(&grid, 3);
  fill_test_grid(&grid);
  set_color(1, 1, &grid, Black);

  assert(propagate_black(&grid));
  assert(get_color(0, 1, &grid) == White);
  assert(get_color(1, 0, &grid) == White);
  assert(get_color(1, 2, &grid) == White);
  assert(get_color(2, 1, &grid) == White);
  assert(!propagate_black(&grid));
  grid_free(&grid);
}

static void
test_propagate_white(void) {
  grid_t grid;
  grid_allocate(&grid, 3);
  fill_test_grid(&grid);
  set_value(0, 1, &grid, 1);
  set_value(1, 0, &grid, 1);
  set_color(0, 0, &grid, White);

  assert(propagate_white(&grid));
  assert(get_color(0, 1, &grid) == Black);
  assert(get_color(1, 0, &grid) == Black);
  assert(!propagate_white(&grid));
  grid_free(&grid);
}

static void
test_sandwiched(void) {
  grid_t grid;
  grid_allocate(&grid, 3);
  fill_test_grid(&grid);
  set_value(0, 2, &grid, 1);
  set_value(2, 2, &grid, 1);

  assert(sandwiched(&grid));
  assert(get_color(0, 1, &grid) == White);
  assert(get_color(1, 2, &grid) == White);
  assert(!sandwiched(&grid));
  grid_free(&grid);
}

static void
test_adjacent(void) {
  grid_t grid;
  grid_allocate(&grid, 3);
  fill_test_grid(&grid);
  set_value(0, 1, &grid, 1);
  set_value(0, 2, &grid, 1);
  set_value(1, 0, &grid, 1);
  set_value(2, 0, &grid, 1);

  assert(adjacent(&grid));
  assert(get_color(0, 2, &grid) == Black);
  assert(get_color(2, 0, &grid) == Black);
  assert(!adjacent(&grid));
  grid_free(&grid);
}

static void
test_solver_v1(void) {
  grid_t grid;
  grid_allocate(&grid, 3);
  fill_test_grid(&grid);

  for (int i = 0; i < grid.size; i++) {
    for (int j = 0; j < grid.size; j++) {
      set_color(i, j, &grid, White);
    }
  }
  assert(solver_v1(&grid));

  set_color(1, 1, &grid, Grey);
  assert(!solver_v1(&grid));
  grid_free(&grid);
}

static const char *const heuristic_grid_paths[] = {
    "tests/grids_student/solvable/s03_01.txt",
    "tests/grids_student/solvable/s03_02.txt",
    "tests/grids_student/solvable/s03_03.txt",
    "tests/grids_student/solvable/s04_01.txt",
    "tests/grids_student/solvable/s04_02.txt",
    "tests/grids_student/solvable/s04_03.txt",
    "tests/grids_student/solvable/s04_04.txt",
    "tests/grids_student/solvable/s05_01.txt",
    "tests/grids_student/solvable/s05_02.txt",
    "tests/grids_student/solvable/s05_03.txt",
    "tests/grids_student/solvable/s05_04.txt",
    "tests/grids_student/solvable/s05_05.txt",
    "tests/grids_student/solvable/s06_01.txt",
    "tests/grids_student/solvable/s06_02.txt",
    "tests/grids_student/solvable/s06_03.txt",
    "tests/grids_student/solvable/s06_04.txt",
    "tests/grids_student/solvable/s06_05.txt",
    "tests/grids_student/solvable/s07_01.txt",
    "tests/grids_student/solvable/s07_02.txt",
    "tests/grids_student/solvable/s07_03.txt",
    "tests/grids_student/solvable/s07_04.txt",
    "tests/grids_student/solvable/s07_05.txt",
    "tests/grids_student/solvable/s08_01.txt",
    "tests/grids_student/solvable/s08_02.txt",
    "tests/grids_student/solvable/s08_03.txt",
    "tests/grids_student/solvable/s08_04.txt",
    "tests/grids_student/solvable/s08_05.txt",
    "tests/grids_student/solvable/s09_01.txt",
    "tests/grids_student/solvable/s09_02.txt",
    "tests/grids_student/solvable/s09_03.txt",
    "tests/grids_student/solvable/s09_04.txt",
    "tests/grids_student/solvable/s10_01.txt",
    "tests/grids_student/solvable/s10_02.txt",
    "tests/grids_student/solvable/s10_03.txt",
    "tests/grids_student/solvable/s10_04.txt",
    "tests/grids_student/solvable/s11_01.txt",
    "tests/grids_student/solvable/s11_02.txt",
    "tests/grids_student/solvable/s11_03.txt",
    "tests/grids_student/solvable/s12_01.txt",
    "tests/grids_student/solvable/s12_02.txt",
    "tests/grids_web/grid_heuristics.txt",
    NULL,
};

static void
test_solver_on_fixtures(void) {
  size_t grid_count = 0;

  for (size_t i = 0; heuristic_grid_paths[i] != NULL; i++) {
    grid_t grid;
    file_parser(&grid, (char *) heuristic_grid_paths[i]);
    assert(solver_v1(&grid));
    grid_free(&grid);
    grid_count++;
  }

  assert(grid_count == 41);
  printf("Heuristics solved %zu fixture grids.\n", grid_count);
}

/*
  Tests for the gridio.c functions.
*/

static const char *const valid_grid_paths[] = {
    "tests/grids_student/weird_form/w01.txt",
    "tests/grids_student/weird_form/w02.txt",
    "tests/grids_student/weird_form/w03.txt",
    NULL,
};

static const char *const invalid_grid_paths[] = {
    "tests/grids_student/weird_form/parser_empty.txt",
    "tests/grids_web/syntax_incorrect.txt",
    "tests/grids_student/weird_form/parser_extra_row.txt",
    "tests/grids_student/weird_form/parser_invalid_char.txt",
    "tests/grids_student/weird_form/parser_missing_row.txt",
    "tests/grids_student/weird_form/parser_long_row.txt",
    "tests/grids_student/weird_form/parser_short_row.txt",
    "tests/grids_student/weird_form/parser_too_small.txt",
    NULL,
};

static const size_t expected_invalid_grid_count = 8;

static const char expected_grids[][25] = {
    {4, 4, 3, 5, 5, 1, 4, 2, 1, 4, 4, 2, 5, 3, 1, 4, 5, 3, 1, 5, 5, 1, 4, 2, 3},
    {1, 2, 3, 1, 1, 2, 2, 1, 3, 2, 1, 1, 4, 3, 1, 2},
    {3, 2, 3, 4, 2, 1, 2, 2, 1, 3, 3, 4, 1, 2, 2, 2},
};

static const int expected_sizes[] = {5, 4, 4};

static void
test_check_char(void) {
  const char *valid_chars = "123456789abcdef";

  for (const char *c = valid_chars; *c != '\0'; c++) {
    assert(check_char(*c));
  }
  assert(!check_char('0'));
  assert(!check_char('g'));
  assert(!check_char('A'));
  assert(!check_char(' '));
}

static void
test_char_to_value(void) {
  for (char c = '1'; c <= '9'; c++) {
    assert(char_to_value(c) == c - '0');
  }
  for (char c = 'a'; c <= 'f'; c++) {
    assert(char_to_value(c) == c - 'a' + 10);
  }
}

static void
test_file_parser(void) {
  for (size_t i = 0; valid_grid_paths[i] != NULL; i++) {
    grid_t grid;
    file_parser(&grid, (char *) valid_grid_paths[i]);

    assert(grid.size == expected_sizes[i]);
    for (int row = 0; row < grid.size; row++) {
      for (int column = 0; column < grid.size; column++) {
        assert(get_value(row, column, &grid) ==
               expected_grids[i][row * grid.size + column]);
      }
    }

    grid_free(&grid);
  }

  size_t rejected_grid_count = 0;
  for (size_t i = 0; invalid_grid_paths[i] != NULL; i++) {
    pid_t child = fork();
    assert(child >= 0);
    if (child == 0) {
      grid_t grid = {0};
      file_parser(&grid, (char *) invalid_grid_paths[i]);
      _exit(EXIT_SUCCESS);
    }

    int status;
    assert(waitpid(child, &status, 0) == child);
    if (!WIFEXITED(status) || WEXITSTATUS(status) != EXIT_FAILURE) {
      fprintf(stderr, "file_parser did not reject %s\n", invalid_grid_paths[i]);
    }
    assert(WIFEXITED(status) && WEXITSTATUS(status) == EXIT_FAILURE);
    rejected_grid_count++;
  }

  assert(rejected_grid_count == expected_invalid_grid_count);
  fprintf(stderr, "file_parser rejected all %zu invalid grids.\n",
          rejected_grid_count);
}

int
main(void) {
  fprintf(stderr, "Running grid.c tests...\n");
  test_grid_allocate_and_free();
  test_grid_values_and_colors();
  test_grid_print();
  test_grid_consistency_and_connectivity();
  test_grid_duplicate_white_and_grey();
  fprintf(stderr, "All grid.c tests passed.\n");

  fprintf(stderr, "Running heuristics.c tests...\n");
  test_propagate_black();
  test_propagate_white();
  test_sandwiched();
  test_adjacent();
  test_solver_v1();
  test_solver_on_fixtures();
  fprintf(stderr, "All heuristics.c tests passed.\n");

  fprintf(stderr, "Running gridio.c tests...\n");
  test_check_char();
  test_char_to_value();
  test_file_parser();
  fprintf(stderr, "All gridio.c tests passed.\n");
  return EXIT_SUCCESS;
}
