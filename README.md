# Push Swap

*42 Lausanne project, written in C. Sort numbers with two stacks and as few instructions as possible.*

![A messy stack of bars becoming a sorted one](docs/hero.jpg)

## In short

**The project.** The numbers start in stack A. Stack B is empty. You can only use eleven instructions, and the program must print the ones that leave A sorted, smallest on top.

**What I built.** `push_swap`, based on the **Turk algorithm**: at each step it works out which value is the cheapest to move, and moves that one.

**What I learned.**

| Topic | In practice |
|---|---|
| Algorithms | a greedy strategy: take the cheapest move now |
| Data structures | stacks as doubly linked lists, with computed data cached in each node |
| Cost | counting rotations, and moving both stacks at once when possible |
| Robustness | checking the input: non-numbers and duplicates are rejected |

![push_swap sorting 100 numbers](docs/sorting.gif)

*A real run on 100 numbers, replayed from the instructions the program printed (one frame every 4 instructions). A is on the left, B on the right.*

---

## The instructions

| Instruction | Effect |
|---|---|
| `sa` `sb` `ss` | swap the top two values of A, of B, or of both |
| `pa` `pb` | push the top of B onto A, or the top of A onto B |
| `ra` `rb` `rr` | rotate up: the top value goes to the bottom |
| `rra` `rrb` `rrr` | rotate down: the bottom value comes to the top |

---

## The algorithm

![The Turk algorithm in four steps](docs/turk.svg)

For every value waiting in B:

1. **Find its target** in A: the closest bigger value, or the smallest one if nothing is bigger.
2. **Count the cost**: the rotations needed to bring the value and its target to the top. A value in the upper half rotates up (`ra` / `rb`), otherwise it rotates down (`rra` / `rrb`).
3. **Move the cheapest one.** When both stacks must turn the same way, `rr` or `rrr` turns them together.

Two and three values have their own short solutions. With five, the two smallest go to B first.

Each node keeps what the algorithm needs:

```c
typedef struct s_element
{
    int                 value;
    int                 current_position;
    int                 push_price;     // cost of moving this value
    bool                above_median;   // rotate up or down?
    bool                cheapest;
    struct s_element    *target_node;   // where it belongs in the other stack
    struct s_element    *next;
    struct s_element    *prev;
}   t_element;
```

---

## Results

![Distribution of the number of instructions](docs/results.svg)

| Input | Runs | Average | Worst |
|---|---|---|---|
| 3 values | all 6 orders | | 2 |
| 5 values | all 120 orders | | 10 |
| 100 random values | 500 | 610 | 696 |
| 500 random values | 200 | 5477 | 5852 |

---

## Try it

```bash
make
./push_swap 2 1 3 6 5 8      # or as one string: ./push_swap "2 1 3 6 5 8"
```

```text
pb pb pb sa pa pa ra pa rra        (printed one per line)
```

Count the instructions, or check the result with the checker provided by 42 (Linux only), in bash:

```bash
ARG="4 67 3 87 23"
./push_swap $ARG | wc -l
./push_swap $ARG | ./checker_linux $ARG     # prints OK
```

Invalid input prints `Error`:

```bash
./push_swap 1 2 2
./push_swap 1 two 3
```

---

## Project layout

| Files | Role |
|---|---|
| `main.c` | entry point, picks the sorting method |
| `turk.c`, `turk1.c` | targets, costs and moves |
| `sort_three.c` | small stacks |
| `push.c`, `swap.c`, `rotate.c`, `rev_rotate.c` | the eleven instructions |
| `stack_init.c`, `stack_utils.c` | building and reading the stacks |
| `split.c`, `errors.c` | input parsing and errors |

---

*More of my 42 projects: [Minishell](https://github.com/sedto/Minishell) · [Philosophers](https://github.com/sedto/Philo) · [So Long](https://github.com/sedto/So_Long) · [C++98 modules](https://github.com/sedto/CPP-98) · [NetPractice](https://github.com/sedto/NetPratice)*
