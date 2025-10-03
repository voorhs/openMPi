#ifndef PI_CALCULATOR_H
#define PI_CALCULATOR_H

/**
 * Calculate x coordinate for a given step in Pi approximation
 * @param i Step index
 * @param step Step size
 * @return x coordinate value
 */
double calculate_x(long long i, double step);

/**
 * Calculate increment for sum in Pi approximation
 * @param x The x coordinate
 * @return Increment value for sum
 */
double calculate_sum_increment(double x);

/**
 * Estimate Pi using numerical integration with OpenMP
 * @param num_steps Number of steps for integration
 * @return Estimated value of Pi
 */
double estimate_pi(long long num_steps);

#endif // PI_CALCULATOR_H
