#!/usr/bin/env bash
DIR=${1:-.}

# use a precompiled header for the template to improve perf
"${CXX:-g++}" -Wall -Wfatal-errors -Wconversion -std=gnu++17 -O2 "$DIR/stress-tests/utilities/template.h" || exit 1
trap "rm -f $DIR/stress-tests/utilities/template.h.gch" EXIT

tests="$(find $DIR/stress-tests -name '*.cpp')"
declare -i pass=0
declare -i fail=0
failTests=""
ulimit -s 524288 2>/dev/null || ulimit -s "$(ulimit -Hs)"
for test in $tests; do
    echo "$(basename $test): "
    start=$SECONDS
    link_flags=()
    if [[ $(uname -s) == Darwin && $(basename "$test") == 2sat.cpp ]]; then
        link_flags=(-Wl,-stack_size,0x4000000)
    fi
    "${CXX:-g++}" -Wall -Wfatal-errors -Wconversion -std=gnu++17 -O2 "${link_flags[@]}" "$test" && ./a.out
    retCode=$?
    if (($retCode != 0)); then
        echo "Failed with $retCode"
        fail+=1
        failTests="$failTests$test\n"
    else
        pass+=1
    fi
    runtime=$((SECONDS - start))
    echo "Took $runtime seconds"
    rm -f a.out
    echo
done
echo "$pass/$(($pass+$fail)) tests passed"
if (($fail == 0)); then
    echo "No tests failed"
    exit 0
else
    echo -e "These tests failed: \n $failTests"
    exit 1
fi
