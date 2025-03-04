#include <fstream>
#include <iostream>
#include <random>
#include <math.h>
#include "Eigen/Core"
using namespace std;





//TODO: run read_dataset_images.sh with path from input file (no function for one by one in read_dataset_images --> call with index i & for loop if more than one image)
int loadImage() {
    return 0;
}

//TODO: run read_dataset_labels for true class probability for cross-entropy
int loadLabel() {
    return 0;
}

//FORWARD PROPAGATION

//TODO: Paramter initialization; return: weight matrix (in main for FC1 and FC2 different weights); same seed, same result
Eigen::MatrixXd parameters(unsigned seed, int previousSize, int hiddenSize) {
    //create weight and bias matrices
    Eigen::MatrixXd weights(previousSize, hiddenSize);
    Eigen::MatrixXd bias = Eigen::MatrixXd::Zero(hiddenSize, 1);

    //fill weight matrix with random numbers from the normal distribution
    double deviation = sqrt(1.0/(double)previousSize);
    default_random_engine generator(seed);
    normal_distribution<double> distribution (0.0, deviation);
    for (int i = 0; i < previousSize; ++i) {
        for (int j = 0; j < hiddenSize; ++j) {
            weights(i,j) = distribution(generator);
        }
    }

    return weights;     
}

//TODO: Fully-connected layer 1 (FC1)
Eigen::VectorXd fc1() {

}

//TODO: ReLU activation function
Eigen::VectorXd reLU() {

}

//TODO: Fully-connected layer 2 (FC2)
Eigen::VectorXd fc2() {

}

//TODO: Softmax activation function
Eigen::VectorXd softmax() {

}

//TODO: Cross-entropy loss computation
Eigen::VectorXd crossEntropy() {

}


//BACKWARD PROPAGATION

//TODO: initial error tensor
Eigen::VectorXd crossEntropyError() {

}

//TODO: softmax backward pass
Eigen::VectorXd softmaxBack() {

}

//TODO: FC2 backward pass
Eigen::VectorXd fc2Back() {

}

//TODO: ReLU backward pass
Eigen::VectorXd reLuBack() {

}

//TODO: FC1 backward pass
Eigen::VectorXd fc1Back() {

}

//TODO: calculate new weights with SGD (in main for FC1 and FC2 separately)
Eigen::MatrixXd sgdOptimization() {

}


//other functions
int checkFileError (ifstream& file) {
    if (!file) {                                                           //checks for errors with f [used in two files]
        cerr << "Couldn't open file\n";
        if (file.bad()) {
            cerr << "badbit is set" << endl;
        }
        if (file.fail()) {
            cerr << "Error details: " << strerror(errno) << endl;
        }
        return 1;
    }
    return 0;
}



int main(int argc, char const *argv[]) {
    //deal with input file for configuration of network -> get values for network configuration
    //stream for configuration file & check for specific errors
    string configFile = argv[1];
    ifstream f(configFile);
    if(checkFileError(f) == 1) {
           return 1;
    }
    //names in file for finding their values
    string nTrainImages = "rel_path_train_images";
    string nTrainLabels = "rel_path_train_labels";
    string nTestImages = "rel_path_test_images";
    string nTestLabels = "rel_path_test_labels";
    string nOutputFile = "rel-path-log-file";
    string nNumberEpochs = "num_epochs";
    string nBatchSize = "batch_size";
    string nHiddenSize = "hidden_size";
    string nLearningRate = "learning_rate";
    //variables to store values in
    string trainImages;
    string trainLabels;
    string testImages;
    string testLabels;
    string outputFile;
    int numberEpochs;
    int batchSize;
    int hiddenSize;
    double learningRate;
    //read values from file into the correct variables
    string buffer;
    if(f.is_open()) {
        //find in file
        while(f >> buffer){
            if(buffer == nTrainImages) {
                f >> buffer;
                f >> buffer;
                trainImages = buffer;
                //cout << "trainImages: " << trainImages << "\n";
                continue;
            }else if(buffer == nTrainLabels){
                f >> buffer;
                f >> buffer;
                trainLabels = buffer;
                //cout << "trainLabels: " << trainLabels << "\n";
                continue;
            }else if(buffer == nTestImages){
                f >> buffer;
                f >> buffer;
                testImages = buffer;
                //cout << "testImages: " << testImages << "\n";
                continue;
            }else if(buffer == nTestLabels){
                f >> buffer;
                f >> buffer;
                testLabels = buffer;
                //cout << "testLabels: " << testLabels << "\n";
                continue;
            }else if(buffer == nOutputFile){
                f >> buffer;
                f >> buffer;
                outputFile = buffer;
                //cout << "outputFile: " << outputFile << "\n";
                continue;
            }else if(buffer == nNumberEpochs){
                f >> buffer;
                f >> buffer;
                numberEpochs = stoi(buffer);
                //cout << "numberEpochs: " << numberEpochs << "\n";
                continue;
            }else if(buffer == nBatchSize){
                f >> buffer;
                f >> buffer;
                batchSize = stoi(buffer);
                //cout << "batchSize: " << batchSize << "\n";
                continue;
            }else if(buffer == nHiddenSize){
                f >> buffer;
                f >> buffer;
                hiddenSize = stoi(buffer);
                //cout << "hiddenSize: " << hiddenSize << "\n";
                continue;
            }else if(buffer == nLearningRate){
                f >> buffer;
                f >> buffer;
                learningRate = stod(buffer);
                //cout << "learningRate: " << learningRate << "\n";
                continue;
            }else{
                continue;
            }
        }
    } else {
            //if f not open, ends here
            cerr << "Couldn't open file" << endl;
            return 1;
            
    }
    f.close();
    cout << endl;


    //TODO: print output into file

    return 0;
}