#include <stdio.h>
#include "../include/grid.h"

int main() {
    
    FILE *fp = fopen("test.txt", "w");

    grid_t grid;

    grid_allocate(&grid, 10);

    for(int i = 0; i < grid.size; i++){
        for (int j = 0; j < grid.size; j++) {
            grid.grid[i][j] |= 0x0F;
        }
    }


    set_color(0, 0, &grid, White);
    char val = grid.grid[0][0];
    val = val >> 4; 
    fprintf(stdout,"%x\n",val);


    grid_print(&grid, fp);

    grid_free(&grid);

    fclose(fp);
    return(0);
}