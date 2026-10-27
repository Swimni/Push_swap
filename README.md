# push_swap

Sorts a list of integers using two stacks, a limited set of operations and as few moves as possible, with the **Turk algorithm**. Written in C.

<p align="center">
  <img src="assets/push_swap.gif" alt="Animation of 100 random numbers being sorted: stack A empties into stack B, then the numbers come back into A one by one, in order" width="720">
</p>

![C](https://img.shields.io/badge/C-00599C?style=flat&logo=c&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=flat&logo=linux&logoColor=black)
![42 Paris](https://img.shields.io/badge/42-Paris-000000?style=flat&logo=42&logoColor=white)

A 42 Paris project about sorting algorithms, cost optimisation and linked lists. The program prints the shortest sequence of instructions it can find to sort the numbers.

## Features

- Sorts any list of unique integers using only two stacks and 11 operations
- Turk algorithm: at every step, moves the element that costs the fewest operations
- About 600 operations for 100 numbers and 5,100 for 500, under the thresholds for the maximum grade
- Combines rotations on both stacks (`rr`, `rrr`) whenever they go in the same direction
- Accepts numbers as separate arguments or as a single quoted string
- Strict parsing: non-numeric input, duplicates and `int` overflow print `Error`
- Bonus: a `checker` program that reads instructions from stdin and prints `OK` or `KO`

## Getting started

### Requirements

- Linux or macOS
- `cc` (or `gcc` / `clang`) and `make`

### Build

```bash
git clone https://github.com/Swimni/push_swap.git
cd push_swap
make
```

| Command       | Effect                                   |
|---------------|------------------------------------------|
| `make`        | Builds `push_swap`                       |
| `make bonus`  | Builds `checker` (and `push_swap`)       |
| `make clean`  | Removes object files                     |
| `make fclean` | Removes object files and the binaries    |
| `make re`     | Rebuilds from scratch                    |

### Run

```bash
./push_swap 2 1 3 6 5 8
./push_swap "2 1 3 6 5 8"
```

Count the operations and check the result on 100 random numbers:

```bash
ARG=$(shuf -i 1-1000 -n 100 | tr '\n' ' ')
./push_swap $ARG | wc -l
./push_swap $ARG | ./checker $ARG
```

### Operations

| Instruction       | Action                                                  |
|-------------------|---------------------------------------------------------|
| `sa` / `sb`       | Swap the first two elements of A / B                    |
| `ss`              | `sa` and `sb` at the same time                          |
| `pa` / `pb`       | Take the top of B and put it on A / the top of A on B   |
| `ra` / `rb`       | Rotate A / B up: the first element becomes the last     |
| `rr`              | `ra` and `rb` at the same time                          |
| `rra` / `rrb`     | Rotate A / B down: the last element becomes the first   |
| `rrr`             | `rra` and `rrb` at the same time                        |

## Performance

Measured on random inputs, every result checked with `checker`.

| Numbers | Average | Worst case | 42 limit for the maximum grade |
|---------|---------|------------|--------------------------------|
| 3       | 1       | 2          | 3                              |
| 5       | 8       | 11         | 12                             |
| 100     | 607     | 677        | 700                            |
| 500     | 5,081   | 5,472      | 5,500                          |

## How it works

1. **Parsing** — Each argument is split on spaces. Every token is checked (optional sign, digits only), converted with an overflow check, and compared against the numbers already read. Any invalid input prints `Error` on stderr and frees everything.
2. **Pre-sort into B** — The median of A is computed. Numbers below the median are pushed to B first, the others are rotated, then the rest is pushed until only 3 numbers remain in A. This rough split groups the small values together in B and lowers the cost of the next steps.
3. **Sort three** — The 3 numbers left in A are sorted in at most 2 operations, with one hardcoded case per possible order.
4. **Target and cost** — For each number in B, the target is the smallest number in A that is bigger than it (or the minimum of A if there is none). The cost is the number of rotations needed to bring the number to the top of B and its target to the top of A. Each one goes up (`ra`/`rb`) or down (`rra`/`rrb`), whichever is shorter.
5. **Cheapest move** — The number with the lowest cost is moved. Rotations in the same direction are merged into `rr` or `rrr`, then `pa` pushes it into place. Steps 4 and 5 repeat until B is empty.
6. **Final rotation** — A is now sorted but may be shifted. It is rotated with `ra` or `rra`, whichever is shorter, until the smallest number is on top.

## What I learned

- Thinking in number of operations rather than execution time, and designing a cost model for it
- Building a greedy algorithm that picks the cheapest move at each step, and measuring how good it really is
- Manipulating linked lists in C: push, swap, rotate and reverse rotate without leaks
- Writing a robust parser: overflow, duplicates, mixed argument formats, clean error exits
- Reading stdin line by line with `get_next_line` for the checker
- Testing on large random inputs to find the worst cases, not just the average

## Project structure

```
.
├── assets/                              # Animation used in this README
├── includes/
│   └── push_swap.h                      # Stack node structure and prototypes
├── src/
│   ├── main.c                           # Entry point of push_swap
│   ├── parser.c, utils*.c               # Argument parsing, validation, errors
│   ├── operations*.c                    # The 11 operations, printed on stdout
│   ├── median.c                         # Median used to pre-sort into B
│   ├── algo_turk.c                      # Main loop of the Turk algorithm
│   ├── costs.c, costsperform.c          # Targets, costs, cheapest move
│   ├── sort.c                           # Hardcoded sort for 3 numbers
│   ├── checker_bonus.c                  # Entry point of the checker (bonus)
│   ├── bonusoperations*_bonus.c         # Silent operations used by the checker
│   ├── gnl*_bonus.c                     # get_next_line, reads stdin
│   └── libft.c, ft_split.c              # String helpers
└── Makefile
```