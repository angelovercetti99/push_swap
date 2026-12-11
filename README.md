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

Numbers can be separate arguments, inside one string, or both: `./push_swap 3 2 1`, `./push_swap "3 2 1"` and `./push_swap 3 "2 1"` are the same list. Each argument is split on spaces and every word goes through the same checks.

With no arguments the program prints nothing. In any of these cases it prints `Error` followed by a newline on stderr:

- an argument that is not an integer (`12a`, `two`, `-`), or an argument with no number in it (`""`, `" "`)
- a number outside the `int` range (`2147483648`, `-2147483649`)
- a duplicate (`3 2 3`, and also `-0 0`)
- an unknown flag (`--banana`) or more than one strategy flag

### Testing

```sh
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' '); ./push_swap $ARG | ./checker_linux $ARG
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' '); ./push_swap $ARG | wc -l
```

With `--bench` the program also prints metrics on stderr, after sorting. The operations on stdout do not change, so the checker still works:

```sh
$> ./push_swap --bench 4 67 3 87 23 2> bench.txt | ./checker_linux 4 67 3 87 23
OK
$> cat bench.txt
[bench] disorder:  40.00%
[bench] strategy:  Adaptive / O(n√n)
[bench] total_ops:  9
[bench] sa:  0  sb:  0  ss:  0  pa:  2  pb:  2
[bench] ra:  4  rb:  0  rr:  0  rra:  1  rrb:  0  rrr:  0
```

(The subject shows 13 operations for this list. Ours uses 9 because, with 5 numbers, every strategy goes to `sort_small`.)

The disorder is printed with two decimals without `%f`: it is multiplied by 10000 and rounded (`n = disorder * 10000 + 0.5`), then printed as `n / 100`, a dot, and `n % 100` with a leading 0 when it is below 10. With `--adaptive`, the complexity shown is the one of the strategy that was actually used.

## Algorithms

All strategies work with the final position of each number (`index`, from 0 to n-1), given right after parsing: the index of a number is how many numbers are smaller than it (`42 -7 100` gets `1 0 2`). This way the algorithms never compare the real values, which can be any `int`.

### Disorder metric

The disorder is a number between 0 (sorted) and 1 (reversed), computed on stack `a` before any operation.

Each number is compared with every number to its right. Each comparison is a pair, and a pair is a mistake when the number on the left is bigger than the one on the right:

```
disorder = mistakes / pairs
```

`1 2 3` gives 0, `3 2 1` gives 1, `3 1 2` gives 2 mistakes in 3 pairs (0.67). With 0 or 1 numbers there are no pairs, so the disorder is 0 (no division by zero).

### Small inputs (5 numbers or fewer)

Every strategy starts the same way: if `a` has 5 numbers or fewer, it calls `sort_small` and stops. Radix or chunks would waste operations on so few numbers (the radix needed 10 operations for 3 numbers). This way a strategy flag never makes a small list worse.

- **2 numbers:** `sa` if they are swapped.
- **3 numbers:** look at where the biggest one is. On top: `ra`. In the middle: `rra`. At the bottom: nothing. Then, if the first two are swapped, `sa`. At most 2 operations.
- **4 and 5 numbers:** push the smallest to `b` (brought to the top by the shortest way, `ra` or `rra`) until 3 are left, sort those 3, then `pa` until `b` is empty. At most 10 operations for 5 numbers.

### Simple: O(n²)

Cheapest insertion (an insertion sort adapted to two stacks). Stack `b` is kept in descending order (biggest on top), and each number of `a` is inserted into its place in `b`:

1. If `a` is already sorted, nothing is done (0 operations).
2. For every number of `a`, compute its cost: the rotations to bring it to the top of `a`, plus the rotations to get `b` ready for it. `b` is ready when its top is the biggest number smaller than it (or, if there is none, the biggest number of `b`). Each rotation goes the shortest way (`ra`/`rra`, `rb`/`rrb`), so a position `p` in a stack of size `s` costs `min(p, s - p)`.
3. Take the number with the lowest cost, do its rotations, then `pb`. `b` stays in descending order.
4. Repeat until `a` is empty.
5. Rotate `b` until its biggest number is on top, then `pa` until `b` is empty. The numbers come back in order, the smallest on top.

Why O(n²): there are n insertions, and each one costs at most n/2 rotations in `a` plus n/2 in `b`, plus one `pb`. That is at most about n² rotations, plus the final rotation and n `pa`, so O(n²) operations. Choosing the cheapest number does not change this bound; it only makes the usual case much cheaper than the worst case. Computing the costs is CPU work and does not add operations.

We chose it because it is easy to explain (every number goes straight into its final place in `b`) and because it takes advantage of order that is already there: when the input is nearly sorted, most numbers can be inserted with very few rotations.

### Medium: O(n√n)

Chunk-based sorting adapted to the two-stack model:

1. If `a` is already sorted, nothing is done (0 operations).
2. The index range is divided into chunks. The default chunk size is ⌈√n⌉; for 500 or more numbers it is set to 30, which was measured to reduce the operation count.
3. Scan stack `a` once for each chunk. If the top index belongs to the current chunk, use `pb`; otherwise use `ra` to keep searching.
4. Once all numbers are in `b`, find the largest index in `b` and move it to the top using the shorter direction: `rb` or `rrb`.
5. Use `pa` to move that largest number to `a`, and repeat until `b` is empty. The result is sorted with the smallest index on top.

Why O(n√n): there are about √n chunks, and scanning `a` for each chunk takes O(n), giving O(n√n) operations for the chunk-loading phase. Returning the elements from `b` is also O(n√n): the chunks were pushed in order, so the biggest number left in `b` always belongs to the last chunk still in `b`. That chunk stays in one block of at most chunk-size numbers around the top of `b` (`rb` and `rrb` only move the block around the circle, they never split it), so bringing the biggest to the top takes at most chunk-size rotations. With a chunk size c, the total is about n²/c + n·c, which is smallest when c is close to √n. For 500 numbers, 30 is about 1.3 × √500, the same order as √n, so the bound still holds.

We chose it because it groups numbers instead of extracting them one at a time, while still using only the two required stacks and their existing nodes.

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
| `< 0.2` | low | simple (cheapest insertion) | O(n²) |
| `0.2` to `< 0.5` | medium | medium (chunks) | O(n√n) |
| `≥ 0.5` | high | complex (radix on the indexes) | O(n log n), at most 2n⌈log₂ n⌉ |

**Rationale for the thresholds.** The cost of each strategy depends on the disorder in a different way:

- With low disorder most numbers are already in order, so for most of them the place in `b` is right next to where `b` already is, and the cheapest insertion needs very few rotations. Its O(n²) worst case comes from inputs where every number is far from its place, which is what high disorder looks like. A sorted input costs 0 operations.
- The radix always does the same number of rounds, whatever the order of the input. It wastes operations on a nearly sorted stack, but it is the one with the best guarantee when the stack is very disordered.
- The chunks are in the middle: they move groups of numbers instead of one at a time, so they cope with a moderate amount of disorder better than minimum extraction, and they are cheaper than the radix when the input is partly in order.

The values 0.2 and 0.5 are the limits the subject sets for each regime. A disorder of 0.5 is what a random list gives on average, so anything from 0.5 up is treated as fully random.

**Time.** Measuring the disorder costs no push_swap operations. It compares every pair once, so n(n-1)/2 comparisons, O(n²) of CPU work done only once. After that the number of operations is the bound of the chosen strategy (table above).

**Space.** The two stacks are doubly linked lists with the same n nodes: a node is moved from one stack to the other, never copied. No strategy allocates extra arrays, so the extra memory is O(1) on top of the O(n) nodes. (When an argument holds several numbers, parsing splits it into a temporary array of words, freed before the next argument.)

### Performance

20 random lists for each line (numbers from -100000 to 100000), each one checked by replaying the operations: every list ended with `a` sorted and `b` empty.

| Strategy | 100 numbers: min / average / max | 500 numbers: min / average / max |
|---|---:|---:|
| default (adaptive) | 832 / 950 / 1084 | 6784 / 7159 / 7832 |
| `--simple` | 603 / 651 / 701 | 5795 / 6047 / 6264 |
| `--medium` | 822 / 853 / 879 | 7366 / 7577 / 7832 |
| `--complex` | 1084 / 1084 / 1084 | 6784 / 6784 / 6784 |

The subject's limits for the default program are below 1500 (good) and 700 (excellent) for 100 numbers, and below 8000 (good) and 5500 (excellent) for 500 numbers. A random list has a disorder close to 0.5, so the adaptive strategy uses either the medium or the complex strategy, and stays in the "good" range for both sizes.

On nearly sorted lists (disorder below 0.2) the adaptive strategy uses the simple one: with 500 numbers and a disorder between 15% and 20%, it stayed below 4300 operations in 100 tests.

Small lists, all strategies: at most 2 operations for 3 numbers (all 6 orders) and at most 10 for 5 numbers (all 120 orders).

The chunk size of 30 for 500 numbers was measured against ⌈√n⌉ (23) on the same 10 random lists: on average 7642 operations with 30 and 8325 with 23.

## Contributions

- **angmarqu:** parsing and errors (arguments, strings with several numbers, flags, `main`), final positions (`index`), disorder metric, simple strategy, complex strategy, small inputs (`sort_small`), `--bench`.
- **sabsilva:** project structure, the 11 operations and the operation counter, list utilities, and medium strategy.
- **Both:** stack structure (doubly linked list with `top`, `bottom` and `size`), adaptive strategy, tests, README.

## Resources

- [Big O notation (Wikipedia)](https://en.wikipedia.org/wiki/Big_O_notation)
- [Insertion sort (Wikipedia)](https://en.wikipedia.org/wiki/Insertion_sort)
- [Inversion (discrete mathematics) (Wikipedia)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)): the disorder metric is the number of inversions divided by the number of pairs.
- [Radix sort (Wikipedia)](https://en.wikipedia.org/wiki/Radix_sort)

The medium strategy is based on the chunking approach commonly used for `push_swap`: divide the ranks into ranges, push each range to `b`, and bring them back in descending order.

### AI usage

sabsilva used AI as a learning and development aid throughout the project. It helped her:

- understand algorithms, data structures, and the two-stack model used in push_swap;
- discuss possible approaches and optimization ideas for the sorting strategies;
- identify potential bugs, understand edge cases and clarify technical explanations.

The implementation, testing, debugging, and final decisions were carried out by the team. We reviewed and tested the code ourselves to ensure that we understood how it works and could explain our choices during the project evaluation.

angmarqu used AI (Claude) as a peer: it explained new concepts (for example `ra` vs `rra` and when to use `.`, `->` and `&`), asked questions to guide the logic of each function, and pointed out mistakes in the code he wrote. It also helped with Norm formatting. All the code in his parts was written by him.
