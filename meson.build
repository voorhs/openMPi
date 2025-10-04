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

# Coverage option - must be before build targets
if get_option('b_coverage')
    add_project_arguments('-fprofile-arcs', '-ftest-coverage', language : 'c')
    add_project_link_arguments('-fprofile-arcs', '-ftest-coverage', language : 'c')
endif

# Include directories
inc_dir = include_directories('include')

# Collect source files for custom targets
src_files = files(
    'src/pi_calculator.c',
    'src/main.c'
)

header_files = files(
    'include/pi_calculator.h'
)

test_files = files(
    'tests/test_pi_calculator.c'
)

all_source_files = src_files + header_files + test_files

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

# ============================================================================
# Custom targets for development tools
# ============================================================================

# Find development tools
clang_format = find_program('clang-format', required: false)
clang_tidy = find_program('clang-tidy', required: false)
gcovr = find_program('gcovr', required: false)

# Code formatting
if clang_format.found()
    run_target('format',
        command: [clang_format, '-i'] + all_source_files
    )
    
    run_target('format-check',
        command: [clang_format, '--dry-run', '--Werror'] + all_source_files
    )
endif

# Static analysis
if clang_tidy.found()
    run_target('clang-tidy',
        command: [
            clang_tidy,
            '--checks=-*,readability-*,performance-*,portability-*,modernize-*',
            '--header-filter=include/.*',
            '--'
        ] + src_files
    )
endif

# Coverage reporting
if gcovr.found()
    run_target('cov-report',
        command: [
            gcovr,
            '--root', meson.current_source_dir(),
            '--filter', meson.current_source_dir() / 'src/',
            '--exclude-directories', meson.current_build_dir() / 'tests',
            '--print-summary',
            '--html', '--html-details',
            '--output', 'coverage.html'
        ]
    )
    
    run_target('cov-summary',
        command: [
            gcovr,
            '--root', meson.current_source_dir(),
            '--filter', meson.current_source_dir() / 'src/',
            '--exclude-directories', meson.current_build_dir() / 'tests'
        ]
    )
endif
