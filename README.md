<div>
    <img src="assets/dining_philosophers_table.svg" width=120%>
</div>

# dining-philosophers

A C implementation of the classic Dining Philosophers problem using POSIX threads, with three interchangeable solutions you can run and compare.

## The Problem

Five philosophers sit around a table with one fork between each pair of neighbors. Each philosopher alternates between thinking and eating, and needs **both** the left and right fork to eat. A fork can only be held by one philosopher at a time.

The problem models processes competing for shared resources. Two things can go wrong:

- **Deadlock**: every philosopher picks up their left fork, then waits forever for the right one, which a neighbor is holding.
- **Starvation**: the system keeps running, but some philosopher never gets to eat.

## Strategies

**`naive`** — Each philosopher picks up the left fork, then the right one. If all five grab their left fork at the same moment, nobody can continue and the program hangs. It is included to demonstrate deadlock.

**`ordered`** — Forks are numbered, and every philosopher picks up the lower-numbered fork first. This breaks the circular wait, so deadlock cannot happen.

**`waiter`** — At most four of the five philosophers may try to eat at the same time. With only four competing for five forks, at least one can always get both, so deadlock cannot happen.

## Build and Run

Requires `gcc`, `make`, and a POSIX threads environment (Linux, macOS, or WSL/MinGW on Windows).

```
make
./build/dining              # interactive menu
./build/dining ordered      # run a specific strategy
./build/dining waiter 10    # 10 meals per philosopher
```