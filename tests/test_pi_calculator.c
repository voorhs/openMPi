#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wgnu-zero-variadic-macro-arguments"
#include <check.h>
#pragma GCC diagnostic pop
#include <math.h>
#include "pi_calculator.h"

// Test tolerance for floating point comparisons
#define EPSILON 1e-10

START_TEST(test_calculate_x)
{
    // Test basic x calculation
    double step = 0.01;
    long long i = 0;
    double expected = (0 + 0.5) * 0.01;
    double result = calculate_x(i, step);
    ck_assert_double_eq_tol(result, expected, EPSILON);
    
    // Test with different values
    i = 10;
    expected = (10 + 0.5) * 0.01;
    result = calculate_x(i, step);
    ck_assert_double_eq_tol(result, expected, EPSILON);
    
    // Test with smaller step
    step = 0.001;
    i = 5;
    expected = (5 + 0.5) * 0.001;
    result = calculate_x(i, step);
    ck_assert_double_eq_tol(result, expected, EPSILON);
}
END_TEST

START_TEST(test_calculate_sum_increment)
{
    // Test with x = 0.5
    double x = 0.5;
    double expected = 4.0 / (1.0 + x * x);
    double result = calculate_sum_increment(x);
    ck_assert_double_eq_tol(result, expected, EPSILON);
    
    // Test with x = 0.0 (should give 4.0)
    x = 0.0;
    expected = 4.0;
    result = calculate_sum_increment(x);
    ck_assert_double_eq_tol(result, expected, EPSILON);
    
    // Test with x = 1.0 (should give 2.0)
    x = 1.0;
    expected = 2.0;
    result = calculate_sum_increment(x);
    ck_assert_double_eq_tol(result, expected, EPSILON);
}
END_TEST

START_TEST(test_estimate_pi_small)
{
    // Test with small number of steps for quick verification
    long long num_steps = 1000;
    double result = estimate_pi(num_steps);
    
    // Pi should be approximately 3.14159, with some tolerance for numerical error
    ck_assert_double_ge(result, 3.0);
    ck_assert_double_le(result, 3.3);
}
END_TEST

START_TEST(test_estimate_pi_accuracy)
{
    // Test with more steps for better accuracy
    long long num_steps = 1000000;
    double result = estimate_pi(num_steps);
    
    // Should be close to actual Pi value
    double actual_pi = 3.14159265358979323846;
    ck_assert_double_eq_tol(result, actual_pi, 0.001);
}
END_TEST

Suite *pi_calculator_suite(void)
{
    Suite *s = suite_create("Pi Calculator");
    
    // Test case for calculate_x function
    TCase *tc_calculate_x = tcase_create("Calculate X");
    tcase_add_test(tc_calculate_x, test_calculate_x);
    suite_add_tcase(s, tc_calculate_x);
    
    // Test case for calculate_sum_increment function
    TCase *tc_sum_increment = tcase_create("Sum Increment");
    tcase_add_test(tc_sum_increment, test_calculate_sum_increment);
    suite_add_tcase(s, tc_sum_increment);
    
    // Test case for estimate_pi function
    TCase *tc_estimate_pi = tcase_create("Estimate Pi");
    tcase_add_test(tc_estimate_pi, test_estimate_pi_small);
    tcase_add_test(tc_estimate_pi, test_estimate_pi_accuracy);
    suite_add_tcase(s, tc_estimate_pi);
    
    return s;
}

int main(void)
{
    int number_failed;
    Suite *s = pi_calculator_suite();
    SRunner *sr = srunner_create(s);
    
    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    
    return (number_failed == 0) ? 0 : 1;
}
