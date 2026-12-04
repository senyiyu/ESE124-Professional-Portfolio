# Maze Explorer — ESE 124 Fall 2026 Final Project
>![Part A tests](https://github.com/Stony-Brook-University-ESE/fall-2026-ese-124-final-project-group-13/actions/workflows/ci.yml/badge.svg)

## Quick start

```bash
make            # builds ./maze with -Wall -Wextra -Werror
make test       # Queue + Stack unit tests
./grade.sh      # everything the TA checks on the public mazes
```

```bash
./maze bfs mazes/m1_small.txt            # shortest path + farthest cell
./maze dfs mazes/m1_small.txt --trace    # step-by-step stack and maze
./maze compare mazes/m2_loops.txt        # BFS vs DFS table
./maze play mazes/m1_small.txt           # the 60-second game
```

Windows: use WSL, or MSYS2/MinGW with `make` and Git Bash for `grade.sh`.

## Two parts, two folders

| Part | Where your code goes | How it is tested |
| --- | --- | --- |
| **Part A** (70 pts) | `src/` (the 5 files below) | **Autograder.** Run `./grade.sh` on your computer. It also runs on GitHub after every `git push`: **Actions** tab → newest **Part A tests** run → **Summary**. Goal: `SCORE: 23/23 checks`. |
| **Part B** (30 pts + bonus) | `part_b/` | **No autograder** (everyone picks different add-ons). You run and test it yourself, fill in `part_b/README.md`, and show the evidence at your presentation. |

Push often: `git add . && git commit -m "message" && git push`. Only the last push before your lab session is graded.

## What you write (Part A)

| File | What to do | Handout |
| --- | --- | --- |
| `src/queue.c` | Queue ADT, every function in `include/queue.h` | A3 |
| `src/stack.c` | Stack ADT, every function in `include/stack.h` | A3 |
| `src/maze.c` | `maze_load` with all validation | A1 |
| `src/search.c` | `search_run` (BFS + iterative DFS) and `search_farthest` | A4–A5 |
| `src/game.c` | `random_start`, `apply_key`, the interactive loop | A5 |

**Do not change** `include/*.h`, `src/main.c`, `src/term.c`, `tests/`, `expected/` or `grade.sh`. The grader compares your output byte for byte with `expected/`.

## Rules that decide the exact output

- Neighbor order is Up, Right, Down, Left.
- Mark a cell visited when it is enqueued or pushed, not when it is removed.
- One step = one dequeue (BFS) or one pop (DFS). Stop at the first exit removed.
- Never write into `m->grid` during a search; use your own `visited[]` and `parent[]`.
- Coordinates are `(row, col)`, 0-indexed, row 0 at the top.

## Debugging a FAIL

```bash
./maze bfs mazes/m2_loops.txt --trace > mine.txt
diff expected/m2_loops.bfs.trace.out mine.txt
```

The first differing step tells you which rule above you broke.
