# ESE 124 Professional Portfolio

## About me
*Last updated: December 4, 2026*

My name is Senyi Yu. I am currently a junior majoring in Electrical Engineering at Stony Brook University. I am interested in power electronics, circuit design, and C programming.

## Maze Explorer

**What it does:** Maze Explorer is a C program that allows users to load, explore, and solve mazes. 
Users can automatically find the exit using Breadth-First Search (BFS) or Depth-First Search (DFS), or manually explore the maze in play mode. 
Additionally, this project includes random maze generation, live visualization, automated unit testing, and memory safety checks.

**What I did:** I implemented a Queue using a circular array and a Stack using a dynamically array. 
Both data structures support dynamic resizing, allowing their capacity to increase when they become full. 
I also worked on the maze searching algorithms, including BFS and DFS, and implemented features in the game mode, such as player movement, score tracking, and random starting positions.
Finally, I tested and debugged the program to improve its reliability and ensure that it could be compiled using both GCC and Clang without warnings.

**What I learned:** Through this project, I learned how to organize a large C program into separate source and header files, making the code easier to maintain and debug. 
I also improved my understanding of pointers, memory management, and error handling. 
For example, I used memory safety tools to check for memory leaks and invalid memory access. 
Additionally, I gained practical experience using GitHub for version control and Makefiles to automate the compilation and testing process.

**How to run it:** 
The program supports maze dimensions of up to 1000 × 1000, allowing users to explore and solve mazes containing up to one million cells. 

First, navigate to the project directory and compile the program:
cd Projects/Maze_Explorer
make

GIVEN maze files: m1_small.txt, m2_loops.txt, m3_no_exit.txt, m4_ragged.txt, m5_bad.txt
### 1. Search Mode

If users just want to see the result, you can type (bfs for m1_small.txt):

./maze bfs mazes/m1_small.txt

The above command use the Breadth-First Searchh (BFS) algorithm to find the exit of m1_small.txt and display the search result. You can replace bfs with dfs to use the Depth-First search algorithm or replace m1_small. txt with another provided mzae file to test different maze layouts. 

if users want to see single steps for the search, you can type (for m1_small.txt with bfs search):

./maze bfs mazes/m1_small.txt --trace


Also if users want to compare the performance of BFS and DFS, they can type (For m1_small.txt ):

./maze compare mazes/m1_small.txt

NOTE:* is the wall, o is the path or visited cells based on the algorithm, S is the start point,  X is the current position, #1-9 is the collectible points, ' ' represents an empty cell and E is the exit. m5_bad.txt and m3_no_exit.txt are used to test the program's error handling and its ability to handle mazes without a valid exit. m4_ragged.txt tests how the program handles uneven row lengths by padding shorter rows with walls.



### PLAY MODE
If users want to manually explore a specifc maze in play mode with defult time limit (60s), they can type (for m1_small.txt):

./maze play mazes/m1_small.txt

In play mode, users can control their movement using the arrow keys or WASD and collect points while exploring the maze. The goal is to reach the exit within 60 seconds. The program displays the current score and remaining time during the game. Users can also press q to quit the game. When the game ends, the program displays the final score, the total number of moves, and the time used.

If users want to manually explore a specifc maze in play mode with a custom time limit, they can type (for m1_small.txt):

./maze play mazes/m1_small.txt --time 120

If users want to manually explore a specifc maze in play mode with a custom stating position, they can type (for m1_small.txt):

./maze play mazes/m1_small.txt --start 1,1

If users want to manually explore a specifc maze in play mode with a random seed, they can type (for m1_small.txt and seed 10):

./maze play mazes/m1_small.txt --seed 10

(This command uses a fixed random seed to generate the same starting position each time in the same runtime environment.)

**Possible Game Outcomes:**
- Game over (exit): the player successfully reached the exit. 
- Game over (quit): The player manually quit the game by pressing q. 
- Game over (time): The player ran out of time before reaching the exit 

### 3. unit testing

If users want to check all the given maze automatically 
                          
make
make test
make grade

- make: Compiles the program
- make test: runs unit tests for check queue and stack 
- make grade: Tests the provided maze files and compares the actual results with the expected results.

When users push the code to GitHub, GitHub Actions automatically runs the configured tests to check whether the code works correctly. 

### 4. Zero Warning builds
If users want to check whether the program can be compiled without warnings using different C compilers, they can type:

make gcc
make clang

- make gcc: Compiles the program using GCC.
- make clang: Compiles the program using Clang.

### 5. Memory leak
If users want to check memory leak, they can type:

make asan

This command uses AddressSanitizer and UndefinedBehaviorSanitizer to help detect memory-related issues

### 6. Live Visualization
If users want to visualize the search process step by step, they can type(for m1_small.txt for bfs):

make r6
./part_b/visualize bfs mazes/m1_small.txt

- make r6 :Compiles the live visualization program.
- ./part_b/visualize bfs mazes/m1_small.txt: Displays the BFS search process in real time.
- Yellow X: Current cell
- Blue o: Visited cell
- Green E: Exit
- Purple S: Starting cell
- Gray *: Wall

### 7. Random maze generator
If users want to generate a random maze, they can type (11 rows, 15 columns , and seed 42):

make
./maze gen 11 15 42
./maze gen 11 15 42 | Set-Content -Encoding ascii part_b/generated.txt
./maze gen 11 15 42 > part_b/generated.txt
./maze bfs part_b/generated.txt

- ./maze gen 11 15 42 : Generates and displays a random maze with 11 rows, 15 columns, and a random seed of 42.
- ./maze gen 11 15 42 | Set-Content -Encoding ascii part_b/generated.txt :Generates a random maze and saves it as an ASCII text file in Windows PowerShell.
- ./maze gen 11 15 42 > part_b/generated.txt: Generates a random maze and saves the output to generated.txt
- ./maze bfs part_b/generated.txt: Uses BFS to find the shortest path to an exit in the generated maze