# Push_swap

*This project has been created as part of the 42 curriculum by jgjoka, msayo-ep.*

## Description

Push_swap is an algorithmic sorting project that challenges students to sort data on a stack using a limited set of instructions with the minimum possible number of operations. The project requires implementing multiple sorting strategies with different complexity classes and selecting the optimal approach based on input characteristics.

The program works with two stacks (a and b) and a specific set of operations (swap, push, rotate, reverse rotate) to sort integers in ascending order. The goal is to output the sequence of operations that sorts the input efficiently.

This project explores fundamental concepts in algorithmic complexity, including Big-O notation, time-space tradeoffs, and adaptive algorithm design. It is a group project completed by exactly 2 learners working together.

## Instructions

### Compilation

```bash
make
```

This will compile the `push_swap` executable.

### Usage

Basic usage (uses adaptive strategy by default):
```bash
./push_swap [numbers...]
```

Force a specific strategy:
```bash
./push_swap --simple [numbers...]    # O(n²) algorithm
./push_swap --medium [numbers...]    # O(n√n) algorithm
./push_swap --complex [numbers...]   # O(n log n) algorithm
./push_swap --adaptive [numbers...]  # Adaptive algorithm (default)
```

Enable benchmark mode:
```bash
./push_swap --bench [numbers...]
```

The benchmark mode outputs diagnostic information to stderr, including:
- Disorder percentage
- Strategy used and complexity class
- Total operation count
- Breakdown of each operation type

### Examples

```bash
# Sort a small list
./push_swap 2 1 3 6 5 8

# Sort with specific strategy
./push_swap --complex 4 67 3 87 23

# Count operations
./push_swap 5 4 3 2 1 | wc -l

# Benchmark with large input
shuf -i 0-9999 -n 500 | xargs ./push_swap --bench 2> metrics.txt

# Verify correctness with checker
./push_swap 4 67 3 87 23 | ./checker_linux 4 67 3 87 23
```

### Available Operations

- `sa`, `sb`, `ss` - swap top two elements
- `pa`, `pb` - push from one stack to another
- `ra`, `rb`, `rr` - rotate (shift up)
- `rra`, `rrb`, `rrr` - reverse rotate (shift down)

## Algorithm Implementation

### 1. Simple Algorithm (O(n²))

**Implementation:** Insertion sort adaptation

**Rationale:** This baseline algorithm provides a straightforward approach for small datasets or nearly-sorted inputs. It repeatedly finds the minimum element in stack a and pushes it to stack b, then pushes everything back in sorted order.

**Complexity:** O(n²) operations in worst case, as each element may require up to n comparisons and moves.

### 2. Medium Algorithm (O(n√n))

**Implementation:** Chunk-based sorting with √n buckets

**Rationale:** By dividing the input into √n chunks and processing each chunk separately, we reduce the number of rotations needed compared to simple algorithms while maintaining reasonable memory usage. Elements are grouped by value ranges and pushed to stack b in chunks, then pulled back in sorted order.

**Complexity:** O(n√n) operations, as we process n elements across √n chunks.

### 3. Complex Algorithm (O(n log n))

**Implementation:** Radix sort adaptation using binary representation

**Rationale:** Radix sort is particularly effective for the push_swap constraints as it requires a predictable number of passes (based on bit length) and works well with stack operations. We sort by examining bits from least to most significant, partitioning elements between stacks based on bit values.

**Complexity:** O(n log n) operations, with log n passes over n elements.

### 4. Adaptive Algorithm

**Implementation:** Disorder-based strategy selection

**Rationale:** Different inputs benefit from different approaches. By measuring disorder (inversions) before sorting, we can select the optimal strategy:

- **Low disorder (< 0.2):** Uses optimized insertion with early termination - O(n)
- **Medium disorder (0.2 - 0.5):** Uses chunk-based sorting - O(n√n)  
- **High disorder (≥ 0.5):** Uses radix sort - O(n log n)

This adaptive approach ensures optimal performance across all input types, from nearly-sorted to completely random data.

### Disorder Metric

The disorder metric measures how far the input is from sorted order by calculating the ratio of inversions (pairs where a larger number appears before a smaller one) to total pairs. A disorder of 0 means perfectly sorted, while 1 means reverse sorted.

## Performance Benchmarks

Target performance (using adaptive strategy):

**100 random numbers:**
- Minimum: < 2000 operations
- Good: < 1500 operations  
- Excellent: < 700 operations

**500 random numbers:**
- Minimum: < 12000 operations
- Good: < 8000 operations
- Excellent: < 5500 operations

## Resources

### Classic References
- **Introduction to Algorithms (CLRS)** - Comprehensive coverage of sorting algorithms and complexity analysis
- **The Art of Computer Programming, Vol. 3** by Donald Knuth - Detailed discussion of sorting and searching
- **Algorithms, 4th Edition** by Sedgewick & Wayne - Practical algorithm implementation guide
- [Big-O Cheat Sheet](https://www.bigocheatsheet.com/) - Quick reference for algorithm complexity
- [Sorting Algorithm Visualizations](https://www.toptal.com/developers/sorting-algorithms) - Visual demonstrations of various sorting methods
- [Stack-based Algorithm Analysis](https://en.wikipedia.org/wiki/Stack_(abstract_data_type)) - Understanding stack data structures

### AI Usage
AI tools were used in the following capacity for this project:

- **Algorithm research:** Used to explore variations of sorting algorithms suitable for stack-based implementations and to understand complexity trade-offs
- **Code review:** Assisted in identifying potential edge cases and optimization opportunities in our implementations
- **Documentation:** Helped structure and refine explanations of algorithmic approaches and complexity analysis
- **Debugging support:** Provided insights when investigating complex behavioral issues and performance bottlenecks
- **README generation:** Used Claude AI to generate the initial structure of this README based on project requirements

All AI-generated code and explanations were thoroughly reviewed, tested, and validated by both team members to ensure complete understanding and correctness. We took full responsibility for understanding every line of code before integrating it into the project.

## Team Contributions

- **jgjoka:** 
- **msayo-ep:** 

Both team members contributed to algorithm design, code review, debugging, and testing throughout the project.

## Testing

The project includes comprehensive testing for:
- Edge cases (empty input, single element, two elements)
- Small lists (3-5 elements)
- Medium lists (100 elements)
- Large lists (500+ elements)
- Pre-sorted and reverse-sorted inputs
- Random distributions

Use the provided `checker` program to verify correctness of sorting sequences.