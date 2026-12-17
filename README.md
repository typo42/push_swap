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
| `--medium` | Chunk-based sorting | O(n√n) |
| `--complex` | LSD radix sort on ranks | O(n log n) |
| `--adaptive` (default) | Selects a strategy (one of the three above) from the measured disorder; the algorithm then run is `sort_small` for inputs of 5 or fewer numbers, otherwise the algorithm of the selected strategy | see Adaptive below |

// надо понять дописывать ли в ридми про сортсмол //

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
- Without numbers (even with flags only) the program prints nothing.
- On invalid input (not an integer, out of `int` range, duplicates) it prints `Error\n`
  on standard error.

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
sb: 0
ss: 0
ra: 316
rb: 0
rr: 0
rra: 0
rrb: 0
rrr: 0
```

## Algorithms

### Preparation

1. **Ranks.** Before Medium and Complex, every value gets its rank, its position in
   sorted order (0 … n−1). This makes chunks (ranges of ranks) and radix (bits of ranks)
   possible. Simple and `sort_small` only look for the minimum, so they use the values
   directly.
2. **Disorder.** We count "mistake" pairs, pairs (i, j) where i is above j but
   `a[i] > a[j]`, and divide by the number of all pairs. 0 = sorted, 1 = reverse sorted.
   If disorder is 0, nothing is printed.

Stacks are singly linked lists with `head`, `tail` and `size`. Every operation works in
place, so the extra memory of all algorithms is O(1) besides the n nodes.

### Simple: min extraction — O(n²)

1. Find the minimum of `a`.
2. Bring it to the top by the shorter way (`ra` or `rra`), then `pb`.
3. Repeat until `a` is empty; `b` is now in descending order, so n × `pa` finishes.

*Why:* the easiest correct method. *Bound:* each extraction ≤ n/2 rotations + 1 push,
plus n `pa` → ≤ n²/2 + 2n operations = O(n²).

### Medium: chunk-based sorting — O(n√n)

1. Split the ranks into chunks of `w = ⌈√n⌉` consecutive ranks (10 for 100 numbers,
   23 for 500).
2. Push the chunks to `b` from the smallest: the top of `a` goes to `b` (`pb`) if it
   belongs to the current chunk, otherwise `ra`.
3. Return: find the maximum of `b`, bring it to the top by the shorter way (`rb` or
   `rrb`), `pa`. Repeat until `b` is empty. `b` is never rotated back.

*Why:* √n chunks balance two costs: fewer chunks mean fewer passes over `a`, smaller
chunks mean a shorter search in `b`. Choosing the shorter direction and not rotating
back were our main improvements of the return phase. *Bound:* ≈ √n chunks × ≤ n
rotations → O(n√n) for the push phase; the maximum is always inside the current chunk,
at most w positions from the top → ≤ w + 1 operations per number, O(n√n).

### Complex: LSD radix sort on ranks — O(n log n)

1. For each bit of the ranks, from the lowest: go through all of `a`, bit 0 → `pb`,
   bit 1 → `ra`.
2. Push everything back with `pa`.
3. After ⌈log₂ n⌉ bits `a` is sorted.

*Why:* simple, predictable, and the best class. *Bound:* ⌈log₂ n⌉ passes × ≤ 2n
operations = O(n log n). The count depends only on n (1084 for 100, 6784 for 500).

### Adaptive (default)

1. Compute the disorder and select a strategy:

| Disorder | Strategy | Class |
|---|---|---|
| < 0.2 | Simple | O(n²) |
| 0.2 ≤ d < 0.5 | Medium | O(n√n) |
| ≥ 0.5 | Complex | O(n log n) |

2. Choose the algorithm to run: `sort_small` if there are 5 or fewer numbers, otherwise
   the algorithm of the selected strategy.

*Why these thresholds:* they come from the subject. An almost sorted input needs few
moves even with a quadratic method; more disorder needs a better class.

*Why `sort_small`:* small inputs are tested without a flag. 2 numbers → at most `sa`;
3 numbers → at most 2 operations; 4–5 numbers → push the minima to `b`, sort the
remaining 3, `pa` back. At most 10 operations, a constant, so it fits every class.
It is a base case, not a fourth strategy: `--bench` still reports the strategy selected
from the disorder. Forced flags (`--simple`, `--medium`, `--complex`) always run their
own algorithm, whatever the size.

### Results (random inputs, number of operations)

| Strategy | 100 numbers: worst / average | 500 numbers: worst / average |
|---|---|---|
| `--simple` | 1684 / 1467 | 34 631 / 32 300 |
| `--medium` | 869 / 811 | 8311 / 8074 |
| `--complex` | 1084 / 1084 | 6784 / 6784 |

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