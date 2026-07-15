# Data Structure

A C programming practice repository for data structures, algorithms, and small laboratory exercises. The code includes standalone implementations and experiments for searching, sorting, recursion, linked lists, stacks, trees, graph traversal, mazes, matrices, Huffman coding, and related coursework tasks.

## Contents

Representative files:

```text
binarysearch.c                 # Binary search practice
dfs.c                          # Depth-first search practice
huff.c                         # Huffman coding experiment
linked_list_delete.c           # Linked-list deletion practice
linked_list_max.c              # Linked-list maximum-value practice
matrix.c                       # Matrix-related exercise
maze.c                         # Maze/path-search exercise
mergesort.c                    # Merge sort implementation
quicksort.c                    # Quick sort implementation
recursivemax.c                 # Recursive maximum search
recursivesum.c                 # Recursive sum
stack.c                        # Stack implementation
tree.c / trea.c                # Tree exercises
week4experiement*.c            # Weekly lab exercises
experiment*_*.c                # Larger experiment tasks
```

Some extensionless files are compiled binaries produced from the matching `.c` files.

## Requirements

- GCC or Clang
- A terminal environment that can compile and run C programs

## How to Compile

Compile one source file at a time:

```bash
gcc quicksort.c -o quicksort
./quicksort
```

For files that need math functions, link the math library:

```bash
gcc some_file.c -lm -o some_file
```

## Notes

This repository is best understood as a learning archive. Each `.c` file is mostly independent, so start from the source file related to the topic you want to study.
