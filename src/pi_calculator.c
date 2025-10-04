#include <math.h>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
#include <omp.h>
#pragma GCC diagnostic pop
#include "pi_calculator.h"

double calculate_x(long long i, double step) {
    return (i + 0.5) * step;
}

double calculate_sum_increment(double x) {
    return 4.0 / (1.0 + x * x);
}

double estimate_pi(long long num_steps) {
    double step = 1.0 / (double) num_steps;
    double sum = 0.0;

    #pragma omp parallel for reduction(+:sum)
    for (long long i = 0; i < num_steps; i++) {
        double x = calculate_x(i, step);
        sum += calculate_sum_increment(x);
    }

    return step * sum;
}
