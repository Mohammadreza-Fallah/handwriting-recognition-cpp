#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint> // For fixed-width integers
#include <string>
#include <iomanip> // For fixed precision
using namespace std;

// Function to read the number of labels from the MNIST file
int getNumberOfLabels(const string &filePath) {
    ifstream file(filePath, ios::binary);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << filePath << endl;
        return -1;
    }

    // Read the header
    int32_t magicNumber = 0, numberOfLabels = 0;
    file.read(reinterpret_cast<char *>(&magicNumber), sizeof(magicNumber));
    file.read(reinterpret_cast<char *>(&numberOfLabels), sizeof(numberOfLabels));

    // Convert from big-endian to host byte order
    magicNumber = __builtin_bswap32(magicNumber);
    numberOfLabels = __builtin_bswap32(numberOfLabels);

    if (magicNumber != 2049) { // Magic number for label files
        cerr << "Error: Invalid MNIST label file!" << endl;
        return -1;
    }

    return numberOfLabels;
}

// Function to get the label at a specific index
int getLabelAtIndex(const string &filePath, int labelIndex) {
    ifstream file(filePath, ios::binary);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << filePath << endl;
        return -1;
    }

    // Skip the header (8 bytes: 4 magic, 4 count)
    file.seekg(8);

    // Seek to the desired label
    file.seekg(labelIndex, ios::cur);

    // Read the label
    uint8_t label = 0;
    file.read(reinterpret_cast<char *>(&label), sizeof(label));

    return label;
}

// Function to convert a label to one-hot encoding
vector<double> oneHotEncode(int label) {
    vector<double> oneHot(10, 0.0); // Initialize a vector of size 10 with 0.0
    if (label >= 0 && label < 10) {
        oneHot[label] = 1.0;
    }
    return oneHot;
}

// Function to write a one-hot encoded tensor to a file
void writeTensorToFile(const vector<double> &tensor, const string &fileName) {
    ofstream outFile(fileName);
    if (!outFile.is_open()) {
        cerr << "Error: Unable to open output file " << fileName << endl;
        return;
    }
    //first two entries to match expected file
    outFile << 1 << "\n";
    outFile << 10 << "\n";

    // Write tensor values
    for (size_t i = 0; i < tensor.size(); ++i) {
        outFile << fixed << setprecision(0) << tensor[i];
        if (i < tensor.size() - 1) {
            outFile << "\n";
        }
    }
    outFile << endl;

    outFile.close();
}

int main(int argc, char const *argv[]) {
    if (argc < 4) {
        cerr << "Usage: " << argv[0] << " <label_dataset_input> <label_tensor_output> <label_index>" << endl;
        return 1;
    }

    string labelFilePath = argv[1];
    string outputFilePath = argv[2];
    int labelIndex = stoi(argv[3]);

    // Get the number of labels
    int numberOfLabels = getNumberOfLabels(labelFilePath);
    if (numberOfLabels < 0) return 1; // Error

    cout << "Number of labels: " << numberOfLabels << endl;

    if (labelIndex < 0 || labelIndex >= numberOfLabels) {
        cerr << "Error: Label index out of bounds!" << endl;
        return 1;
    }

    // Get the label at the specified index
    int label = getLabelAtIndex(labelFilePath, labelIndex);
    if (label < 0) return 1; // Error

    cout << "Label at index " << labelIndex << ": " << label << endl;

    // One-hot encode the label
    vector<double> oneHot = oneHotEncode(label);

    // Write the one-hot encoded tensor to the output file
    writeTensorToFile(oneHot, outputFilePath);

    cout << "One-hot encoded tensor written to " << outputFilePath << endl;

    return 0;
}
