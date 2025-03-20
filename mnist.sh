#!/bin/sh
if [ "$#" -eq "1" ]
then
    chmod +x build.sh
    ./build.sh
    src/mnist "$1"
else
    echo "There isnt't one positional arguments, but $# \n"
fi