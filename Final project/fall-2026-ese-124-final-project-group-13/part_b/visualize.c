#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

#include "search.h"
#include "maze.h"
#include "queue.h"
#include "stack.h"

static const int DR[4] = {-1, 0, 1, 0};
static const int DC[4] = {0, 1, 0, -1};


static void delay(void)
{
#ifdef _WIN32
    Sleep(200);
#else
    struct timespec t = {0, 200000000};
    nanosleep(&t, NULL);
#endif
}


static void display(const Maze *m,
                    const unsigned char *visited,
                    Cell cur, int step, const char *algo)
{
   
    printf("\033[2J\033[H");

    printf("%s Visualization\n", algo);
    printf("Step #%d\n\n", step);

  
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {

            int index = r * m->cols + c;
            char ch = m->grid[r][c];

            if (r == cur.row && c == cur.col) {
                printf("\033[33mX");
            }

       
            else if (ch == '*') {
                printf("\033[90m*");
            }

          
            else if (ch == 'E') {
                printf("\033[32mE");
            }

           
            else if (ch == 'S') {
                printf("\033[35mS");
            }

     
            else if (visited[index]) {
                printf("\033[34mo");
            }

            
            else {
                printf("%c", ch);
            }

           
            printf("\033[0m");
        }

        printf("\n");
    }

   
    fflush(stdout);

    delay();
}


static int visualize(const Maze *m, Algo algo)
{
   
    int total = m->rows * m->cols;

   
    unsigned char *visited = calloc(total, sizeof(unsigned char));

  
    Queue *q = NULL;
    Stack *s = NULL;

    int rc = 0;
    int steps = 0;
    int found = 0;

   
    if (visited == NULL) {
        rc = -1;
        goto done;
    }

  
    int start_index = m->start.row * m->cols + m->start.col;

  
    visited[start_index] = 1;

    
    if (algo == ALGO_BFS) {

        q = queue_create(total);

        if (q == NULL || queue_enqueue(q, m->start) != 0) {
            rc = -1;
            goto done;
        }
    }

    else {

        s = stack_create(total);

        if (s == NULL || stack_push(s, m->start) != 0) {
            rc = -1;
            goto done;
        }
    }

    while (1) {

        Cell cur;

     
        if (algo == ALGO_BFS) {

            if (queue_dequeue(q, &cur) != 0) {
                break;
            }
        }

        else {

            if (stack_pop(s, &cur) != 0) {
                break;
            }
        }

      
        steps++;

       
        int is_exit = maze_is_exit(m, cur.row, cur.col);

        
        if (!is_exit) {

            for (int d = 0; d < 4; d++) {

            
                int nr = cur.row + DR[d];
                int nc = cur.col + DC[d];

               
                if (!maze_is_open(m, nr, nc)) {
                    continue;
                }

             
                int next_index = nr * m->cols + nc;

              
                if (visited[next_index] != 0) {
                    continue;
                }

                
                visited[next_index] = 1;

               
                Cell next = {nr, nc};

               
                if (algo == ALGO_BFS) {

                    if (queue_enqueue(q, next) != 0) {
                        rc = -1;
                        goto done;
                    }
                }

                else {

                    if (stack_push(s, next) != 0) {
                        rc = -1;
                        goto done;
                    }
                }
            }
        }

        
        if (algo == ALGO_BFS) {
            display(m, visited, cur, steps, "BFS");
        }

        else {
            display(m, visited, cur, steps, "DFS");
        }

        if (is_exit) {
            found = 1;
            break;
        }
    }

   
    if (found) {
        printf("\nExit reached!\n");
    }

    else {
        printf("\nNo path to an exit.\n");
    }

    printf("Total steps: %d\n", steps);

done:

  
    free(visited);

   
    queue_destroy(q);
    stack_destroy(s);

    return rc;
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        printf("Usage: visualize bfs|dfs <maze>\n");
        return 1;
    }

   
    Algo algo;

    if (strcmp(argv[1], "bfs") == 0) {
        algo = ALGO_BFS;
    }

    else if (strcmp(argv[1], "dfs") == 0) {
        algo = ALGO_DFS;
    }

    else {
        printf("Invalid algorithm\n");
        return 1;
    }

    Maze m;
    char err[160];

  
    if (maze_load(argv[2], &m, err, sizeof(err)) != 0) {
        fprintf(stderr, "error: %s\n", err);
        return 1;
    }

    
    int rc = visualize(&m, algo);

   
    maze_free(&m);

   
    if (rc != 0) {
        fprintf(stderr, "error: out of memory\n");
        return 1;
    }

    return 0;
}