#!/bin/bash

# Check if the correct number of arguments is provided
if [ "$#" -ne 3 ]; then
    echo "Usage: $0 <label_dataset_input> <label_tensor_output> <label_index>"
    exit 1
fi

# Assign input arguments to variables
label_dataset_input="$1"
label_tensor_output="$2"
label_index="$3"

# Run the compiled program with the provided arguments
chmod +x build.sh
./build.sh
./src/read_dataset_labels "$label_dataset_input" "$label_tensor_output" "$label_index"

# Check if execution was successful
if [ $? -ne 0 ]; then
    echo "Error: read_dataset_labels failed to execute."
    exit 1
fi

echo "Execution successful. Output written to $label_tensor_output"
