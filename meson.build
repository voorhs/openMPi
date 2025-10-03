project('openMPi', 'c',
    version : '1.0.0',
    default_options : [
        'warning_level=3',
        'werror=false',
        'c_std=c11',
        'optimization=2'
    ]
)

# Find OpenMP dependency
openmp_dep = dependency('openmp')

# Math library dependency
math_dep = meson.get_compiler('c').find_library('m', required : false)

# Include directories
inc_dir = include_directories('include')

# Define sources
pi_calculator_lib = static_library('pi_calculator',
    'src/pi_calculator.c',
    include_directories : inc_dir,
    dependencies : [openmp_dep, math_dep]
)

# Main executable
executable('pi_estimator',
    'src/main.c',
    include_directories : inc_dir,
    link_with : pi_calculator_lib,
    dependencies : [openmp_dep, math_dep],
    install : true
)

# Enable testing
subdir('tests')

# Coverage option
if get_option('b_coverage')
    add_project_arguments('-fprofile-arcs', '-ftest-coverage', language : 'c')
    add_project_link_arguments('-fprofile-arcs', '-ftest-coverage', language : 'c')
endif
