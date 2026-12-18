# C Collections

Reimplementing the standard .NET collections in plain C to understand how they work under the hood.

For now every collection stores `int` only. Generic versions may come later.

## Status

- [x] Dynamic array (`List<T>`)
- [X] Stack (`Stack<T>`)
- [X] Queue with ring buffer (`Queue<T>`)
- [X] Doubly linked list (`LinkedList<T>`)

## Structure

- `include/` - headers (public API)
- `src/` - implementations
- `main.c` - usage example

## Build

    gcc -Wall -g -Iinclude main.c src/*.c -o main
    ./main
