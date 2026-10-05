#include <stdio.h>
#include "../include/grid.h"

int main() {
    
    FILE *fp = fopen("test.txt", "w");

    grid_t grid;

    grid_allocate(&grid, 10);

    for(int i = 0; i < grid.size; i++){
        for (int j = 0; j < grid.size; j++) {
            set_value(i, j, &grid, 0x03);
            get_color(i, j, &grid);
        }
    }


    set_color(0, 0, &grid, White);
    char val = get_color(0, 0, &grid);
    fprintf(stdout,"%x\n",val);


    grid_print(&grid, fp);

    grid_free(&grid);

    fclose(fp);
    return(0);
}