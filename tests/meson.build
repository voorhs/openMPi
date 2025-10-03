# Find Check testing framework
check_dep = dependency('check', required : false)

if check_dep.found()
    # Test executable
    test_pi_calculator = executable('test_pi_calculator',
        'test_pi_calculator.c',
        include_directories : inc_dir,
        link_with : pi_calculator_lib,
        dependencies : [check_dep, openmp_dep, math_dep]
    )
    
    # Register test
    test('Pi Calculator Tests', test_pi_calculator)
else
    message('Check framework not found, skipping tests')
endif
