#include <fstream>
#include <iostream>
#include <random>
#include <math.h>
#include <tuple>
#include <sys/wait.h>
#include <sys/types.h>
#include "Eigen/Core"
using namespace std;



//other functions
int checkFileError (ifstream& file) {
    if (!file) {                                                           //checks for errors with f [used in three times in two files]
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


//run read_dataset_images.sh with path from input file; for one image
Eigen::VectorXd loadImage(string imagePath, string imageOutput, string index, bool firstCall) {

    pid_t pid = fork();
    int status;
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    } else if (pid > 0){
        //parent
        
        //wait for child to finish read_dataset_images
        if (waitpid(pid, &status, 0) == -1) {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }
        
        //put pixel values into vector
        Eigen::VectorXd inputLayer(784);
        ifstream f(imageOutput);
        string buffer;
        if(checkFileError(f) == 1) {
            exit(EXIT_FAILURE);
        }
        if(f.is_open()) {
            int counter = 0;
            while(f >> buffer) {
                if (counter != 0) {
                    cerr << "Image file is longer than expected" << endl;
                    exit(EXIT_FAILURE);
                }
                f >> buffer;
                f >> buffer;
                for(int i = 0; i < 784; ++i){
                    f >> buffer;
                    inputLayer(i) = stod(buffer);
                }
                counter++;
            }
        } else {
            //if f not open, ends here
            cerr << "Couldn't open file" << endl;
            exit(EXIT_FAILURE);
        }
        f.close();
        return inputLayer;
    } else {
        //child
        //execute read_dataset_images
        string executable = "./read_dataset_images.sh";
        string flag = firstCall ? "true" : "false";
        char * arguments[] = {executable.data(), imagePath.data(), imageOutput.data(), index.data(), flag.data(), NULL};
        execvp(executable.data(), arguments);
        //incase execvp fails and returns
        cerr << "Programm call read_dataset_images failed" << endl;
        exit(EXIT_FAILURE);
    }

}

//TODO: run read_dataset_labels for true class probability for cross-entropy
Eigen::VectorXd loadLabel(string labelPath, string labelOutput, string index) {
    pid_t pid = fork();
    int status;
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    } else if (pid > 0){
        //parent

        //wait for child to finish read_dataset_images
        if (waitpid(pid, &status, 0) == -1) {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }        

        //put label values into vector
        Eigen::VectorXd label(10);
        ifstream f(labelOutput);
        string buffer;
        if(checkFileError(f) == 1) {
            exit(EXIT_FAILURE);
        }
        if(f.is_open()) {
            int counter = 0;
            while(f >> buffer) {
                if (counter != 0) {
                    cerr << "Label file is longer than expected" << endl;
                    exit(EXIT_FAILURE);
                }
                f >> buffer;
                for(int i = 0; i < 10; ++i){
                    f >> buffer;
                    label(i) = stod(buffer);
                }
                counter++;
            }
        } else {
            //if f not open, ends here
            cerr << "Couldn't open file" << endl;
            exit(EXIT_FAILURE);
        }
        f.close();
        return label;
    } else {
        //child
        //execute read_dataset_labels
        string executable = "./read_dataset_labels.sh";
        char * arguments[] = {executable.data(), labelPath.data(), labelOutput.data(), index.data(), NULL};
        execvp(executable.data(), arguments);
        //incase execvp fails and returns
        cerr << "Programm call read_dataset_labels failed" << endl;
        exit(EXIT_FAILURE);

    }
}

//FORWARD PROPAGATION

//Paramter initialization; return: weight matrix (in main for FC1 and FC2 different weights); same seed, same result
tuple<Eigen::MatrixXd, Eigen::MatrixXd> parameters(unsigned seed, int previousSize, int hiddenSize) {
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

    return {weights, bias};
    //call with auto [weight, bias] = parameters(seed, previousSize, hiddenSize)  
}

//Fully-connected layer; can be used for FC1 and FC2
Eigen::VectorXd fc(Eigen::MatrixXd weights, Eigen::MatrixXd bias, Eigen::VectorXd previousLayer) {
    Eigen::VectorXd hiddenLayer (weights.cols());
    hiddenLayer = ((weights.transpose() * previousLayer) + bias);
    return hiddenLayer;
}

//ReLU activation function
Eigen::VectorXd reLU(Eigen::VectorXd previousLayer) {
    int size = previousLayer.rows();
    Eigen::VectorXd activationLayer (size);
    for (int i = 0; i < size; ++i) {
        activationLayer(i) = max(0.0, previousLayer(i));
    }
    return activationLayer;
}

/*Fully-connected layer 2 (FC2)
Eigen::VectorXd fc2() {

}*/

//Softmax activation function
Eigen::VectorXd softmax(Eigen::VectorXd previousLayer) {
    int size = previousLayer.rows();
    double divisor = 0;
    double max = previousLayer(0);
    for (int i = 0; i < size; ++i) {
        if (max < previousLayer(i)) {
            max = previousLayer(i);
        }
    }
    for (int i = 0; i < size; ++i) {
        divisor = divisor + exp(previousLayer(i)-max);
    }
    Eigen::VectorXd activationLayer (size);
    for (int i = 0; i < size; ++i) {
        activationLayer(i) = exp(previousLayer(i) - max) / divisor;
    }
    //cout << "max value in activation layer: " << max << endl;
    return activationLayer;
}

//TODO: Cross-entropy loss computation
tuple<int, double> crossEntropy(Eigen::VectorXd label, Eigen::VectorXd previousLayer) {
    int sizeLabel = label.rows();
    int position;
    for (int i = 0; i < sizeLabel; ++i) {
        position = i;
        if (label(i) == 1.0) {
            break;
        }
    }
    //cout << "Calculated postion of 1.0 value: " << position << endl;
    return {position, log(previousLayer(position))};
}


// Backward Propagation Functions (Completed)
// ------------------------

// Compute the initial error tensor at the output (cross-entropy with softmax)
// For softmax + cross-entropy, derivative = predicted - target.
Eigen::VectorXd crossEntropyError(const Eigen::VectorXd &predicted, const Eigen::VectorXd &target) {
    return predicted - target;
}

// Softmax backward pass is integrated into crossEntropyError.
// Here, we replicate the same function.
Eigen::VectorXd softmaxBack(const Eigen::VectorXd &predicted, const Eigen::VectorXd &target) {
    return predicted - target;
}

// FC2 backward pass: Given W2 and the error at output (delta2), propagate error back to hidden layer.
Eigen::VectorXd fc2Back(const Eigen::MatrixXd &W2, const Eigen::VectorXd &delta2) {
    return W2 * delta2;
}

// ReLU backward pass: Given pre-activation vector z and error delta from next layer,
// compute elementwise product with derivative of ReLU.
Eigen::VectorXd reLuBack(const Eigen::VectorXd &z, const Eigen::VectorXd &deltaHidden) {
    Eigen::VectorXd deltaReLU(z.size());
    for (int i = 0; i < z.size(); i++) {
        double deriv = (z(i) > 0) ? 1.0 : 0.0;
        deltaReLU(i) = deltaHidden(i) * deriv;
    }
    return deltaReLU;
}

// FC1 backward pass: Propagate error from FC1 to input (if needed).
Eigen::VectorXd fc1Back(const Eigen::MatrixXd &W1, const Eigen::VectorXd &delta1) {
    return W1 * delta1;
}

// SGD Optimization: Update weights using gradients.
Eigen::MatrixXd sgdOptimization(const Eigen::MatrixXd &W, const Eigen::MatrixXd &gradW, double lr) {
    return W - lr * gradW;
}


//output file
int writeToFile (ofstream& fileOut, int batch, int image, int prediction, int label, int newBatch) {
    if(fileOut.is_open()) {
        if(newBatch == 0) {
            fileOut << "Current batch: " << batch << "\n";
        }
        fileOut << " - image " << image << ": Prediction=" << prediction << ". Label=" << label << "\n";
        return 0;
    }
    return 1;
}

//read number of images into numberImages
int amountOfImages () {
    ifstream fileNumberImages ("number_of_images.txt");
    if(checkFileError(fileNumberImages) == 1) {
        return 1;
    }
    int numberImages;
    string buffer;
    if(fileNumberImages.is_open()) {
        while(fileNumberImages >> buffer) {
            numberImages = stoi(buffer);
        }
    } else {
        //if file not open, ends here
        cerr << "Couldn't open file" << endl;
        exit(EXIT_FAILURE);    
    }
    fileNumberImages.close();
    return numberImages;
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
    string nOutputFile = "rel_path_log_file";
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
    //cout << endl;



    //TRAINING PHASE

    //get number of images
    bool firstCall = true;
    //put pixel values into vector
    Eigen::VectorXd inputLayer = loadImage(trainImages, "image_out.txt", "0", firstCall);
    int numberImages = amountOfImages();

    //weights and bias for FC1
    auto [weight1, bias1] = parameters(125, inputLayer.rows(), hiddenSize);
    //weights and bias for FC2
    auto [weight2, bias2] = parameters(50, hiddenSize, 10);

    //loop for all images
    firstCall = false;
    ofstream fileOut(outputFile);
    int currentEpoch = 0;
    while(currentEpoch < numberEpochs) {
        //fileOut << "Current epoch: " << currentEpoch << "\n";
        for (int i = 0; i < numberImages; ++i) {
            string iAsString = to_string(i);

            //Forward propagation
            //put pixel values into vector
            if (i != 0) {
            Eigen::VectorXd inputLayer = loadImage(trainImages, "image_out.txt", iAsString, firstCall);
            }
            //FC1
            Eigen::VectorXd hiddenLayer1 = fc(weight1, bias1, inputLayer);
            //ReLU
            Eigen::VectorXd activationLayer1 = reLU(hiddenLayer1);
            //FC2
            Eigen::VectorXd hiddenLayer2 = fc(weight2, bias2, activationLayer1);
            //softmax
            Eigen::VectorXd activationLayer2 = softmax(hiddenLayer2);
            //put label into vector
            Eigen::VectorXd label = loadLabel(trainLabels, "label_out.txt", iAsString);
            int labelEx = 0;
            while (label(labelEx) != 1.0) {
                labelEx++;
            }
            //cross-entropy loss
            //cout << "First forward propagation" << endl;
            auto [position, loss] = crossEntropy(label, activationLayer2);

            //Backward propagation

            //cout << "Backward propagation" << endl;
            Eigen::VectorXd delta2 = crossEntropyError(activationLayer2, label);
            // Compute gradient for FC2: 
            // For simplicity, compute gradW2 = outer(activationLayer1, delta2).
            Eigen::MatrixXd gradW2 = activationLayer1 * delta2.transpose();
            // Gradient for bias for FC2 is delta2.
            Eigen::VectorXd gradb2 = delta2;
            // Propagate error to hidden layer from FC2.
            Eigen::VectorXd delta_hidden = fc2Back(weight2, delta2);
            // Compute ReLU backward pass.
            Eigen::VectorXd delta1 = reLuBack(hiddenLayer1, delta_hidden);
            // Compute gradient for FC1: outer(inputLayer, delta1).
            Eigen::MatrixXd gradW1 = inputLayer * delta1.transpose();
            // Gradient for bias for FC1 is delta1.
            Eigen::VectorXd gradb1 = delta1;
            // Update weights with SGD.
            weight2 = sgdOptimization(weight2, gradW2, learningRate);
            // Update bias for FC2.
            for (int i = 0; i < bias2.rows(); i++) {
                bias2(i, 0) -= learningRate * gradb2(i);
            }
            weight1 = sgdOptimization(weight1, gradW1, learningRate);
            for (int i = 0; i < bias1.rows(); i++) {
                bias1(i, 0) -= learningRate * gradb1(i);
            }

            // Final forward pass after one update.
            //cout << "Second forward propagation" << endl;
            Eigen::VectorXd hiddenLayer1_final = fc(weight1, bias1, inputLayer);
            Eigen::VectorXd activationLayer1_final = reLU(hiddenLayer1_final);
            Eigen::VectorXd hiddenLayer2_final = fc(weight2, bias2, activationLayer1_final);
            Eigen::VectorXd output_final = softmax(hiddenLayer2_final);
            auto [positionF, lossF] = crossEntropy(label, output_final);
            //cout << "Final network output: \n" << output_final << endl;
            //cout << "Final loss: " << lossF << endl;
            //cout << "original loss:" << loss << endl;

            //print output into file
            int batch = 0;
            int currentImageInBatch = 0;
            if (currentImageInBatch >= batchSize) {
                currentImageInBatch = 0;
            }
            if(writeToFile(fileOut, batch, i, positionF, labelEx, currentImageInBatch) == 1) {
                cerr << "Writing mnist output to file failed" << endl;
                return 1;
            }
            currentImageInBatch++;
        }
    currentEpoch++;
    }
    fileOut.close();
    

    //put pixel values into vector
    //replace "mnist-datasets/single-image" with trainImages for training and testImages for testing
    //Eigen::VectorXd inputLayer = loadImage(trainImages, "image_out.txt", "0", firstCall);
    /*cout << inputLayer << endl;*/
    //weights and bias for FC1
    //auto [weight1, bias1] = parameters(125, inputLayer.rows(), hiddenSize);
    //cout << "weights 1: \n" << weight1 << "\n bias 1: \n" << bias1 << endl;
    //FC1
    //Eigen::VectorXd hiddenLayer1 = fc(weight1, bias1, inputLayer);
    //cout << "hidden layer 1: \n" << hiddenLayer1 << endl;
    //ReLU
    //Eigen::VectorXd activationLayer1 = reLU(hiddenLayer1);
    //cout << "activation Layer 1: \n" << activationLayer1 << endl;
    //weights and bias for FC2
    //auto [weight2, bias2] = parameters(50, activationLayer1.rows(), 10);
    //cout << "weights 2: \n" << weight2 << "\n bias 2: \n" << bias2 << endl;
    //FC2
    //Eigen::VectorXd hiddenLayer2 = fc(weight2, bias2, activationLayer1);
    //cout << "hidden layer 2: \n" << hiddenLayer2 << endl;
    //softmax
    //Eigen::VectorXd activationLayer2 = softmax(hiddenLayer2);
    //cout << "activation layer 2: \n" << activationLayer2 << endl;
    //put label into vector
    //Eigen::VectorXd label = loadLabel(trainLabels, "label_out.txt", "0");
    //int labelEx = 0;
    //while (label(labelEx) != 1.0) {
    //    labelEx++;
    //}
    //cout << "label vector: \n" << label << endl;
    //cross-entropy loss
    //cout << "First forward propagation" << endl;
    //auto [position, loss] = crossEntropy(label, activationLayer2);
    //cout << "loss:" << loss << endl;
    
 // --- Backward Propagation ---
    // Compute output error: delta2 = output - label.
    //cout << "Backward propagation" << endl;
    //Eigen::VectorXd delta2 = crossEntropyError(activationLayer2, label);
    //// Compute gradient for FC2: 
    //// For simplicity, compute gradW2 = outer(activationLayer1, delta2).
    //Eigen::MatrixXd gradW2 = activationLayer1 * delta2.transpose();
    //// Gradient for bias for FC2 is delta2.
    //Eigen::VectorXd gradb2 = delta2;
//
    //// Propagate error to hidden layer from FC2.
    //Eigen::VectorXd delta_hidden = fc2Back(weight2, delta2);
    //// Compute ReLU backward pass.
    //Eigen::VectorXd delta1 = reLuBack(hiddenLayer1, delta_hidden);
    //// Compute gradient for FC1: outer(inputLayer, delta1).
    //Eigen::MatrixXd gradW1 = inputLayer * delta1.transpose();
    //// Gradient for bias for FC1 is delta1.
    //Eigen::VectorXd gradb1 = delta1;

// Update weights with SGD.
    //weight2 = sgdOptimization(weight2, gradW2, learningRate);
    //// Update bias for FC2.
    //for (int i = 0; i < bias2.rows(); i++) {
    //    bias2(i, 0) -= learningRate * gradb2(i);
    //}
    //weight1 = sgdOptimization(weight1, gradW1, learningRate);
    //for (int i = 0; i < bias1.rows(); i++) {
    //    bias1(i, 0) -= learningRate * gradb1(i);
    //}

    // Print updated parameters (optional).
    /*
    cout << "Updated Weights 1: \n" << weight1 << endl;
    cout << "Updated Bias 1: \n" << bias1 << endl;
    cout << "Updated Weights 2: \n" << weight2 << endl;
    cout << "Updated Bias 2: \n" << bias2 << endl;
    */

    // Final forward pass after one update.
    //cout << "Second forward propagation" << endl;
    //Eigen::VectorXd hiddenLayer1_final = fc(weight1, bias1, inputLayer);
    //Eigen::VectorXd activationLayer1_final = reLU(hiddenLayer1_final);
    //Eigen::VectorXd hiddenLayer2_final = fc(weight2, bias2, activationLayer1_final);
    //Eigen::VectorXd output_final = softmax(hiddenLayer2_final);
    //auto [positionF, lossF] = crossEntropy(label, output_final);
    //cout << "Final network output: \n" << output_final << endl;
    //cout << "Final loss: " << lossF << endl;
    //cout << "original loss:" << loss << endl;


    //print output into file
    //implement batching & loop for multiple images


    




    //TEST
        //create small input layer
    /*
    Eigen::VectorXd inputLayer (10);
    for (int i = 0; i < 10; ++i) {
        inputLayer(i) = 10;
    }
    cout << "input layer: \n" << inputLayer << endl;
        //create weights and bias
    auto [weights1, bias1] = parameters(125, inputLayer.rows(), 8);
    cout << "weights: \n" << weights1 << "\n bias: \n" << bias1 << endl;
        //fc1
    Eigen::VectorXd hiddenLayer1 = fc(weights1, bias1, inputLayer);
    cout << "hidden layer 1: \n" << hiddenLayer1 << endl;
        //ReLU
    Eigen::VectorXd activationLayer1 = reLU(hiddenLayer1);
    cout << "activation layer 1: \n" << activationLayer1 << endl;
        //FC2
    auto [weights2, bias2] = parameters(50, activationLayer1.rows(), 5);
    cout << "weights 2: \n" << weights2 << "\n bias 2: \n" << bias2 << endl;
    Eigen::VectorXd hiddenLayer2 = fc(weights2, bias2, activationLayer1);
    cout << "hidden layer 2: \n" << hiddenLayer2 << endl;
        //softmax
    Eigen::VectorXd activationLayer2 = softmax(hiddenLayer2);
    cout << "activation layer 2: \n" << activationLayer2 << endl;
        //cross-entropy loss
    Eigen::VectorXd label = Eigen::VectorXd::Zero(5);
    label(3) = 1.0;
    cout << "label vector: \n" << label << endl;
    double loss = crossEntropy(label, activationLayer2);
    cout << "loss:" << loss << endl;
    */    



    return 0;
}