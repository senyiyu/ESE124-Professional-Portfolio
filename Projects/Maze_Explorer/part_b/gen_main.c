#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "generator.h"


int original_main(int argc, char **argv);

int main(int argc, char **argv)
{
   
    if (argc >= 2 && strcmp(argv[1], "gen") == 0) {

       
        if (argc != 5) {
            fprintf(stderr, "Usage: maze gen ROWS COLS SEED\n");
            return 2;
        }

      
        int rows = atoi(argv[2]);
        int cols = atoi(argv[3]);
        unsigned int seed = (unsigned int)strtoul(argv[4], NULL, 10);

      
        if (generate_maze(rows, cols, seed) != 0) {
            return 1;
        }

        return 0;
    }

    return original_main(argc, argv);
}