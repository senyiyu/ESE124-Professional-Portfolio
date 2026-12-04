/* Play mode: move with arrows or WASD, collect points, reach E in 60 s. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game.h"
#include "term.h"

typedef struct {
    int    rows, cols;
    char **grid;     /* private copy: erase collected points here, not in Maze */
    Cell   pos;
    int    score;
    int    moves;
    int    at_exit;
} Game;

/* TODO: return a uniformly random cell whose character is ' '.
 * Never a wall, an exit, 'S' or a point cell. Use rand(); srand is
 * already called for you. Count the candidates first, then pick one. */

 //randomly select an empty cell
static Cell random_start(const Maze *m)
{
    int count = 0;

    //count all empty cell
    for(int r=0; r < m->rows; r++){
        for(int c=0; c< m->cols; c++){
            if(m->grid[r][c] == ' '){
                count++;
            }
        }
    }

    //No empty cell is available 
    // Invalid result no start point is avalible
    if(count == 0){
        Cell invalid ={-1, -1};
        return invalid;
    }

    //Randomly select one empty cell
    
    int target = rand()%count;

    //Find the slected empty cell
    for(int r = 0; r < m->rows; r++){
        for(int c = 0; c<m->cols; c++){
            if(m -> grid[r][c]== ' '){          //find empty cell
                if(target == 0){                //if rand target is not equal to 0 --
                    Cell start = {r, c};        //until target ==0 and find the start
                    return start;
                }
                target--;
            }
        }
        
       
    }
    Cell invalid ={-1, -1};
    return invalid;


    
}

/* TODO: move one cell for KEY_UP / KEY_DOWN / KEY_LEFT / KEY_RIGHT.
 *  - out of bounds or '*': do nothing (not a move)
 *  - otherwise move, moves++
 *  - on '1'..'9': add the value to score and erase it to ' ' (collect once)
 *  - on 'E': set at_exit = 1                                              */
static void apply_key(Game *g, int key)
{
    //copy the current position
    int r = g->pos.row;
    int c = g->pos.col;

    //Calculate the new position
    if(key == KEY_UP){
        r--;
    }
    else if (key == KEY_DOWN) {
        r++;
    } 
    else if (key == KEY_LEFT) {
        c--;
    } 
    else if (key == KEY_RIGHT) {
        c++;
    } 
    else {
        return;
    }

    //check if the new position is outside the maze
     if (r < 0 || r >= g->rows || c < 0 || c >= g->cols) {
        return;
    }
    // Get the character at the new postion
    char ch = g->grid[r][c]; //get r and c character to ch

    //Do not move into a wall
    if (ch == '*') {
        return;
    }

    //Update the player position
    g->pos.row = r;
    g->pos.col = c;
    

    //count the valid move
    g->moves++; //* and  outside maze dont add moves.

    //Collect points
    if (ch >= '1' && ch <= '9') {

        g->score += ch - '0';

        // Remove the collected point
        g->grid[r][c] = ' '; //update the point cell to ' '
    }

    //check if the player reaches an exit
    if (ch == 'E'){
        g->at_exit =1;
    }


}

/* GIVEN. Draws the board with 'X' at the player. */
static void render(const Game *g, int secs_left)
{
    term_clear();
    for (int r = 0; r < g->rows; r++) {
        for (int c = 0; c < g->cols; c++)
            putchar(r == g->pos.row && c == g->pos.col ? 'X' : g->grid[r][c]); //current position shows X
        putchar('\n');
    }
    printf("\nScore: %d   Time left: %2ds   (arrows/WASD move, q quits)\n", g->score, secs_left);
    fflush(stdout);
}

int game_play(const Maze *m, const GameOptions *opt)
{
    Game g;
    const char *end = "time";
    int rc = 0;

    /* GIVEN: copy the grid so points can be erased. */
    memset(&g, 0, sizeof g);
    g.rows = m->rows;
    g.cols = m->cols;
    g.grid = calloc((size_t)m->rows, sizeof *g.grid);
    if (g.grid == NULL)
        return 1;
    for (int r = 0; r < m->rows; r++) {
        g.grid[r] = malloc((size_t)m->cols + 1);
        if (g.grid[r] == NULL) {
            rc = 1;
            goto done;
        }
        memcpy(g.grid[r], m->grid[r], (size_t)m->cols + 1);
    }

    /* GIVEN: starting cell. --start is used by the grader. */
    if (opt->has_start) {
        char ch = maze_in_bounds(m, opt->start.row, opt->start.col)
                      ? m->grid[opt->start.row][opt->start.col] : '*';
        if (ch == '*' || ch == 'E') {
            fprintf(stderr, "error: --start must be an open cell that is not an exit\n");
            rc = 1;
            goto done;
        }
        g.pos = opt->start;
    } else {
        srand(opt->has_seed ? opt->seed : (unsigned int)time(NULL));
        g.pos = random_start(m);
    }
    Cell start = g.pos;

    /* GIVEN: scripted mode (--keys) used by the grader. Output format is fixed. */
    if (opt->keys != NULL) {
        end = "keys";
        for (const char *k = opt->keys; *k && !g.at_exit; k++) {
            int key = term_map_char((unsigned char)*k);
            if (key == KEY_QUIT) {
                end = "quit";
                break;
            }
            apply_key(&g, key);
        }
        if (g.at_exit)
            end = "exit";
        printf("start: (%d, %d)\nscore: %d\nmoves: %d\nend: %s\n",
               start.row, start.col, g.score, g.moves, end);
        goto done;
    }

    /* TODO: the interactive game loop.
     *  - term_init(), remember t0 = time(NULL), render once
     *  - loop: compute seconds left from opt->time_limit; stop at 0 (end = "time")
     *          key = term_read_key(100)   <- never blocks more than 0.1 s, so
     *                                        the timer works with no key press
     *          KEY_NONE -> continue;  KEY_QUIT -> end = "quit", stop
     *          otherwise apply_key, render; stop if g.at_exit (end = "exit")
     *  - term_restore() BEFORE printing the final score
     *  - print: Game over (<reason>). Score: S in M moves, T s used.        */
    
     term_init();

    
     time_t t0= time(NULL);

     //Display the initial game board
     render(&g, opt->time_limit);

     while(1){
        //calculate the elapsed time
        int elapsed = (int)difftime(time(NULL), t0); //time different

        //Calculate the remaining time
        int secs_left = opt-> time_limit - elapsed;

        //stop if the limit is reached
        if (secs_left <= 0){
            end= "time";
            break;
        } 

      
        int key = term_read_key(100);

        //Checck the time again after waiting for input
        elapsed = (int)difftime(time(NULL), t0); // if dont check again, 
        secs_left = opt->time_limit - elapsed;   //the program let player can move one more time after time out

        if(secs_left <= 0){
            end = "time";;
            break;
        }

  
       if(key == KEY_NONE){
        continue;
       }


       if(key == KEY_QUIT){
        end = "quit";
        break;
       }

     
       apply_key(&g, key);

   
       render(&g, secs_left);

      
       if(g.at_exit){
        end = "exit";
        break;
       }
     }
   
    term_restore();

  
    int used = (int)difftime(time(NULL), t0);

    printf("Game over (%s). Score: %d in %d moves, %d s used.\n", end, g.score, g.moves, used);

done:
    for (int r = 0; r < g.rows; r++)
        free(g.grid[r]);
    free(g.grid);
    return rc;
}
