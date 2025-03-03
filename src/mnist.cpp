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

//TODO: Paramter initialization; return: weight matrix (in main for FC1 and FC2 different weights); fix random seed for random number generators
Eigen::MatrixXd parameters() {
    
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


int main(int argc, char const *argv[]) {
    //TODO: deal with input file for configuration of network -> get values for network configuration

    //TODO: print output into file
    return 0;
}