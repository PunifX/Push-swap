*This project has been created as part of the 42 curriculum by yhanniou, atatbat.*

# push_swap

## Description

push_swap is a C program that sorts a stack of integers using a second stack and a limited set of operations, while printing the shortest list of operations it can find. The integers are given as arguments (the first argument is the top of stack `a`), the operations are printed on standard output one per line, and errors are reported with `Error` on standard error.

The goal of the project is to experience algorithmic complexity in a concrete way. The cost of a strategy is measured in **number of Push_swap operations**, not in CPU time. The binary embeds four strategies and can pick one at runtime:

| Selector | Strategy | Complexity (in operations) |
|----------|----------|----------------------------|
| `--simple` | Insertion sort with cheapest-direction rotations | O(n²) |
| `--medium` | Chunk-based sort (sliding window of about √n ranks) | O(n√n) |
| `--complex` | LSD radix sort on ranks (binary) | O(n log n) |
| `--adaptive` (default) | Chooses one of the three above from the measured disorder | O(n²), O(n√n) or O(n log n) depending on the regime |

A bonus program, `checker`, reads a list of operations on standard input, applies them to the stack given as arguments, and prints `OK` if `a` is sorted and `b` is empty, `KO` otherwise.

### Operations

| Operation | Effect |
|-----------|--------|
| `sa` / `sb` / `ss` | Swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | Move the top of `b` to `a` / the top of `a` to `b` |
| `ra` / `rb` / `rr` | Rotate `a` / `b` / both up (first element becomes last) |
| `rra` / `rrb` / `rrr` | Reverse rotate `a` / `b` / both down (last element becomes first) |

### Disorder metric

Before any move, the program computes the disorder of stack `a`:

```
disorder = (number of pairs (i, j), i < j, with a[i] > a[j]) / (total number of pairs)
```

It is `0` for a sorted stack and `1` for a reversed one. A uniformly random permutation has a disorder close to `0.5`. The computation is O(n²) CPU time but uses no operation.

## Instructions

### Compilation

```
make          # builds push_swap
make bonus    # builds checker
make clean    # removes object files
make fclean   # removes object files and binaries
make re       # fclean + all
```

Everything is compiled with `cc -Wall -Wextra -Werror`. The Makefile does not relink when nothing changed and rebuilds the objects when a header changes.

### Usage

```
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```

The arguments can be separate (`./push_swap 3 2 1`) or a single quoted string (`./push_swap "3 2 1"`). If several strategy selectors are given, the last one wins. `--bench` can be combined with any of them.

```
./push_swap 2 1 3 6 5 8
./push_swap --complex 4 67 3 87 23
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
ARG="4 67 3 87 23"; ./push_swap --bench --adaptive $ARG 2> bench.txt | ./checker $ARG
```

With `--bench`, the following is printed on **standard error** after sorting: the disorder (in %, two decimals), the strategy and its complexity class, the total number of operations, and the count of each operation. The operations stay on standard output.

### Error handling

`Error` followed by a newline is written on standard error when an argument is not an integer, does not fit in an `int`, is duplicated, or when no number can be read from an argument (for example an empty string). With no argument the program prints nothing. If the stack is already sorted, nothing is printed.

### Checker

```
./checker 3 2 1 0     # then type or pipe operations, one per line
```

It prints `OK` or `KO` on standard output, and `Error` on standard error for invalid arguments or an unknown instruction. With no argument it does nothing.

## Algorithms

All strategies work on circular doubly linked lists (`head` + `size`), so a rotation is a single pointer move and a push is a constant-time relink. All operations are done through the same functions, which print and count each operation.

### Simple: insertion sort, O(n²)

1. If `a` has 3 elements or fewer, sort it directly with `sort_three`.
2. Otherwise push elements from `a` to `b` until only 3 remain in `a`. Before each push, `b` is rotated so that the pushed value lands just above its largest smaller neighbour (`find_target_index_stack_b`), which keeps `b` circularly sorted in descending order. If no smaller value exists, the target is the maximum of `b`.
3. Sort the 3 elements left in `a` with `sort_three`.
4. Push the elements back one by one. Before each `pa`, `a` is rotated so that its smallest larger value is on top (`find_target_index_stack_a`), or its minimum if there is none, which keeps `a` circularly sorted in ascending order.
5. Finally rotate the minimum of `a` to the top.

Each rotation takes the shorter direction (`ra`/`rra`, `rb`/`rrb`), so at most n/2 rotations are needed per element. n elements are inserted twice, which gives at most about n² operations: O(n²).

### Medium: chunk-based sort, O(n√n)

1. Values are replaced by their rank (`rank_assign`), so the algorithm works on a permutation of `0..n-1`. The three largest ranks are never pushed; they stay in `a`.
2. A window of about √n ranks slides over the values. An element of `a` is pushed to `b` when its rank is below `√n + i`, where `i` is the number of elements already pushed; other elements are rotated with `ra`. Pushed elements whose rank is below `i` are sent to the bottom of `b` with `rb`. As a result, `b` ends up roughly ordered by chunks: small ranks at the bottom, large ranks near the top.
3. The three elements left in `a` are sorted with `sort_three`.
4. The largest rank in `b` is brought to the top with the shortest rotation (`rb`/`rrb`) and pushed back with `pa`, until `b` is empty.

Because of the chunk structure, the next largest rank is always within about √n positions of an end of `b`. Each element therefore costs O(√n) rotations in both phases, which gives O(n√n) operations.

### Complex: radix sort, O(n log n)

After replacing values by ranks (`0..n-1`), the algorithm does one pass per bit, from the least significant to the most significant bit of the largest rank (⌈log₂ n⌉ passes). In a pass, each element of `a` is examined once: if the current bit is `1` it is rotated with `ra`, otherwise it is pushed to `b`. Then all of `b` is pushed back to `a`. A pass costs at most 2n operations, so the total is at most 2n⌈log₂ n⌉ operations: O(n log n). The result does not depend on the initial order, so the operation count is nearly constant for a given n.

### Adaptive

The adaptive strategy measures the disorder before any move and chooses a method:

| Disorder | Method | Complexity |
|----------|--------|------------|
| `< 0.2` | Insertion sort (simple) | O(n²) |
| `0.2 ≤ d < 0.5` | Chunk-based sort (medium) | O(n√n) |
| `≥ 0.5` | Radix sort (complex) | O(n log n) |

**Rationale for the thresholds.** The bands and their complexity classes are imposed by the subject, and we kept the values `0.2` and `0.5`. A random permutation has an expected disorder of `0.5`, so random inputs fall around the boundary between the medium and the complex method. Nearly sorted inputs (low disorder) need few elements moved, where the O(n²) insertion method is cheap and simple. Strongly disordered inputs (`≥ 0.5`) are the case where an O(n log n) method with a predictable cost is the safest choice.

**Complexity argument (Push_swap model).**

- *Time.* Low disorder: at most about n² operations (insertion). Medium disorder: O(n√n) operations (chunks). High disorder: at most 2n⌈log₂ n⌉ operations (radix). Computing the disorder and the ranks costs O(n²) CPU time but zero operation.
- *Space.* O(n): the program stores the n integers once in the linked list (value, rank, two pointers per node) plus the temporary split of the arguments. The second stack only holds nodes moved from the first, so no extra node is created while sorting.

## Benchmarks

Measured with our `checker` on random permutations (values between -5000 and 4999), average of 6 runs per cell; every run was verified `OK`.

| Strategy | 100 numbers | 500 numbers |
|----------|-------------|-------------|
| `--simple` | 1334 | 32092 |
| `--medium` | 582 | 5180 |
| `--complex` | 1084 | 6784 |
| `--adaptive` | 570 to 1084 (medium or complex depending on the draw) | 4997 to 6784 |

With the default `--adaptive` selector, 100 random numbers use between 570 and 1084 operations (limit to pass: 2000, good: 1500, excellent: 700) and 500 random numbers use between 4997 and 6784 operations (pass: 12000, good: 8000, excellent: 5500).

## Project structure

```
.
├── Makefile
├── include/push_swap.h        # structures and prototypes of push_swap
├── src/
│   ├── main.c
│   ├── init_struct/           # flags, error and operation counters initialisation
│   ├── main_utils/            # argument parsing, strategy dispatch, --bench output
│   ├── metrics/               # disorder computation
│   ├── operations/            # sa sb ss pa pb ra rb rr rra rrb rrr (print + count)
│   ├── parsing/               # integer validation, duplicates, flags
│   ├── sorting/               # sort_simple, sort_medium, sort_complex
│   ├── sort_utils/            # rank assignment, target search, sort_three, rotation helpers
│   ├── stack/                 # node creation, insertion, clearing
│   └── utils/                 # ft_printf, ft_split, ft_atoi and string helpers
└── bonus/
    ├── include/bonus.h
    └── src/                   # checker: parsing, operations, get_next_line, instruction runner
```

## Contributions

- **yhanniou**: `main`, `ft_strcmp`, argument parsing and validation ,(`ft_split`, flags), `ft_clear_split`, the base `get_next_line` and its helpers, `--bench` output, the disorder metrix, , the complex strategy, the `checker` bonus (`push_swap_bonus.c`, instruction runner, error clearing), and the Makefile.
- **atatbat**: `main`, stack utilities (setup, node creation, insertion, clearing), the operation functions with counters, the base `ft_printf` and its helpers, argument parsing and validation (`ft_atoi`, duplicates), `sort_three`, the simple, medium sorting strategies and their helpers, and the adaptive selection.

## Resources

### References

- Subject of the project (push_swap, version 1.2).
- 42 cursus guide: https://42-cursus.gitbook.io/guide
- Big-O notation: https://en.wikipedia.org/wiki/Big_O_notation
- Insertion sort: https://en.wikipedia.org/wiki/Insertion_sort
- Radix sort: https://en.wikipedia.org/wiki/Radix_sort
- Doubly linked list: https://en.wikipedia.org/wiki/Doubly_linked_list

### Use of AI

AI was used as a learning and review aid, never to write the algorithms:

- to explain concepts, for example how a chunk-based sort works and why its cost is O(n√n);
- to help draft this README.

The C code of the project was written by us, and we are able to explain every part of it.
