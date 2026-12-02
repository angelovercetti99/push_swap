*This project has been created as part of the 42 curriculum by angmarqu, sabsilva.*

# push_swap

## Description

<!-- TODO: what the project is, the goal (sort stack a with the fewest operations),
the two stacks and the 11 operations, and a short overview of the four strategies. -->

## Instructions

### Compilation

```sh
make        # builds push_swap
make bonus  # builds checker (if done)
make clean / make fclean / make re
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

<!-- TODO: checker usage, error cases ("Error" on stderr), examples with wc -l. -->

## Algorithms

### Disorder metric

<!-- TODO: how it is computed and when (before any move). -->

### Simple: O(n²)

<!-- TODO: which algorithm, why, and the complexity argument in number of operations. -->

### Medium: O(n√n)

<!-- TODO -->

### Complex: O(n log n)

<!-- TODO -->

### Adaptive

<!-- TODO (required by the subject): rationale for the thresholds (0.2 and 0.5),
the technique used in each regime, and upper bounds for time and space
in the push_swap operation model. -->

### Performance

<!-- TODO: operation counts for 100 and 500 random numbers. -->

## Contributions

<!-- TODO (required): who did what. -->

- **angmarqu:**
- **sabsilva:**

## Resources

<!-- TODO: references (Big-O, sorting algorithms, radix sort, chunk sort...). -->

### AI usage

<!-- TODO (required): which tasks and which parts of the project AI was used for. -->
