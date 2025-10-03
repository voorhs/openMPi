# OpenMPi - Parallel Pi Estimation

An educational project demonstrating numerical estimation of π using OpenMP parallel programming in C.

## Overview

This project calculates the value of π using numerical integration with the formula:

π ≈ ∫₀¹ 4/(1+x²) dx

The implementation uses OpenMP for parallel computation and demonstrates best practices for C project structure, testing, and continuous integration.

## Features

- **Parallel Computing**: Uses OpenMP for multi-threaded execution
- **Modular Design**: Separate functions for x calculation and sum increment (for educational purposes)
- **Unit Testing**: Comprehensive tests using the Check framework
- **Code Coverage**: Coverage reporting with gcovr
- **Code Style**: Consistent formatting with clang-format
- **CI/CD**: GitHub Actions for automated testing and style checking
- **Cross-platform**: Builds on Linux and macOS

## Project Structure

```
openMPi/
├── .github/workflows/
│   └── ci.yml              # GitHub Actions CI/CD pipeline
├── include/
│   └── pi_calculator.h     # Function declarations
├── src/
│   ├── main.c              # Main application
│   └── pi_calculator.c     # Pi calculation implementation
├── tests/
│   ├── meson.build         # Test build configuration
│   └── test_pi_calculator.c # Unit tests
├── .clang-format           # Code style configuration
├── meson.build             # Main build configuration
└── README.md               # This file
```

## Building

### Prerequisites

- **Compiler**: GCC or Clang with C11 support
- **Build System**: Meson and Ninja
- **Dependencies**: OpenMP, libm (math library)
- **Testing**: Check framework (optional)
- **Coverage**: gcovr (optional)

### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install meson ninja-build gcc libomp-dev check gcovr clang-format
```

### macOS
```bash
brew install meson ninja libomp check gcovr clang-format
```

### Build Commands

```bash
# Configure build
meson setup builddir

# Build project
meson compile -C builddir

# Run the program
./builddir/pi_estimator
```

## Testing

```bash
# Run unit tests
meson test -C builddir --verbose

# Build with coverage
meson setup builddir -Db_coverage=true
meson compile -C builddir
meson test -C builddir

# Generate coverage report
gcovr --root . --filter src/ --html --html-details -o coverage.html
```

## Code Style

The project uses clang-format for consistent code formatting:

```bash
# Check code formatting
find src include tests -name "*.c" -o -name "*.h" | xargs clang-format --dry-run --Werror

# Apply formatting
find src include tests -name "*.c" -o -name "*.h" | xargs clang-format -i
```

## Algorithm Explanation

The program estimates π using the integral:

π = ∫₀¹ 4/(1+x²) dx

This is approximated using the rectangular rule:
1. Divide [0,1] into n equal intervals
2. For each interval i, calculate x = (i + 0.5) * step
3. Sum up 4/(1+x²) for all intervals
4. Multiply by step size to get π estimate

The calculation is parallelized using OpenMP's `parallel for` with reduction.

## Educational Notes

This project demonstrates several important concepts:

- **Parallel Programming**: OpenMP reduction for safe parallel summation
- **Numerical Methods**: Rectangular rule for numerical integration
- **Software Engineering**: Modular design, unit testing, CI/CD
- **C Programming**: Modern C practices, build systems, testing frameworks

## Performance

The algorithm has O(n) complexity where n is the number of steps. With OpenMP, it scales well across multiple cores. Typical performance on modern hardware:

- 1M steps: ~1ms
- 100M steps: ~100ms  
- 1B steps: ~10s

Accuracy improves with more steps, converging to π ≈ 3.14159265358979323846.

## License

This project is created for educational purposes. Feel free to use and modify as needed for learning.
