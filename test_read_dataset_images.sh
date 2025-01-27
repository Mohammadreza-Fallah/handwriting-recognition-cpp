#!/bin/sh
if [ "$#" -eq "3" ]
then
    ./test_build.sh
    src/read_dataset_images
else
    echo "There aren't three positional arguments, but $# \n"
fi

