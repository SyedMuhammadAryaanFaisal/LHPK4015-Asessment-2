#!/bin/bash
# COMP1001 Assessment 2, Question 3
# Compiles q3.c, then runs it for each required N with the given thread count.
# Usage: ./q3.sh [Num_Threads]   e.g. ./q3.sh 1   or   ./q3.sh 4
# (or: bash q3.sh 1)

NUM_THREADS=${1:-1}                    # thread count from the first argument, default 1
SIZES="128 256 512 1024 1536 2048"     # the N values required by Q3A

# Find the source file (accepts q3.c or Q3.c, since Linux filenames are case-sensitive)
if [ -f q3.c ]; then
    SRC=q3.c
elif [ -f Q3.c ]; then
    SRC=Q3.c
else
    echo "Cannot find q3.c (or Q3.c) in $(pwd)" >&2
    exit 1
fi

# Compile; stop if compilation fails
gcc -O3 -fopenmp "$SRC" -o q3 || { echo "Compilation failed." >&2; exit 1; }

echo "=== Starting MMM experiment with ${NUM_THREADS} thread(s) on $(hostname) ==="   # custom start message

for N in $SIZES; do
    ./q3 "$N" "$NUM_THREADS" || { echo "Run failed for N=$N" >&2; exit 1; }   # passes both N and Num_Threads
done

echo "=== MMM experiment finished: all N values completed with ${NUM_THREADS} thread(s) ==="   # custom end message
