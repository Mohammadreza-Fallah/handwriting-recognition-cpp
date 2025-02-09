echo "This script should read a dataset label into a tensor and pretty-print it into a text file..."

#!/bin/bash
# Shell script to execute the MNIST label reading task
if [ "$#" -ne 3 ]; then
    echo "Usage: $0 <label_dataset_input> <label_tensor_output> <label_index>"
    exit 1
fi

label_dataset_input=$1
label_tensor_output=$2
label_index=$3

./build/read_dataset_labels $label_dataset_input $label_tensor_output $label_index
