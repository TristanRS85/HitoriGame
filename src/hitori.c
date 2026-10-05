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
    set_color(1, 1, &grid, Black);
    set_value(0, 0, &grid, 0x0F);
    char val = get_color(0, 0, &grid);
    fprintf(stdout,"color: %x\n",val);
    fprintf(stdout,"val: %x\n",get_value(0, 0, &grid));

    grid_print(&grid, stdout);
    grid_print(&grid, fp);

    grid_free(&grid);

    fclose(fp);
    return(0);
}