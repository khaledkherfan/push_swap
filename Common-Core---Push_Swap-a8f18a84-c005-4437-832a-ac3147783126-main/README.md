*This activity has been created as part of the 42 curriculum by kkharfan, amdalal.*

---

## Description

**push_swap** is a sorting algorithm project using only two stacks and a limited set of operations. The program outputs the minimum sequence of moves to sort stack `a` using stack `b` as temporary storage.

### Goal
Sort random integers using predefined stack operations while minimizing move count. The project covers memory management, algorithm complexity analysis, and adaptive algorithm selection.

---

## Instructions

### Compilation
```bash
make              # Compile
make clean        # Remove object files
make fclean       # Full cleanup
make re           # Recompile
```

### Execution
```bash
./push_swap 3 2 1                              # Basic usage
./push_swap --bench 3 2 1                      # With benchmark stats (stderr)
./push_swap --simple 3 2 1                     # Force simple algorithm
./push_swap --medium 3 2 1                     # Force medium algorithm
./push_swap --complex 3 2 1                    # Force complex algorithm
./push_swap --adaptive 3 2 1                   # Adaptive selection (default)
```

### Validation
```bash
./push_swap 3 2 1 | ./checker_os 3 2 1         # Validate output
shuf -i 0-9999 -n 500 > args.txt
./push_swap $(cat args.txt) | ./checker_os $(cat args.txt)
./push_swap --bench $(cat args.txt) 2> bench.txt | ./checker_os $(cat args.txt)
```
Don't forget to take out the checker_os out from the folder 'Checker' before doing this!

### Input Requirements
- Valid 32-bit integers
- No duplicates
- Command-line arguments or stdin

### Errors
Invalid input → "Error\n" to stderr, exit code 1

---

## Stack Operations

| Op | Description |
|----|-------------|
| `sa`, `sb`, `ss` | Swap top 2 elements of stack a, b, or both |
| `pa`, `pb` | Push top element from b→a or a→b |
| `ra`, `rb`, `rr` | Rotate stack a, b, or both (shift up) |
| `rra`, `rrb`, `rrr` | Reverse rotate (shift down) |

---

## Algorithms

### Simple Algorithm - O(n²)
**Implementation**: `simple_algorithm.c`, `simple_algorithm_utils.c`

Minimum extraction with sorting. Finds min, pushes to b, repeats. Efficient for small inputs or high disorder.

### Medium Algorithm - O(n√n)  
**Implementation**: `medium_algorithm.c`, `medium_algorithm_more.c`, `medium_algorithm_plus.c`

Chunk-based sorting using median partitioning. Processes chunks with optimal forward/reverse rotations. Balances performance and complexity for medium-sized inputs.

### Complex Algorithm - O(n log n)
**Implementation**: `complex_algorithm.c`, `complex_algorithm_plus.c`

Radix sort by bit-level analysis. Assigns indices to elements, processes each bit position, separating into stacks based on bit values. Optimal for large, random inputs.

### Adaptive Algorithm
Automatically selects algorithm based on **disorder percentage** (inversions/total pairs):
- **disorder < 20%**: Simple (min extraction)
- **20% ≤ disorder < 50%**: Medium (chunks)
- **disorder ≥ 50%**: Complex (radix)

---

## Technical Decisions

**Linked Lists**: O(1) push/pop, dynamic sizing, matches stack abstraction

**Index Pre-computation**: Computed once during setup for radix sort (saves O(n²) vs. repeated computation)

**File Organization**: Separate files per algorithm for clarity and modularity

**Stderr for Benchmark**: Allows piping operations to checker while capturing stats separately

**Memory Cleanup**: `ft_lstclear()` properly frees all allocated nodes and content

---

## Resources

- **Algorithms**: Cormen et al. - "Introduction to Algorithms"
- **Big-O**: https://www.bigocheatsheet.com/
- **42 Norm**: Norminette C standard compliance

---

## AI Usage

**GitHub Copilot** assisted with:
- Memory leak detection and validation (Valgrind testing)
- Code optimization suggestions
- Documentation and example creation

**Not AI-generated**: Core algorithms, main debugging, strategic decisions, complexity analysis
