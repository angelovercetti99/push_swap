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

Radix sort (LSD, base 2) on the indexes. Every index is a number from 0 to n-1, so it can be written in binary, and each binary digit (bit) is a switch that is either 0 or 1 (`5` = `101`).

The sort does one round per bit, starting with the rightmost one:

1. If `a` is already sorted, nothing is done (0 operations).
2. Go through every number of `a` once (`size` times): if the current bit of its index is 0, `pb`; if it is 1, `ra`.
3. `pa` until `b` is empty.
4. Move on to the next bit and repeat until `a` is sorted.

After the round for bit k, the numbers in `a` are sorted by their last k + 1 bits: the ones with a 0 come back on top of the ones with a 1, and inside each group the order of the previous round is kept. When all the bits are done, `a` is sorted.

The bit is read with `(index >> bit) & 1`, which is the same as `index / 2^bit % 2`. This is why the algorithm uses the indexes and not the values: they are never negative and they use the fewest bits possible.

Why O(n log n): the biggest index is n-1, which has ⌈log₂ n⌉ bits, so there are at most ⌈log₂ n⌉ rounds (9 for 500 numbers). Each round has exactly n `pb`/`ra` and at most n `pa`, so the total is at most 2n⌈log₂ n⌉ operations. The loop stops as soon as `a` is sorted, so it can finish earlier.

We chose it because the number of operations does not depend on the order of the input: the worst case is bounded and always the same, which makes it the safe choice for very disordered stacks.

### Adaptive

The adaptive strategy is the default when no strategy flag is given. It measures the disorder of `a` once, before any operation, and picks one of the three strategies above:

| Disorder | Regime | Technique | Operations (upper bound) |
|---|---|---|---|
| `< 0.2` | low | simple (minimum extraction) | O(n²) |
| `0.2` to `< 0.5` | medium | medium (chunks) | O(n√n) |
| `≥ 0.5` | high | complex (radix on the indexes) | O(n log n), at most 2n⌈log₂ n⌉ |

**Rationale for the thresholds.** The cost of each strategy depends on the disorder in a different way:

- With low disorder most numbers are already in order, so the next smallest number is usually close to the top of `a` and minimum extraction needs very few rotations. Its O(n²) worst case comes from inputs where each target is far away, which is what high disorder looks like. A sorted input costs 0 operations.
- The radix always does the same number of rounds, whatever the order of the input. It wastes operations on a nearly sorted stack, but it is the one with the best guarantee when the stack is very disordered.
- The chunks are in the middle: they move groups of numbers instead of one at a time, so they cope with a moderate amount of disorder better than minimum extraction, and they are cheaper than the radix when the input is partly in order.

The values 0.2 and 0.5 are the limits the subject sets for each regime. A disorder of 0.5 is what a random list gives on average, so anything from 0.5 up is treated as fully random.

**Time.** Measuring the disorder costs no push_swap operations. It compares every pair once, so n(n-1)/2 comparisons, O(n²) of CPU work done only once. After that the number of operations is the bound of the chosen strategy (table above).

**Space.** The two stacks are doubly linked lists with the same n nodes: a node is moved from one stack to the other, never copied. No strategy allocates extra arrays, so the extra memory is O(1) on top of the O(n) nodes.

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

angmarqu used AI (Claude) as a peer: it explained new concepts (for example `ra` vs `rra` and when to use `.`, `->` and `&`), asked questions to guide the logic of each function, and pointed out mistakes in the code he wrote. It also helped with Norm formatting. All the code in his parts was written by him, except the one-line `get_bit` helper of the radix (`(index >> bit) & 1`), which the AI gave him and explained.
