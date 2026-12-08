#!/usr/bin/env bash
# Usage: tests/run_tests.sh [path-to-binary]
# Checks that the safe algorithms finish and the naive one deadlocks.

BIN="${1:-build/dining}"
pass=0; fail=0

check() {  # check <description> <expected-exit> <timeout-secs> <args...>
    local desc="$1" expected="$2" secs="$3"; shift 3
    timeout "$secs" "$BIN" "$@" > /dev/null 2>&1
    local code=$?
    if [ "$code" -eq "$expected" ]; then
        echo "PASS: $desc"; pass=$((pass + 1))
    else
        echo "FAIL: $desc (exit $code, expected $expected)"; fail=$((fail + 1))
    fi
}

check "ordered finishes"            0   30 ordered 3
check "waiter finishes"             0   30 waiter 3
check "naive deadlocks (timeout)"   124  5 naive 3
check "unknown algorithm rejected"  1    5 bogus

echo "Passed: $pass, Failed: $fail"
[ "$fail" -eq 0 ]