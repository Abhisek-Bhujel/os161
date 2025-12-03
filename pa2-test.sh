#!/bin/bash

if ! ( [ -d kern ] && [ -d lib ] && [ -d man ] && [ -d mk ] ); then
    echo "$(tput setaf 1)error: $(tput sgr0)$0 was called from the wrong directory."
    exit 1
fi

# If the user hits Ctrl+C, just kill the script.
trap exit 0 INT

# Format of items in this list:
#
# test_name timeout
#
# So if you think a test needs a longer (or shorter) timeout, you can adjust the
# numerical values here. We will be replacing this script with our own copy (or
# otherwise bypassing it) when grading your projects, so feel free to adjust this
# script in any way you want.
#
# Read 'timeout --help' for more information on the valid values for timeouts.
test_cases=(
    "at-getpid-simple 1"
    "at-fork-pidagree 1"
    "at-fork-limit 5"
    "at-getppid-stable 1"
    "at-waitpid-waits 5"
    "at-waitpid-exitcodes 2"
    "at-waitpid-nochild 1"
    "at-waitpid-efault 1"
    "at-execv-simple 1"
    "at-execv-add 1"
    "at-execv-efault-arg 1"
    "at-exit-exits 1"
    "at-parameter-passing 1")

# Runs sys161 for the given test case.
#
# For most test cases, this just means running the corresponding program in
# /testbin. But for the parameter passing test specifically, we need to run
# a specific program in /testbin, and we need to pass it additional parameters
# on the OS/161 menu command line.
#
# So, BEWARE that the parameter-passing test is defined ENTIRELY by this bash
# script! It determines which arguments are passed, and those are synchronized
# to match with the provided pa2-check program.
run_sys161_for_test () {
    # Arguments: $1 = $test_name
    #            $2 = $test_timeout
    if [[ "$1" == "at-parameter-passing" ]]; then
        timeout "$2" sys161 kernel "p /testbin/at-args-noargv0 hello world parameter passing" > "pa2-test-output/$1-output.txt" 2>/dev/null
    else
        timeout "$2" sys161 kernel "p /testbin/$1" > "pa2-test-output/$1-output.txt" 2>/dev/null
    fi
}

# Run a single test case. Takes as its argument one of the items from the test
# case array, such as "ag-simple-getpid 1"
run_test () {
    # Split each test case into its name and timeout value.
    read -ra args <<< "$1"
    test_name="${args[0]}"
    test_timeout="${args[1]}"
    printf "Running test %-20b" "$test_name"
    cd root
    # Run the test with a normal timeout. Redirect output to the file.
    run_sys161_for_test "$test_name" "$test_timeout"
    cd ..
    printf " ... "
    # Run the checker.
    ./pa2-check "root/pa2-test-output/$test_name-output.txt" \
        --test-case "$test_name" \
        --output "root/pa2-test-output/$test_name-errors.txt" \
        --max-errors-stderr 1 \
        --failure-prefix-stderr "$(tput setaf 1)FAILED$(tput sgr0)"
    status="$?"
    if [ "$status" -eq 0 ]; then
        echo "$(tput setaf 2)SUCCESS$(tput sgr0)"
    elif [ "$status" -eq 16 ]; then
        # Note: the checker will always return 16 in the case of "detected an
        # error in the test".

        # Put a single newline after the autograder in case of error to more cleanly
        # separate the different tests.
        echo
    else
        # If the checker returns a non-zero error code, that isn't 16, that means
        # something like it couldn't open the kernel output file for reading, so
        # we don't know whether it was successful or not.
        echo "UNKNOWN -- checker internal error."
    fi
}

# Runs all the tests.
all() {
    make
    mkdir -p root/pa2-test-output

    for test in "${test_cases[@]}"
    do
        run_test "$test"
    done
}

# Prints a list of tests.
list() {
    echo "Available automated test cases:"
    for test in "${test_cases[@]}"
    do
        read -ra split <<< "$test"
        echo "  - ${split[0]}"
    done
}

# Runs a single test.
single() {
    # Use grep to extract the test case from the list.
    match=$(echo "${test_cases[@]}" | grep -oE "$1 [0-9]+")
    if [ "$?" -eq 0 ];  then
        make
        mkdir -p root/pa2-test-output
        run_test "$match"
    else
        echo "$(tput setaf 1)error: $(tput sgr0)Couldn't find a test matching '$1'."
        echo "       Run '$0 help' for help or '$0 list' for a list of test cases."
        exit 1
    fi
}

# Prints usage for the pa2-test.sh script.
usage() {
    echo
    echo "Usage: $0 all | list | help | <test_name>"
    echo
    echo "$0 all         -- run all test cases"
    echo "$0 list        -- print a list of available test cases"
    echo "$0 help        -- print this menu"
    echo "$0 <test_name> -- run a single test case"
    echo
    echo "If no argument is provided, all test cases will be run."
    echo
}

# Main driver of the script--simply determines what to do based on the first
# command-line argument.
case $1 in
    all) all ;;
    help) usage ;;
    list) list ;;
    # If the argument is empty, then run all tests.
    "") all ;;
    *) single $1 ;;
esac