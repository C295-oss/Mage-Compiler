#!/bin/bash

# Run each task and output if it passes or not.



FOLDER="tests"
COMPILER="build/mage"

echo "Processing tests"

for test in "$FOLDER"/*.mge; do

    [ -e "$test" ] || continue

    echo "compiling test: $test"

    EXE_OUPUT=$( $COMPILER $test && ./test.out)

    # Run exe

    # output if text passed or not

    # delete exe

done
