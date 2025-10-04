#include "pi_calculator.h"

#include <stdio.h>

int main(void)
{
    long long num_steps = 100000000;
    double pi = estimate_pi(num_steps);
    printf("Estimated Pi = %.15f\n", pi);
    return 0;
}
