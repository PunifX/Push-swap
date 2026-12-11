*This project has been created as part of the 42 curriculum by yhanniou, atatbat.*

# push_swap

## Description

push_swap is a C program that sorts a stack of integers using a second stack and a limited set of operations, while printing the shortest list of operations it can find. The integers are given as arguments (the first argument is the top of stack `a`), the operations are printed on standard output one per line, and errors are reported with `Error` on standard error.

The goal of the project is to experience algorithmic complexity in a concrete way. The cost of a strategy is measured in **number of Push_swap operations**. Strategies:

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

It is `0` for a sorted stack and `1` for a reversed one. A uniformly random permutation has a disorder close to `0.5`.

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

With `--bench`, the following is printed on **standard error** after sorting: the disorder (in %), the strategy and its complexity class, the total number of operations, and the count of each operation. The operations stay on standard output.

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
| `--simple` | <1500 | <33000 |
| `--medium` | <=600 |   <5500      |
| `--complex` | 1084 | 6784 |
| `--adaptive` | 570 to 1084 (medium or complex depending on the draw) | 4997 to 6784 |

With the default `--adaptive` selector, 100 random numbers use between 570 and 1084 operations (limit to pass: 2000, good: 1500, excellent: 700) and 500 random numbers use between 4997 and 6784 operations (pass: 12000, good: 8000, excellent: 5500).

## Project structure

```
.
├── bonus
│   ├── include
│   │   └── push_swap_bonus.h
│   └── src
│       ├── error
│       │   └── ft_clearall_bonus.c
│       ├── metrics
│       │   └── compute_disorder_bonus.c
│       ├── operations
│       │   ├── op_push_bonus.c
│       │   ├── op_rev_rotate_bonus.c
│       │   ├── op_rotate_bonus.c
│       │   └── op.swap_bonus.c
│       ├── parsing
│       │   ├── parse_args_bonus.c
│       │   ├── validate_input_bonus.c
│       │   └── validate_parameter_bonus.c
│       ├── push_swap_bonus.c
│       ├── sort
│       │   └── sort_bonus.c
│       ├── stack
│       │   ├── create_node_bonus.c
│       │   ├── ft_clear_split_bonus.c
│       │   ├── insert_at_tail_bonus.c
│       │   ├── stack_clear_bonus.c
│       │   └── stack_setup_bonus.c
│       └── utils
│           ├── ft_atoi_bonus.c
│           ├── ft_printf_bonus.c
│           ├── ft_putchar_bonus.c
│           ├── ft_putnmbr_bonus.c
│           ├── ft_putstr_bonus.c
│           ├── ft_split_bonus.c
│           ├── ft_strcmp_bonus.c
│           ├── ft_strlcpy_bonus.c
│           ├── get_next_line_bonus.c
│           └── get_next_line_utils_bonus.c
├── include
│   └── push_swap.h
├── Makefile
├── README.md
└── src
    ├── init_struct
    │   ├── init_error.c
    │   ├── init_flags.c
    │   └── init_ops.c
    ├── main_utils
    │   ├── bench.c
    │   ├── parse_input.c
    │   └── run_sort.c
    ├── metrics
    │   └── compute_disorder.c
    ├── operations
    │   ├── op_push.c
    │   ├── op_rev_rotate.c
    │   ├── op_rotate.c
    │   └── op.swap.c
    ├── parsing
    │   ├── parse_args.c
    │   ├── validate_input.c
    │   └── validate_parameter.c
    ├── push_swap.c
    ├── sorting
    │   ├── sort_complex.c
    │   ├── sort_medium.c
    │   └── sort_simple.c
    ├── sort_utils
    │   ├── complex_sort_utils
    │   │   └── rank_assignment.c
    │   └── simple_sort_utils
    │       ├── find_smallest_value_stack_a.c
    │       ├── find_target_index_stack_a.c
    │       ├── find_target_index_stack_b.c
    │       ├── handle_ops.c
    │       ├── sort_five.c
    │       └── sort_three.c
    ├── stack
    │   ├── create_node.c
    │   ├── insert_at_tail.c
    │   ├── stack_clear.c
    │   └── stack_setup.c
    └── utils
        ├── ft_atoi.c
        ├── ft_clear_split.c
        ├── ft_dprintf.c
        ├── ft_putchar.c
        ├── ft_putnmbr.c
        ├── ft_putstr.c
        ├── ft_split.c
        ├── ft_strcmp.c
        └── ft_strlcpy.c
```

## Contributions

| Contributor | Work |
|---|---|
| **yhanniou** | • Implement swap and push operations (`sa`, `sb`, `ss`, `pa`, `pb`) with edge-case guards for empty or single-node stacks<br>• Build CLI argument tokenizer and flag extractor (`--simple`, `--medium`, `--complex`, `--adaptive`, `--bench`) plus silent no-arg exit<br>• Implement `--bench` telemetry formatting on stderr (disorder %, strategy label, total ops, and per-op counts)<br>• Implement the stdin instruction reader loop using `get_next_line` and clean memory teardown<br>• Implement strict instruction parser/validator, silent stack execution, and `OK\n` / `KO\n` / `Error\n` output<br>• Sorting complex |
| **atatbat** | • Implement rotate and reverse-rotate operations (`ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`) in O(1) pointer shifts<br>• Build integer parser (`INT_MIN` / `INT_MAX` bounds, duplicate detection, `Error\n` on stderr) and coordinate compression (ranks `0..n-1`)<br>• Implement `compute_disorder()` to count pairwise inversions before any sorting move runs<br>• Simple `insertion_sort()` and medium `chunk_based_sort()` sorting strategies and their helpers, and the adaptive selection<br>• `main`, stack utilities (setup, node creation, insertion, clearing)<br>• `sort_three()` and `sort_five` optimization |

## Resources

### References

### Big-O notation
- [Wikipedia: Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [Article: freeCodeCamp, all you need to know about Big O](https://www.freecodecamp.org/news/all-you-need-to-know-about-big-o-notation-to-crack-your-next-coding-interview-9d575e7eec4/)
- [Algo Lab: Algo Visualizer](https://byte-sized-algorithms.vercel.app/#/big-o/6)
- [YouTube playlist: Big-O](https://youtube.com/playlist?list=PLBZBJbE_rGRV8D7XZ08LK6z-4zPoWzu5H)

### Time and space complexity
- [GeeksforGeeks: Time complexity and space complexity](https://www.geeksforgeeks.org/dsa/time-complexity-and-space-complexity/)

### Insertion sort
- [Wikipedia: Insertion sort](https://en.wikipedia.org/wiki/Insertion_sort)
- [GeeksforGeeks: Insertion sort algorithm](https://www.geeksforgeeks.org/dsa/insertion-sort-algorithm/)
- [YouTube: Insertion sort](https://youtu.be/z8e3zsEUhg4)

### Radix sort
- [Wikipedia: Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [GeeksforGeeks: Radix sort](https://www.geeksforgeeks.org/dsa/radix-sort/)
- [GeeksforGeeks: Counting sort](https://www.geeksforgeeks.org/dsa/counting-sort/)
- [YouTube: Radix sort (1)](https://youtu.be/BGeOwlIGRGI)
- [YouTube: Radix sort (2)](https://www.youtube.com/watch?v=XiuSW_mEn7g)

### Chunk sort
- [Efficient Chunk-Based Sorting Algorithm](https://www.scribd.com/document/944042820/Pratap-Dsa-2)

### Doubly linked list
- [Wikipedia: Doubly linked list](https://en.wikipedia.org/wiki/Doubly_linked_list)
- [YouTube: Circular doubly linked list (1)](https://youtu.be/MssP72HPtOM)
- [YouTube: Circular doubly linked list (2)](https://youtu.be/jXu-H7XuClE)

### push_swap
- [YouTube: push_swap walkthrough](https://youtu.be/OaG81sDEpVk)
- [push_swap visualizer](https://push-swap-visualizer.netlify.app/)

### Useful playlists
- [YouTube playlist: Data structures and algorithms](https://youtube.com/playlist?list=PLDN4rrl48XKpZkf03iYFl-O29szjTrs_O)

### Use of AI

AI was used solely as a helper to clarify complex concepts, adhering to the curriculum's rule against taking shortcuts. It was not used to generate code directly or provide direct answers. 
