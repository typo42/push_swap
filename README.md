*This project has been created as part of the 42 curriculum by giarovoi, enoguman.*

это удалим, просто вынесла сюда дополнительно из пдф требования
The repository must clearly indicate both learners’ contributions in the README.md file. (в самом низу)
You must document in your repository (e.g., README.md) the rationale for your
thresholds, the internal techniques used in each regime, and a brief complexity
argument (upper bounds) for time and space within the Push_swap model.

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks (`a` and `b`) and a small set of
operations (`sa sb ss pa pb ra rb rr rra rrb rrr`). The program prints, on standard
output, a sequence of operations that leaves stack `a` sorted in ascending order (smallest
on top) and stack `b` empty. The goal is to use as few operations as possible.

The program embeds four strategies, selectable at runtime:

| Flag | Strategy | Class (in number of operations) |
|---|---|---|
| `--simple` | Min extraction | O(n²) |
| `--medium` | Range-based chunk sorting | O(n√n) |
| `--complex` | LSD radix sort on ranks | O(n log n) |
| `--adaptive` (default) | Picks one of the three above from the measured disorder | see below |

An optional `--bench` flag prints statistics to standard error after sorting.

## Instructions

### Compilation

```sh
make        # builds libft (libft/) and then push_swap
make clean  # removes object files
make fclean # removes object files and the binary
make re     # rebuilds everything
```

Compiled with `cc -Wall -Wextra -Werror`. The Makefile does not relink.

### Usage

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <numbers...>
```

- Flags must come before the numbers. The first number is the top of stack `a`.
- Without arguments the program prints nothing.
- On invalid input (not an integer, out of `int` range, duplicates) it prints `Error\n`
  on standard error.

Examples:

```sh
./push_swap 2 1 3 6 5 8
./push_swap --complex 4 67 3 87 23 | ./checker_linux 4 67 3 87 23
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' '); ./push_swap $ARG | wc -l
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
```

### Benchmark mode

With `--bench`, after sorting, the program prints to **stderr**: the disorder (percentage
with two decimals), the strategy name and its complexity class, the total number of
operations and the count of each operation type. Example:

```
disorder: 51.49%
strategy: Adaptive / Complex - O(n log n)
total_ops: 1084
pa: 384
pb: 384
sa: 0
...
rrr: 0
```

## Algorithms

All algorithms work on **ranks**: every value is replaced by its position in sorted order
(0 … n−1), computed once before sorting. Stacks are singly linked lists with `head`,
`tail` and `size`, so `ra`/`rb` and pushes are O(1).

### Disorder

Before any move, the program computes the share of "mistake" pairs: pairs (i, j) with
i above j but `a[i] > a[j]`, divided by the number of all pairs. 0 means sorted, 1 means
reverse sorted.

### Simple: min extraction — O(n²)

Repeat while `a` is not empty: find the minimum, bring it to the top with `ra` or `rra`
(whichever path is shorter), then `pb`. At the end `b` holds the numbers in descending
order, so `n` times `pa` finishes the sort.

*Bound:* each extraction costs at most n/2 rotations + 1 push, n extractions + n `pa`
→ at most n²/2 + 2n operations = O(n²). Extra space: O(1).

### Medium: range-based chunks — O(n√n)

1. **Push phase.** Keep a counter `i` (how many numbers are already in `b`) and a window
   size `range ≈ 1.5·√n` (15 for 100 numbers, 34 for 500). For the top of `a`:
   - rank ≤ i → `pb`, then `rb` (small numbers go to the bottom of `b`; if the next top of
     `a` must be rotated anyway, `rr` does both moves at once);
   - rank ≤ i + range → `pb`;
   - otherwise → `ra`.
2. **Return phase.** While `b` is not empty: find the maximum of `b`, rotate it to the top
   by the shorter way (`rb` or `rrb`), `pa`.

*Bound:* during one full turn of `a`, every number inside the window is pushed, so `i`
grows by about `range` per turn: at most n/range ≈ √n turns of at most n rotations →
O(n√n). The push phase leaves `b` roughly ordered (larger numbers near the top, smaller
near the bottom), so the maximum is never far from one end and the return phase is also
O(n√n). Extra space: O(1).

### Complex: LSD radix sort on ranks — O(n log n)

For every bit of the ranks, from the lowest: go through all of `a`; bit = 0 → `pb`,
bit = 1 → `ra`; then push everything back with `pa`. After the last bit `a` is sorted.

*Bound:* ⌈log₂ n⌉ passes, each at most 2n operations → O(n log n). Extra space: O(1).

### Adaptive (default)

The thresholds come from the subject, and for each regime we use the algorithm of the
required class:

| Disorder | Algorithm | Class |
|---|---|---|
| < 0.2 | Simple | O(n²) |
| 0.2 ≤ d < 0.5 | Medium | O(n√n) |
| ≥ 0.5 | Complex | O(n log n) |

*Rationale:* a low-disorder input is almost sorted, so a quadratic method is acceptable
there; random inputs have disorder close to 0.5 and therefore go to Medium or Complex,
which are the fastest of our algorithms on large inputs.

**Base case n ≤ 5.** In adaptive mode, inputs of at most 5 numbers are handled by a
dedicated routine (`sort_small`): 2 numbers → at most `sa`; 3 numbers → at most 2
operations (`ra`/`rra` + `sa`); 4–5 numbers → the minima go to `b`, the remaining 3 are
sorted, then `pa`. This never needs more than 10 operations, a constant, so it respects
every regime's bound. It is not a fourth strategy: `--bench` still reports the strategy
chosen from the disorder. Forced flags (`--simple`, `--medium`, `--complex`) always run
their own algorithm, whatever the input size.

### Results (worst case over random inputs)

| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| `--simple` | ~1700 | ~35 000 |
| `--medium` | ~620 | ~5100 |
| `--complex` | 1084 | 6784 |
| `--adaptive` | ≤ 1084 | ≤ 6784 |

## Resources

- 42 subject: *push_swap* (v1.2).
- Radix Sort Algorithm Introduction in 5 Minutes by @CSDojo (https://youtu.be/XiuSW_mEn7g?si=42gJzCGmlUZ8esSW)
- Push_Swap Tutorial by Leo Fu (https://medium.com/nerd-for-tech/push-swap-tutorial-fa746e6aba1e)
- Learn Big O notation in 6 minutes by @BroCodez (https://youtu.be/XMUe3zFhM5c?si=30aNlSswQh1fVY2r)

### Use of AI

AI was used as an assistant for:
- helping us deeply understand the algorithms and complexity classes;
- supporting our choice between different algorithms by highlighting the strengths and weaknesses of each option;
- proposing the `sort_small` option: in adaptive mode, stacks of 5 or fewer numbers are sorted with a dedicated small-case routine, which fits within every complexity class.

All changes were reviewed, tested and committed by us.


## Contributions

**Both:** before writing any code, we discussed the possible strategies together, compared the options and drew up a plan for the project.

**giarovoi:**
- wrote the core structure of the project, following the plan we agreed on (stacks, parsing, operations, program flow);
- implemented the Simple and Complex (radix) algorithms;
- did the final review of the whole code after all fixes, before submission.

**enoguman:**
- implemented the Adaptive and Medium (chunk-based) algorithms;
- did code review, fixed bugs and tested the program;
- consulted AI about possible improvements and added `sort_small` for stacks of 5 or fewer numbers;
- fixed Norm issues;
- wrote README.md