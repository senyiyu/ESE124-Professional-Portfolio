#include <stdio.h>
#include <stdlib.h>
#include "stack.h"


static const int DR[4] = {-2, 0, 2, 0};
static const int DC[4] = {0, 2, 0, -2};


int generate_maze(int rows, int cols, unsigned int seed)
{
    // Check the maze size
    if (rows < 3 || cols < 3 || rows > 100 || cols > 100) {
        fprintf(stderr, "Invalid maze size\n");
        return -1;
    }

    
    srand(seed);

    
    int total = rows * cols;

    
    char *grid = malloc(total * sizeof(char));

    if (grid == NULL) {
        return -1;
    }

    
    for (int i = 0; i < total; i++) {
        grid[i] = '*';
    }

    
    Stack *s = stack_create(total);

    if (s == NULL) {
        free(grid);
        return -1;
    }

    int rc = 0;

    
    Cell start = {1, 1};

    int start_index = start.row * cols + start.col;

   
    grid[start_index] = ' ';

    
    if (stack_push(s, start) != 0) {
        rc = -1;
        goto done;
    }

   
    while (!stack_is_empty(s)) {

        Cell cur;

        
        if (stack_peek(s, &cur) != 0) {
            rc = -1;
            goto done;
        }

        
        int directions[4];
        int count = 0;

    
        for (int d = 0; d < 4; d++) {

            int nr = cur.row + DR[d];
            int nc = cur.col + DC[d];

            
            if (nr <= 0 || nr >= rows - 1 ||
                nc <= 0 || nc >= cols - 1) {
                continue;
            }

           
            int next_index = nr * cols + nc;

            
            if (grid[next_index] != '*') {
                continue;
            }

           
            directions[count] = d;
            count++;
        }

      
        if (count == 0) {
            stack_pop(s, &cur);
            continue;
        }

        
        int d = directions[rand() % count];

       
        int nr = cur.row + DR[d];
        int nc = cur.col + DC[d];

       
        int wall_row = (cur.row + nr) / 2;
        int wall_col = (cur.col + nc) / 2;

       
        grid[wall_row * cols + wall_col] = ' ';

       
        grid[nr * cols + nc] = ' ';

        Cell next = {nr, nc};

      
        if (stack_push(s, next) != 0) {
            rc = -1;
            goto done;
        }
    }


    grid[start_index] = 'S';

    int exit_row = rows - 2;
    int exit_col = cols - 2;

  
    if (exit_row % 2 == 0) {
        exit_row--;
    }

    if (exit_col % 2 == 0) {
        exit_col--;
    }


    if (exit_row == 1 && exit_col == 1) {

   
        grid[1 * cols + 2] = 'E';
    }
    else {
        grid[exit_row * cols + exit_col] = 'E';
    }

    printf("%d %d\n", rows, cols);

  
    for (int r = 0; r < rows; r++) {

        for (int c = 0; c < cols; c++) {

            printf("%c", grid[r * cols + c]);
        }

        printf("\n");
    }

done:

    free(grid);

    // Destroy the stack
    stack_destroy(s);

    return rc;
}