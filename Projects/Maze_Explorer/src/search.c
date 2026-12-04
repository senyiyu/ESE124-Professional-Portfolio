/* BFS (Queue) and iterative DFS (Stack) on a grid maze. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"
#include "search.h"
#include "stack.h"

/* Neighbor order is fixed by the handout: Up, Right, Down, Left. */
static const int DR[4] = { -1, 0, 1, 0 };
static const int DC[4] = { 0, 1, 0, -1 };

/* GIVEN. Prints one --trace block. Call it once per step, AFTER you have
 * added the current cell's neighbors (and before you stop at an exit).
 * visited is a rows*cols array indexed [r * cols + c]; pass the container
 * you are using and NULL for the other one. */
static void trace_step(const Maze *m, const unsigned char *visited, Cell cur,
                       int step, Algo algo, const Queue *q, const Stack *s)
{
    printf("Step #%d\n", step);
    if (algo == ALGO_BFS) {
        printf("Queue: ");
        queue_print(q);
    } else {
        printf("Stack: ");
        stack_print(s);
    }
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            char ch = m->grid[r][c];
            if (r == cur.row && c == cur.col)
                ch = 'X';
            else if (ch == ' ' && visited[r * m->cols + c])
                ch = 'o';
            putchar(ch);
        }
        putchar('\n');
    }
    putchar('\n');
}

int search_run(const Maze *m, Algo algo, int trace, SearchResult *res)
{    //initialize the search result
    memset(res, 0, sizeof *res);
    res->path_len = -1;
   

    /* TODO (handout A4). One function, two containers:
     *   algo == ALGO_BFS -> your Queue,  algo == ALGO_DFS -> your Stack.
     *  1. calloc visited[rows*cols]; malloc parent[rows*cols] (all -1).
     *  2. Mark S visited, add S to the container, max_container = 1.
     *  3. While you can remove a cell `cur` (dequeue / pop):
     *       steps++
     *       if cur is NOT an exit: for d = 0..3 (Up, Right, Down, Left)
     *           neighbor open and not visited ->
     *               mark visited NOW, parent = cur, add it,
     *               update max_container
     *       if (trace) trace_step(...)
     *       if cur IS an exit: found = 1, exit = cur, stop.
     *  4. If found: walk parent[] back from the exit to S, then fill
     *     res->path (S first) and res->path_len (number of moves).
     *  5. Free visited, parent and the container. Never modify m->grid.  */
    
     //calculate the total number of cells
    int total = m->rows * m->cols;

    //Allocate memory for visited and parent arrays
    //if we dont have visited  it may casue from AtoB and BtoA
    unsigned char *visited =calloc(total, sizeof(unsigned char)); // calloc distribute memory and set 0
    // unsigned char is 1byte

    //parent: record each cell index where comes from
    int *parent = malloc(total * sizeof(int));

    //create container pointers
    Queue *q = NULL;
    Stack *s =NULL;

    int rc = 0; //return code rc= 0 success rc=-1 error

   
    if(visited ==NULL || parent == NULL){
        rc = -1;
        goto done;// free all memory
    }

    //initialize all partent valies to -1
    for (int i = 0; i <total; i++){
        parent[i] = -1;   //all parent array set to -1
    }

   
    int start_index = m->start.row * m->cols +m->start.col; //index =row * cols +col 
    //because parent and visited use index, and we have to change 2d array to index

    //Mark the starting cell as visited
    // for example start_index =12; visted[12]=1
    visited[start_index] = 1;

    //Create a queue for BFS
    if(algo == ALGO_BFS){
        q = queue_create(total); //create a queue and initial capacity is total
        //q creation fialed or let S add into queue, 0 is success none 0 is failed 
        if(q==NULL || queue_enqueue(q, m->start)!=0){
            rc = -1;
            goto done;
        }
    }
    else {
        //create a stack for DFS
        s = stack_create(total);
        //s creation fialed or let S add into stack 0 is success none 0 is failed
        if(s==NULL || stack_push(s, m->start)!=0){
            rc = -1;
            goto done;
        }
    }
    // The container initially contains the starting cell
    //Max_container:The maximum number of cells being processed at the same time during the search
    res->max_container = 1;
    
    //Search the maze
    //stop: find exit "break", program error "goto done", and queue(stack) is empty "break"
    while(1){
        Cell cur; // save current cell  such as cur.row=2; cur.col=3

        //remove the next cell from the container
        // Pass the address of cur so the function can update it.
        if(algo == ALGO_BFS){
            if(queue_dequeue(q, &cur)!=0){ 
               break;               
            }
        }
        else{
            if(stack_pop(s,&cur)!=0){
                break;
            }
        }
       
        res->steps++; 

        //calculate the current cell index
        int cur_index = cur.row *m->cols + cur.col;
        

        //check whether the current cell is an exit
        int is_exit = maze_is_exit(m, cur.row, cur.col);  //is_exit =1 exit
        //is_exit =0 not an exit

        //only explore neighbors if the current cell is not an exit
        if(!is_exit){
            //check up, right, down. left

            for(int d = 0; d< 4; d++){
                //calculated the neighbor position up donw left right
                int nr = cur.row + DR[d];
                int nc = cur.col + DC[d];

                //skip walls and out of bounds position
                if(!maze_is_open(m, nr, nc)){   
                    continue;
                
                }

                //calculate the neighbor index
                //nr =2; nr =4 m->cols=5 next_index=2*5 +4
                int next_index = nr*m->cols+nc;

                //skip visited cells
                if(visited[next_index]!= 0){
                    continue;
                }
                //Mark the neighbor as visited
                visited[next_index]=1;

                //record where the neigbor came from
                parent[next_index] = cur_index;

                //Create the neighbor cell
                Cell next={nr, nc};

                int size;

                //Add the neighbor to the correct container

                if(algo == ALGO_BFS){
                    if(queue_enqueue(q, next)!= 0){
                        rc = -1;
                        goto done;
                    }
                    size = queue_size(q);

                }
                else{
                    if(stack_push(s,next)!=0){
                        rc=-1;
                        goto done;
                    }
                    size = stack_size(s);
                }

                //update the maximum container size
                //size is the number of cell in queue or stack  size can be increased and decreased
                //max_container:maximum size             
                //steps: how many cell are processed
                 if (size > res->max_container){
                    res->max_container =size;
                }
            }
        }
        // print the trace after processing neighbors
        if(trace){
            trace_step(m, visited, cur, res->steps, algo, q, s );
        }
        //stop searching if an exit is reached
        if(is_exit){
            res->found =1;
            res->exit = cur;
            break;
        }
    }
    //Reconstruuct the path if an exit was found
    if(res->found){
        //calculate the exit index
        int exit_index = res->exit.row * m->cols + res->exit.col;
        int index = exit_index;
        int length = 0;
        // walk backward from the exit to the start 
        while(index !=start_index){
            index = parent[index];
            length++;
        }
        //save the number of moves
        res->path_len = length;

        //Allocate memory for the complete path
        res->path =malloc((length+1)*sizeof(Cell));

        if(res->path == NULL){
            rc = -1;
            goto done;
        }
        //start from the exit again
        index = exit_index;

        //Fill the path backward so the start comes first
        for(int i = length; i>= 0; i--){
            ///convert the index back to row and column
            res->path[i].row = index / m->cols;
            res->path[i].col = index % m->cols;

            //move to parent cell
            index = parent[index];
        }

    }
    done:
    //free temporary memory
    free(visited);
    free(parent);

    //destroy the containers
    queue_destroy(q);
    stack_destroy(s);

    //Free the result if an error occurred
    if (rc!=0){
        search_result_free(res);
        res->found = 0;
        res-> path_len= -1;
    }
    return rc;
}

void search_result_free(SearchResult *res)
{
    free(res->path);
    res->path = NULL;
}

int search_farthest(const Maze *m, Cell *far, int *dist)
{
    /* TODO: full BFS from m->start with a dist[rows*cols] array (-1 = not
     * reached). Exits are ordinary open cells here: do not stop at them.
     * Report the FIRST cell you dequeue that has the largest distance
     * (update only when dist is strictly greater). */

    
    // Calculate the total number of cells
    int total = m->rows * m->cols;

    // Allocate the distance array
    int *distance = malloc(total * sizeof(int));

    if (distance == NULL)
        return -1;

    //dont need visited, distance[next_index]!= -1 already shows visited 
        // Initialize all distances to -1
    for (int i = 0; i < total; i++) {
        distance[i] = -1;
    }

    // Create a queue for BFS
    Queue *q = queue_create(total);

    if (q == NULL) {
        free(distance);
        return -1;
    }

    // Initialize the farthest cell
    //far->row = m->start.row;
    //far->col = m->start.col;
    *far = m->start;
    *dist = 0;

    // Calculate the starting index
    int start_index = m->start.row * m->cols + m->start.col;

    // The distance from the start to itself is zero
    distance[start_index] = 0;

    // Add the starting cell to the queue
    if (queue_enqueue(q, m->start) != 0) {
        free(distance);
        queue_destroy(q);
        return -1;
    }

    Cell cur;

    // Continue BFS until the queue is empty
    while (1) {

         //remove the next cell from the container
        if (queue_dequeue(q, &cur) != 0) {
             break; //empty then break
                }


        // Calculate the current cell index
        int cur_index = cur.row * m->cols + cur.col;

        // Update the farthest cell if the distance is larger
        if (distance[cur_index] > *dist) {

            *dist = distance[cur_index];
            *far = cur; //save the cell
           }

        // Check all four neighbors
        for (int d = 0; d < 4; d++) {

            int nr = cur.row + DR[d];
            int nc = cur.col + DC[d];

            
            if (!maze_is_open(m, nr, nc))
                continue;

            // Calculate the neighbor index
            int next_index = nr * m->cols + nc;

            
            if (distance[next_index] != -1)
                continue;

           
            distance[next_index] = distance[cur_index] + 1;

         
            Cell next = {nr, nc};

           
            if (queue_enqueue(q, next) != 0) {
                free(distance);
                queue_destroy(q);
                return -1;
            }
        }
    }

    // Free all temporary memory
    free(distance);
    queue_destroy(q);

    return 0;
}
