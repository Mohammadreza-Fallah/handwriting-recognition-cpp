#!/bin/sh
if [ "$#" -eq "1" ]
then
    ./test_build.sh
    src/mnist "$1"
else
    echo "There isnt't one positional arguments, but $# \n"
fi