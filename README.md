*This project has been created as part of the 42 curriculum by sfaraji, abenomar.*

# Push_swap

## Description

Push_swap is an algorithmic project written in C as part of the 42 Common Core curriculum. Its objective is to sort a sequence of distinct signed integers in ascending order using two stacks (`a` and `b`) and a restricted set of instructions, while minimizing the number of operations generated.

Initially, all numbers are stored in stack `a`, and stack `b` is empty. At the end, stack `a` must be sorted and stack `b` must be empty. The program prints the instructions needed to achieve this result, rather than the sorted numbers themselves.

This implementation explores three sorting strategies and an adaptive approach that selects a strategy according to the initial disorder of the input. It also includes a benchmark mode and a bonus checker.

Result: this project was validated with a score of 125/125.

## Instructions

### Requirements

- A C compiler (`cc`, GCC or Clang)
- GNU Make
- A Unix-like environment

The required Libft and Get Next Line sources are included in `libft/`.

### Compilation

```sh
make
make bonus
```

These commands build `push_swap` and `checker`, respectively. The project is compiled with `-Wall -Wextra -Werror`.

| Command | Description |
| --- | --- |
| `make` | Build the mandatory program |
| `make bonus` | Build the bonus checker |
| `make clean` | Remove object files |
| `make fclean` | Remove object files, library and executables |
| `make re` | Rebuild the mandatory program |

### Execution

```sh
./push_swap 4 2 5 1 3
./push_swap "4 2 5 1 3"
```

Both forms accept the same sequence of integers. Already sorted input produces no sorting instructions. Invalid numbers, duplicates, values outside the signed integer range and unknown flags produce `Error` on standard error.

### Available strategies

| Flag | Strategy | Intended stack-operation complexity |
| --- | --- | --- |
| `--simple` | Selection Sort | O(n²) |
| `--medium` | Chunk Sort | O(n√n) |
| `--complex` | Binary Radix Sort | O(n log n) |
| `--adaptive` | Disorder-based selection (default) | Depends on selected strategy |
| `--bench` | Enable benchmark statistics | — |

```sh
./push_swap --simple 4 2 5 1 3
./push_swap --medium 4 2 5 1 3
./push_swap --complex 4 2 5 1 3
./push_swap --adaptive --bench 4 2 5 1 3
```

Sorting instructions are written to standard output (file descriptor 1). Benchmark information and errors are written to standard error (file descriptor 2).

## Stack operations

| Instruction | Description |
| --- | --- |
| `sa` / `sb` | Swap the first two elements of stack a / b |
| `ss` | Perform both swaps |
| `pa` | Move the top element of b to a |
| `pb` | Move the top element of a to b |
| `ra` / `rb` | Move the first element of a / b to the bottom |
| `rr` | Rotate both stacks |
| `rra` / `rrb` | Move the last element of a / b to the top |
| `rrr` | Reverse rotate both stacks |

## Technical choices

### Data structure

Both stacks are implemented as singly linked lists. Each node contains the original integer, its normalized rank (`index`) and a pointer to the next node. Push and swap operations rearrange pointers without allocating new nodes. Rotations traverse the list to locate its end.

### Rank normalization

Before sorting unsorted input, `assign_rank()` assigns each number a rank equal to the number of elements smaller than it.

```text
Values:  42  -10  90  30
Ranks:    2    0   3   1
```

Ranks range from `0` to `n - 1` and preserve the original ordering of values. This makes negative numbers and large integer values easier to handle, particularly for Chunk Sort and Binary Radix Sort.

### Disorder measurement

Disorder is measured using the proportion of inverted pairs. An inversion is a pair of positions `i < j` for which `a[i] > a[j]`.

```text
Total possible pairs = n × (n - 1) / 2
Disorder = inverted pairs / total possible pairs
```

For example, `[3, 1, 2]` has two inversions out of three possible pairs, giving 66.67% disorder. Sorted input has 0% disorder, and reverse-sorted input has 100%. Inputs with fewer than two elements have zero disorder.

## Algorithms and justification

### 1. Simple strategy — Selection Sort

Implemented in `srcs/strategies/simple.c`.

The algorithm repeatedly finds the smallest element in stack `a`, brings it to the top using the shortest rotation direction, and pushes it to stack `b`. It stops extracting elements when the remaining stack is sorted or contains only one element. All extracted elements are then pushed back to `a`.

Because minimum elements are extracted in increasing order, they are stored in reverse order in `b`. Pushing them back places them above the sorted remainder in the correct order.

**Justification:** Selection Sort is straightforward to implement and understand under the two-stack constraints. Its early sortedness check can avoid unnecessary extraction on nearly sorted inputs. However, repeatedly searching for and rotating to the minimum makes it expensive on large or highly disordered inputs.

**Complexity:** O(n²) worst-case stack operations and O(n²) sorting time for this implementation, excluding preprocessing and output.

### 2. Medium strategy — Chunk Sort

Implemented in `srcs/strategies/medium.c`.

Instead of extracting one specific minimum at a time, Chunk Sort transfers elements within a moving window of ranks. The window size is calculated as:

```c
range = ft_isqrt(stack_size(context->stack_a)) * 3 / 2;
```

This approximates 1.5√n using integer arithmetic, with a minimum range of 1.

During the transfer phase, `pushed` counts the number of elements already moved to stack `b`:

- If the top rank is at most `pushed`, execute `pb` and rotate `b` when it contains more than one element.
- Otherwise, if the rank is at most `pushed + range`, execute `pb`.
- Otherwise, execute `ra` to examine another element.

Once `a` is empty, the algorithm repeatedly finds the largest rank in `b`, brings it to the top using the shortest rotation direction, and executes `pa`. Returning elements from largest to smallest builds an ascending stack `a`.

**Justification:** A moving rank window accepts more candidates than Selection Sort, reducing the need to search for one exact value. Rotating smaller ranks toward the bottom of `b` helps organize the stack for the retrieval phase. A square-root-sized window balances the cost of transferring elements with the cost of retrieving them. The factor 1.5 is a heuristic tuning choice, not a universally optimal constant.

**Complexity:** O(n√n) is the intended stack-operation target reported by benchmark mode. This heuristic is not a proven worst-case bound for this implementation. Repeated maximum searches alone take Θ(n²) CPU time, and linked-list rotations add further traversal costs.

### 3. Complex strategy — Binary Radix Sort

Implemented in `srcs/strategies/complex.c`.

Binary Radix Sort processes normalized ranks one bit at a time, starting with the least significant bit. For each bit, it examines exactly `n` elements:

- If the current bit is 0, execute `pb`.
- If the current bit is 1, execute `ra`.
- After the pass, execute `pa` until `b` is empty.

```text
Rank    Binary
  0      000
  1      001
  2      010
  3      011
  4      100
```

Each pass preserves the relative order within the zero and one groups: rotations preserve the order of the ones, while pushing zeros to `b` and back reverses their order twice. This stability allows successive bit passes to produce a fully sorted sequence.

**Justification:** Radix Sort provides a predictable number of stack operations regardless of the initial permutation. Rank normalization limits the number of bits required and avoids special handling of negative values. It is iterative, does not require recursion and maps naturally to the allowed stack instructions. Its drawback is that it can generate more operations than a well-tuned chunk strategy on practical input sizes.

**Complexity:** For `n >= 2`, there are `ceil(log2(n))` bit passes, each requiring between `n` and `2n` stack operations. The resulting operation count is Θ(n log n). Because rotations traverse singly linked lists, the sorting time is O(n² log n) in this implementation, excluding preprocessing and output.

### 4. Adaptive strategy

Implemented in `srcs/strategies/adaptive.c` and `srcs/core/engine.c`.

The default strategy selects an algorithm according to the initial disorder:

| Disorder | Selected algorithm |
| --- | --- |
| Below 20% | Selection Sort |
| 20% to below 50% | Chunk Sort |
| 50% and above | Binary Radix Sort |

Already sorted input is skipped. For unsorted inputs containing at most five numbers, adaptive mode uses the specialized tiny sorting routine instead.

**Justification:** No single strategy necessarily generates the fewest operations for every input. The adaptive approach combines the simplicity of Selection Sort, the practical efficiency of Chunk Sort and the predictable operation count of Radix Sort. The thresholds are heuristic choices and do not guarantee that the selected algorithm is always the most efficient.

### 5. Tiny sorting

Implemented in `srcs/strategies/tiny_sort.c`.

Two elements require at most one swap. Three elements are sorted by positioning the largest element at the bottom and swapping the remaining pair if necessary. For four or five elements, the smallest elements are temporarily pushed to `b`, the remaining three are sorted, and the extracted elements are returned to `a`.

**Justification:** Small inputs do not need the overhead or extra operations of general-purpose sorting algorithms. A dedicated routine handles them with a small, bounded number of instructions.

### Complexity summary

In Push_swap, the number of emitted instructions is distinct from the actual CPU time needed to generate them. For example, `ra` counts as one instruction but requires a linked-list traversal in this implementation.

| Component | Complexity |
| --- | --- |
| Duplicate detection during parsing | O(n²) time |
| Disorder calculation | Θ(n²) time |
| Rank assignment | Θ(n²) time when performed |
| Push and swap | O(1) time per operation |
| Rotate and reverse rotate | O(n) time per operation |
| Stack storage | O(n) space |
| Buffered instructions and output | O(m) space, where m is the number of generated instructions |

Consequently, the complexity labels in benchmark mode describe the intended sorting-operation models, not the end-to-end runtime of the executable.

## Benchmark mode

The `--bench` flag reports the disorder percentage, requested strategy, selected complexity label, total operation count and individual counts for all eleven instructions.

```sh
./push_swap --adaptive --bench 4 2 5 1 3
```

To save instructions and benchmark statistics separately:

```sh
./push_swap --medium --bench 4 2 5 1 3 > operations.txt 2> benchmark.txt
```

The program buffers operation identifiers in a dynamically growing byte array, then converts them into newline-separated instruction names for output. This reduces the number of output system calls.

## Bonus — Checker

The checker reads instructions from standard input using Get Next Line and applies them to the supplied stacks. It prints `OK` if stack `a` is sorted and stack `b` is empty, `KO` otherwise, or `Error` for invalid input or instructions. The checker does not accept strategy flags.

```sh
make bonus
./push_swap 4 2 5 1 3 | ./checker 4 2 5 1 3
```

Expected result:

```text
OK
```

To test manually:

```sh
printf 'sa\n' | ./checker 2 1 3
```

### Testing

```sh
# Count generated instructions
./push_swap --medium 4 2 5 1 3 | wc -l

# Test random input (GNU shuf, Bash or Zsh)
ARG=$(shuf -i 1-100 -n 100 | xargs)
./push_swap --adaptive --bench $ARG | ./checker $ARG

# Check memory management (requires Valgrind)
valgrind --leak-check=full --show-leak-kinds=all ./push_swap 4 2 5 1 3
```

Additional edge cases include empty input, a single number, sorted and reverse-sorted input, duplicates, negative numbers and integer limits.

## Project structure

```text
.
├── bonus/                 # Checker and instruction parsing
├── includes/              # Project headers
├── libft/                 # Libft and Get Next Line
├── Makefile
├── README.md
└── srcs/
    ├── main.c             # Program entry point
    ├── bench/             # Benchmark reporting
    ├── core/              # Operations, engine, ranks, disorder and output
    ├── parse/             # Argument validation and strategy flags
    ├── strategies/        # Sorting algorithms and rotation helpers
    └── utils/             # Memory and stack utilities
```

## Resources

### References

- Thomas H. Cormen et al., *Introduction to Algorithms* — sorting, asymptotic analysis and radix sorting.
- Donald E. Knuth, *The Art of Computer Programming, Volume 3: Sorting and Searching*.
- [Selection Sort](https://en.wikipedia.org/wiki/Selection_sort) — minimum-selection sorting.
- [Radix Sort](https://en.wikipedia.org/wiki/Radix_sort) — stable digit-by-digit sorting.
- [Inversions](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)) — measuring disorder.
- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation) — asymptotic complexity.
- [VisuAlgo](https://visualgo.net/en/sorting) — interactive sorting visualizations.
- [GNU Make manual](https://www.gnu.org/software/make/manual/) — build automation.
- [Linux write(2) manual](https://man7.org/linux/man-pages/man2/write.2.html) — file descriptor output.
- [Valgrind documentation](https://valgrind.org/docs/manual/manual.html) — memory debugging.

