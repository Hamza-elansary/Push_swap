*This project has been created as part of the 42 curriculum by heal-ans, anarbia.*
 
# push_swap
 
## Description
 
`push_swap` sorts a stack of unique integers using only two stacks (`a` and `b`) and a fixed set of 11 operations, while printing the **smallest possible list of operations**. The sorted result must have the smallest number on top of stack `a`.
 
The program embeds **four sorting strategies** and can choose one at runtime:
 
| Flag | Strategy | Target class (in number of generated operations) |
|---|---|---|
| `--simple` | Selection sort | O(n²) |
| `--medium` | Chunk / window sort | O(n√n) |
| `--complex` | Cost-based insertion sort (Turk) | O(n log n) |
| `--adaptive` | Picks one of the above from the measured disorder (**default**) | O(n²) / O(n√n) / O(n log n) per regime |
 
Optional `--bench` prints, on **stderr**, the disorder (%), the strategy name and its complexity class, the total number of operations and the count of each operation. The operations themselves always go to **stdout**.
 
A bonus `checker` program reads the operations on stdin and answers `OK` or `KO`.
 
### Operations
 
| Op | Effect |
|---|---|
| `sa` `sb` `ss` | swap the top two elements of `a`, `b`, or both |
| `pa` `pb` | push the top of `b` onto `a` / the top of `a` onto `b` |
| `ra` `rb` `rr` | rotate up (top becomes last) |
| `rra` `rrb` `rrr` | reverse rotate (last becomes top) |
 
[Swap]
[Push]
[Rotate]
[Reverse Rotate]
 
## Instructions
 
### Build
 
```bash
make          # builds push_swap
make bonus    # builds checker (if your Makefile names the rule differently, adjust here)
make clean    # remove objects
make fclean   # remove objects and binaries
make re       # rebuild everything
```
 
### Usage
 
```bash
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <integers...>
```
 
```bash
$> ./push_swap 2 1 3 6 5 8                   # adaptive by default
$> ./push_swap --simple 5 4 3 2 1
$> ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker $ARG
OK
$> ./push_swap --bench --medium $(shuf -i 0-9999 -n 500)   # bench report on stderr
$> ./push_swap --simple 3 2 3
Error
```
 
Rules of the program: no arguments → prints nothing; invalid input (non-integer, out of `int` range, duplicates) → `Error\n` on stderr; operations are separated by `\n`; no global variables.
 
## Project structure
 
```
main.c                      entry point
parsing/parse_input.c       flags + arguments -> stack a
algorithms/
  select.c                  compute_disorder, pick_strategy, print_algorithm
  simple.c                  simple strategy
  medium.c                  medium strategy
  turk.c                    complex strategy (sort_three, sort_a_to_b, sort_b_to_a, final_rotate)
  cost.c  targets.c  moves.c   indexes, target nodes, rotation costs, move execution
  algo_utils.c              is_sorted, find_min/max_node, rotate_num, rotation_cost
  bench.c                   --bench output
operations/                 swap_ops.c  push_ops.c  rotate_ops.c  reverse_ops.c
utils/                      ft_lst.c  stack_utils.c  ft_split.c  ft_str.c  ft_atoi.c  ft_put.c  ft_math.c
ft_printf/                  fd-based ft_printf
bonus/                      checker.c checker_util.c
```
 
## Algorithms
 
### Disorder metric
 
Computed once, before any move (`compute_disorder`): over all pairs `i < j` of stack `a`, count the pairs where `a[i] > a[j]` (mistakes) and divide by the total number of pairs. The result is in `[0, 1]`: `0` = sorted, `1` = reversed. Cost: O(n²) time, O(1) extra space.
 
### Simple — O(n²)
 
Selection-style: while more than 3 elements remain in `a`, find the minimum (`find_min_node`), bring it to the top with the cheaper of `ra`/`rra` (`rotation_cost`, `rotate_num`) and `pb` it. Then `sort_three` on the rest and `pa` everything back.
*Bound:* n pushes, each preceded by at most ⌊n/2⌋ rotations → at most about n²/2 + O(n) operations. Extra space O(1).
 
### Medium — O(n√n)
 
Values are ranked (`assign_rank`) and processed in windows of about √n ranks (`sqrt_int`, `push_window`): elements whose rank falls inside the current window are pushed to `b` (rotating `a` / `b` as needed), then `b` is emptied back into `a` by repeatedly bringing the largest element to the top (`find_max_node`, `rotate_num`, `pa`).
*Bound:* about √n windows; each element is pushed once and each window costs O(n) rotations on `a` → O(n√n) for the scan, plus the return phase. Extra space O(1) beyond the ranks stored in the nodes.
 
### Complex — O(n log n) target
 
Cost-based insertion (Turk): push two elements to `b`, then repeatedly (`sort_a_to_b`) compute for every node of `a` its target in `b` (`find_target`), the rotation cost (`calculate_cost`, with `rr`/`rrr` sharing), choose the cheapest (`find_cheapest`) and execute it (`execute_moves`). When 3 elements remain, `sort_three`; then the same procedure from `b` to `a` (`sort_b_to_a`) and `final_rotate` puts the minimum on top.
*Measured behaviour:* see the benchmark table below. *Note for defense:* the O(n log n) claim must be argued in the Push_swap operation model; the cheapest-move choice keeps each insertion cheap in practice, but be ready to explain the worst-case upper bound you rely on.
 
### Adaptive (default)
 
`pick_strategy(flags, disorder)` chooses the method from the disorder measured before sorting:
 
| Disorder | Method | Class |
|---|---|---|
| `< 0.2` | simple | O(n²) |
| `0.2 ≤ d < 0.5` | medium | O(n√n) |
| `≥ 0.5` | complex | O(n log n) |
 

## Performance benchmark
 
Subject targets: 100 numbers → < 2000 (minimum), < 1500 (good), < 700 (excellent); 500 numbers → < 12000, < 8000, < 5500.
 
| Strategy | n = 100 (avg / max) | n = 500 (avg / max) |
|---|---|---|
| `--simple` | to-do | to-do |
| `--medium` | to-do | to-do |
| `--complex` | to-do | to-do |
| `--adaptive` | to-do | to-do |

 
## Contributions
 
| Learner | Contribution |
|---|---|
| heal-ans | to-do (e.g. parsing, operations, simple/medium strategies) |
| anarbia | to-do (e.g. complex strategy, adaptive selection, bench, checker) |
 
Both learners can explain every part of the code.
 
## Resources
 
- 42 subject: *push_swap* (strategies, disorder metric, benchmark targets).
- Sorting algorithm references: selection sort, chunk/bucket sort, radix sort, cost-based insertion (Turk) and their complexity analysis.
- Linux manual pages: `read`, `write`, `malloc`, `free`.
 
### Use of AI
 
to-do: state honestly how AI was used. For example: *Claude (Anthropic) was used to generate call-graph diagrams, documentation drafts and test tooling; all project code was written, reviewed and is understood by both learners.*
 
