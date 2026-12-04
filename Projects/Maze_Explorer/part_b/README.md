# Part B – My add-ons

Put ALL your Part B work in this `part_b/` folder: code, scripts, extra maze files,
screenshots, charts, reports. There is no autograder for Part B, because everyone
picks different add-ons. You test it yourself and show the evidence at your lab
presentation.

Rules (from the handout):
- Every add-on must reuse your Part A Queue and Stack (or extend them).
  Using a library container instead gives zero for that add-on.
- Part A (`src/`, `include/`) must still pass `./grade.sh` after you add Part B.
  If you need a new mode in `./maze` (e.g. `./maze gen`), keep all Part A output unchanged.

## 1. Add-ons I chose

| ID (e.g. E1, P1, R2) | Add-on | Points | Folder / files |
| --- | --- | --- | --- |
| E3  | Zero-warning Build | 5 | makefile   |
| E2  | Memory-safe C      | 5 | src folder |
| E1 | Unit tests _CI |10  | .github/workflows/ci.yml |
| R6 |   Live Visualization | 10 | part_b/visualize.c, Makefile|
| P1 |   Maze Generator |10| part_b/generator.c, part_b/generator.h, Makefile|
Total: __ points (30 needed, up to +10 bonus)

## 2. How to build and run my Part B

Write the exact commands, so the TA can copy and paste them:

For E3

```bash
make gcc
make clang


For E2
```bash
make asan
export ASAN_OPTIONS=detect_leaks=1:halt_on_error=1
export UBSAN_OPTIONS=halt_on_error=1
make test
./grade.sh
```

For E1
```bash
make test
make grade
```
 

 For R6
 ```bash
make r6
./part_b/visualize bfs mazes/m1_small.txt
./part_b/visualize dfs mazes/m2_loops.txt
./part_b/visualize bfs mazes/m3_no_exit.txt
```
- Yellow X: Current cell
- Blue o: Visited cell
- Green E: Exit
- Purple S: Starting cell
- Gray *: Wall

For P1

implemented a random maze generator using randomized DFS and the Stack from Part A.

```bash
make
./maze gen 11 15 42
```
//11 is row. 15 is columns, and 42 is random seed
```bash
./maze gen 11 15 42 | Set-Content -Encoding ascii part_b/generated.txt
```

```bash
./maze bfs part_b/generated.txt
./maze dfs part_b/generated.txt
./maze compare part_b/generated.txt
```
## 3. How I tested it and what I got

For each add-on: what you ran, what you expected, what you got.
Put screenshots and charts in this folder and link them here, e.g. `![chart](benchmark.png)`.
For E3
I added two targets to the Makefile to compile the project with GCC and Clang.

Expected result:
Both compilers should compile the program
without warnings or errors.

what i got:see the PartB-E3.png
![alt text](PartB-E3.png)

For E2
I used malloc, calloc, and free to manage dynamic memory for each fil.
I used AddressSanitizer and UndefinedBehaviorSanitizer to check for memory leaks

Expected result:
The program should run without any memory errors.

What i got:
![alt text](PartB-E2(1).png)
![alt text](PartB-E2(2).png)

For E1

Expected result:
All unit tests and public maze tests should pass.

What i got:
![alt text](PartB-E1(1).png)
![alt text](PartB-E1(2).png)
![alt text](PartB-E1(3).png)


For R6
I created a colored maze animation using C and ANSI
escape codes. The program reuses the Queue and Stack
from Part A.

The screen is cleared and updated after each search
step. A 200 ms delay makes the search process easier
to observe.

Expected result:
BFS and DFS should display the maze search process
with different colors

What I got:
For .\part_b\visualize.exe bfs mazes/m1_small.txt
![alt text](PartB-R6.png) 


For P1
Expected:
The program generates a connected maze without cycles.

What I got:
![alt text](PartB-P1.png)




## 4. AI use (Part B only)

| Tool | What I asked about | What I kept |
| --- | --- | --- |
| ChatGPt|How to add GCC and Clang build targets to makefile  | Gcc and Clang targets and complierr flags|
| ChatGpt | how to check memory leak and how to run AddressSnaitizer| Sanitizer commands |
| ChatGPt | How to configure Github actions| CI configuration|
| ChatGpt | how to implement ANSI colors and animation| delay functions|
| ChatGPT | How to generate a perfect maze using randomized DFS and Stack|test code|
