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

    if(is_consistent(&grid)){
        fprintf(stdout, "consistent\n");
    } else {
        fprintf(stdout, "not consistent\n");
    }

    set_color(1, 2, &grid, Black);

    if(is_consistent(&grid)){
        fprintf(stdout, "consistent\n");
    } else {
        fprintf(stdout, "not consistent\n");
    }

    set_color(1, 0, &grid, Black);
    set_color(0, 1, &grid, Black);
    set_color(1, 1, &grid, Grey);

    if(is_consistent(&grid)){
        fprintf(stdout, "consistent\n");
    } else {
        fprintf(stdout, "not consistent\n");
    }

    set_color(1, 0, &grid, White);
    set_color(1, 1, &grid, White);

    if(is_consistent(&grid)){
        fprintf(stdout, "consistent\n");
    } else {
        fprintf(stdout, "not consistent\n");
    }

    set_value(1, 1, &grid, 0x05);

    if(is_consistent(&grid)){
        fprintf(stdout, "consistent\n");
    } else {
        fprintf(stdout, "not consistent\n");
    }

    grid_free(&grid);

    fclose(fp);
    return(0);
}