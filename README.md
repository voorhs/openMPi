# OpenMPi - Parallel Pi Estimation

An educational project demonstrating numerical estimation of $\pi$ using OpenMP parallel programming in C.

## Overview

This project calculates the value of $\pi$ using numerical integration with the formula:

```math
\pi = \int_0^1 {4\over1+x^2}dx
```

The implementation uses OpenMP for parallel computation and demonstrates best practices for C project structure, testing, and continuous integration.

## Features

- **Parallel Computing**: Uses OpenMP for multi-threaded execution
- **Modular Design**: Separate functions for x calculation and sum increment (for educational purposes)
- **Unit Testing**: Comprehensive tests using the Check framework
- **Code Coverage**: Coverage reporting with gcovr via custom Meson targets
- **Code Style**: Consistent formatting with clang-format integration
- **Static Analysis**: Optional clang-tidy integration for code quality
- **CI/CD**: GitHub Actions for automated testing and style checking
- **Cross-platform**: Builds on Linux and macOS
- **Modern Build System**: Meson with custom targets for development workflow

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
- **Development Tools**: gcovr (coverage), clang-format (formatting), clang-tidy (static analysis) - all optional

### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install meson ninja-build gcc libomp-dev check gcovr clang-format clang-tidy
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
ninja -C builddir cov-summary      # Print coverage summary to console
ninja -C builddir cov-report       # Generate HTML coverage report
```

## Development Tools

The project includes several custom Meson targets for development tasks:

### Code Formatting
```bash
# Check code formatting
ninja -C builddir format-check

# Apply automatic formatting
ninja -C builddir format
```

### Static Analysis
```bash
# Run clang-tidy (if available)
ninja -C builddir clang-tidy
```

### Coverage Reporting
```bash
# Console coverage summary
ninja -C builddir cov-summary

# Generate HTML coverage report
ninja -C builddir cov-report
```

### Complete Development Workflow
```bash
# Setup project with coverage
meson setup builddir -Db_coverage=true

# Build and test
meson compile -C builddir
meson test -C builddir

# Check code quality
ninja -C builddir format-check     # Style check
ninja -C builddir cov-summary      # Coverage check
ninja -C builddir clang-tidy       # Static analysis (optional)

# Fix issues
ninja -C builddir format           # Auto-fix formatting
```

## Algorithm Explanation

The program estimates π using the integral:

```math
\pi = \int_0^1 {4\over1+x^2}dx
```

This is approximated using the rectangular rule:
1. Divide $[0,1]$ into $n$ equal intervals
2. For each interval `i`, calculate `x = (i + 0.5) * step`
3. Sum up $4/(1+x^2)$ for all intervals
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

Accuracy improves with more steps, converging to $\pi$:
```
3,1415926535 8979323846 2643383279 5028841971 6939937510 5820974944 5923078164 0628620899 8628034825 3421170679 8214808651 3282306647 0938446095 5058223172 5359408128 4811174502 8410270193 8521105559 6446229489 5493038196 4428810975 6659334461 2847564823 3786783165 2712019091 ...
```

## License

This project is created for educational purposes. Feel free to use and modify as needed for learning.
