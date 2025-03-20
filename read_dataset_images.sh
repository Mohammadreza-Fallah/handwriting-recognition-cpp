#!/bin/sh
#echo "This script should read a dataset image into a tensor and pretty-print it into a text file..."
if [ "$#" -eq "3" ]
then
    chmod +x build.sh
    ./build.sh
    src/read_dataset_images "$1" "$2" "$3"
elif [ "$#" -eq "4" ]
then
    chmod +x build.sh
    ./build.sh
    src/read_dataset_images "$1" "$2" "$3" "$4"
else
    echo "There aren't three positional arguments, but $# \n"
fi