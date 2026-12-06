*This project has been created as part of the 42 curriculum by angmarqu, sabsilva.*

# push_swap

## Description

push_swap sorts a list of integers using two stacks, `a` and `b`, and a small set of operations. The program prints the list of operations it used, and the goal is to use as few as possible.

At the start, stack `a` holds the numbers (the first argument is the top) and stack `b` is empty. At the end, `a` must be sorted in ascending order, with the smallest number on top, and `b` must be empty.

The 11 operations:

| Operation | What it does |
|---|---|
| `sa` / `sb` | swap the first two elements of `a` / `b` |
| `ss` | `sa` and `sb` at the same time |
| `pa` / `pb` | take the top of `b` / `a` and put it on top of the other stack |
| `ra` / `rb` | rotate `a` / `b` up: the first element becomes the last |
| `rr` | `ra` and `rb` at the same time |
| `rra` / `rrb` | rotate `a` / `b` down: the last element becomes the first |
| `rrr` | `rra` and `rrb` at the same time |

The program has four strategies, one for each complexity class the subject asks for (simple O(n²), medium O(n√n), complex O(n log n)) and an adaptive one that picks a strategy based on how disordered the input is.

## Instructions

### Compilation

```sh
make          # builds push_swap (and the libft inside libft/)
make clean    # removes the object files
make fclean   # removes the object files and the binary
make re       # fclean + all
```

### Usage

```sh
./push_swap 2 1 3 6 5 8                 # adaptive (default)
./push_swap --simple 5 4 3 2 1          # forces the O(n²) strategy
./push_swap --medium <numbers>          # forces the O(n√n) strategy
./push_swap --complex <numbers>         # forces the O(n log n) strategy
./push_swap --adaptive <numbers>        # chooses by disorder
./push_swap --bench <numbers>           # metrics on stderr
```

Flags can go anywhere in the arguments and `--bench` can be combined with a strategy flag (`./push_swap --complex 3 1 2 --bench`). Only one strategy flag is allowed.

Each number is its own argument: `./push_swap 3 2 1` works, `./push_swap "3 2 1"` is an error.

With no arguments the program prints nothing. In any of these cases it prints `Error` followed by a newline on stderr:

- an argument that is not an integer (`12a`, `two`, `""`, `-`)
- a number outside the `int` range (`2147483648`, `-2147483649`)
- a duplicate (`3 2 3`, and also `-0 0`)
- an unknown flag (`--banana`) or more than one strategy flag

### Testing

```sh
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' '); ./push_swap $ARG | ./checker_linux $ARG
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' '); ./push_swap $ARG | wc -l
```

<!-- TODO: numbers of the tests (J2). -->

## Algorithms

All strategies work with the final position of each number (`index`, from 0 to n-1), given right after parsing: the index of a number is how many numbers are smaller than it (`42 -7 100` gets `1 0 2`). This way the algorithms never compare the real values, which can be any `int`.

### Disorder metric

The disorder is a number between 0 (sorted) and 1 (reversed), computed on stack `a` before any operation.

Each number is compared with every number to its right. Each comparison is a pair, and a pair is a mistake when the number on the left is bigger than the one on the right:

```
disorder = mistakes / pairs
```

`1 2 3` gives 0, `3 2 1` gives 1, `3 1 2` gives 2 mistakes in 3 pairs (0.67). With 0 or 1 numbers there are no pairs, so the disorder is 0 (no division by zero).

### Simple: O(n²)

Minimum extraction (a selection sort adapted to two stacks):

1. If `a` is already sorted, nothing is done (0 operations).
2. Look for the number with index 0 (`target`) and find its position in `a`.
3. Bring it to the top by the shortest way: `ra` if it is in the top half (`pos <= size / 2`), `rra` otherwise.
4. `pb`, and the next target is index 1, then 2, and so on until `a` is empty.
5. `pa` until `b` is empty. The numbers come back in order, the smallest on top.

Why O(n²): there are n rounds, and in each one finding the target walks the stack and bringing it to the top takes up to n/2 rotations. That is about n × n/2 rotations plus n `pb` and n `pa`, so O(n²) operations.

We chose it because it is easy to prove correct, it never needs stack `b` to be in any order, and it is very good when there are few numbers or when the smallest ones are already near the top.

### Medium: O(n√n)

<!-- TODO (sabsilva): chunks, size of each chunk, why O(n√n). -->

### Complex: O(n log n)

<!-- TODO (angmarqu): radix with the indexes, why O(n log n). -->

### Adaptive

<!-- TODO (required by the subject): rationale for the thresholds (0.2 and 0.5),
the technique used in each regime, and upper bounds for time and space
in the push_swap operation model. -->

### Performance

<!-- TODO: operation counts for 100 and 500 random numbers. -->

## Contributions

- **angmarqu:** parsing and errors (arguments, flags, `main`), final positions (`index`), disorder metric, simple strategy, complex strategy.
- **sabsilva:** project structure, the 11 operations and the operation counter, list utilities, medium strategy, `--bench`.
- **Both:** stack structure (doubly linked list with `top`, `bottom` and `size`), adaptive strategy, tests, README.

## Resources

- [Big O notation (Wikipedia)](https://en.wikipedia.org/wiki/Big_O_notation)
- [Selection sort (Wikipedia)](https://en.wikipedia.org/wiki/Selection_sort)
- [Inversion (discrete mathematics) (Wikipedia)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)): the disorder metric is the number of inversions divided by the number of pairs.
- [Radix sort (Wikipedia)](https://en.wikipedia.org/wiki/Radix_sort)

<!-- TODO: references for the medium (chunks). -->

### AI usage

<!-- TODO (sabsilva): her part. -->

angmarqu used AI (Claude) as a peer: it explained new concepts (for example `ra` vs `rra` and when to use `.`, `->` and `&`), asked questions to guide the logic of each function, and pointed out mistakes in the code he wrote. It also helped with Norm formatting. All the code in his parts was written by him.
