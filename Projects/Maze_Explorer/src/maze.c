/* Maze file loader and cell queries. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "maze.h"

/* GIVEN. Reads one line into buf (at most cap chars; buf must hold cap + 1).
 * Strips '\r' and '\n' so Windows (CRLF) files load the same as Mac/Linux.
 * Returns the length, or -1 at end of file. Sets *too_long if the line had
 * more than cap characters. */
static int read_line(FILE *f, char *buf, int cap, int *too_long)
{
    int ch, n = 0;
    *too_long = 0;
    ch = getc(f);
    if (ch == EOF)
        return -1;
    while (ch != EOF && ch != '\n') {
        if (ch != '\r') {
            if (n < cap)
                buf[n++] = (char)ch;
            else
                *too_long = 1;
        }
        ch = getc(f);
    }
    buf[n] = '\0';
    return n;
}

/* GIVEN. 1 if ch may appear in a maze row. */
static int valid_char(char ch)
{
    return ch == '*' || ch == ' ' || ch == 'S' || ch == 'E' || (ch >= '1' && ch <= '9');
}

int maze_load(const char *path, Maze *m, char *err, size_t errlen)
{
    memset(m, 0, sizeof *m);
   

    /* TODO (handout A1). On ANY problem: write a one-line reason with
     * snprintf(err, errlen, ...), free what you allocated, return -1.
     *  1. fopen the file ("cannot open ...").
     *  2. Read the header line; it must be exactly two integers ROWS COLS,
     *     each 1..MAZE_MAX_DIM. Hint: sscanf(line, "%d %d %c", ...) == 2.
     *  3. malloc m->grid (ROWS pointers) and each row (COLS + 1 chars).
     *  4. Read exactly ROWS lines with read_line(f, buf, COLS, &too_long):
     *       - fewer lines than ROWS          -> error
     *       - too_long set                   -> error
     *       - short line: pad with '*'
     *       - any char failing valid_char    -> error
     *  5. Record m->start at 'S', count m->open_cells (every non-'*').
     *  6. Exactly one 'S' and at least one 'E', otherwise error.
     *  7. fclose and return 0.                                          */
    // open a file safely
    FILE *f = fopen (path, "r");
    if (f == NULL){
       
        snprintf(err, errlen, "cannot open %s", path); //snprintf save the content to a string array and has limited length
        return -1;
    }

   
    char buf[MAZE_MAX_DIM+1]; //buff 1001
    int too_long;
    char extra;

    //read and validate the header not larger than max and two number
    if(read_line(f, buf, MAZE_MAX_DIM, &too_long)==-1 || too_long ||sscanf(buf, "%d %d %c", &m->rows, &m->cols, &extra)!= 2|| m->rows <1 || m->rows >MAZE_MAX_DIM || m->cols < 1 || m->cols> MAZE_MAX_DIM){
        snprintf(err, errlen, "bad header");
        fclose(f);
        maze_free(m);
        return -1;
    }

    m->grid = malloc(m->rows * sizeof(char *)); //char **grid
    if(m->grid ==NULL){
        snprintf(err, errlen, "out of memory");
        fclose(f);
        maze_free(m);
        return -1;
    }
     // Initialize all row pointers to NULL
    for (int r = 0; r < m->rows; r++) {
        m->grid[r] = NULL;
    }


   
    int start_count =0;
    int exit_count =0;

    //read each maze row
    for(int r=0; r<m->rows; r++){
        //Read one line from the file
        int len = read_line (f, buf, m->cols, &too_long);// m->cols how many effective character
        //check if the file has enough rows
        if(len == -1){
            snprintf(err, errlen, "too few rows");
            fclose(f);
            maze_free(m);
            return -1;
        }
        //Check if the row is too long
        if(too_long){
            snprintf(err, errlen, "row too long");
            fclose(f);
            maze_free(m);
            return -1;
        }

        // Allocate memorry for the current row
        m->grid[r] = malloc((m->cols + 1) * sizeof(char)); //+1 cause\0

        if(m->grid[r]==NULL){
            snprintf(err, errlen, "out of memory");
            fclose(f);
            maze_free(m);
            return -1;
        }
        //read each cell in the row
        for(int c=0; c< m->cols; c++){
            char ch;
            //Use the file character if it exists
            if (c <len){
                ch = buf[c];
            }
            else{
                ch ='*'; //PAD short rows with walls
            }

         
            if(!valid_char(ch)){
                snprintf(err, errlen, "invlid character");
                fclose(f);
                maze_free(m);
                return -1;
            }
            
          
            m->grid[r][c] = ch;

            //Count all open cells
            if (ch!= '*'){
                m->open_cells++;

            }

            //record the starting position
            if (ch == 'S'){
                m->start.row = r;
                m->start.col = c;
                start_count++;
            }
            //count the exits
            if(ch == 'E'){
                exit_count++;
            }

        }

        
        m->grid[r][m->cols]= '\0';
        
    }
    // check if there are extra rows 
    //if text has more row than the header free the maze.
    if(read_line(f, buf, m->cols, &too_long)!= -1){
        snprintf(err, errlen, "too many rows");
        fclose(f);
        maze_free(m);
        return -1;
    }

  
    if (start_count != 1) {
        snprintf(err, errlen, "maze must have exactly one 'S' (found %d)", start_count);
        fclose(f);
        maze_free(m);
        return -1;
    }

   
    if (exit_count == 0) {
        snprintf(err, errlen, "missing exit");
        fclose(f);
        maze_free(m);
        return -1;
    }

    //close the file 
    fclose(f);
    return 0;


    snprintf(err, errlen, "maze_load is not implemented yet");
    return -1;
}

void maze_free(Maze *m)
{
    if (m->grid != NULL) {
        for (int r = 0; r < m->rows; r++)
            free(m->grid[r]);
        free(m->grid);
    }
    memset(m, 0, sizeof *m);
}

int maze_in_bounds(const Maze *m, int r, int c)
{
    return r >= 0 && r < m->rows && c >= 0 && c < m->cols;
}

int maze_is_open(const Maze *m, int r, int c)
{
    return maze_in_bounds(m, r, c) && m->grid[r][c] != '*';
}

int maze_is_exit(const Maze *m, int r, int c)
{
    return maze_in_bounds(m, r, c) && m->grid[r][c] == 'E';
}
