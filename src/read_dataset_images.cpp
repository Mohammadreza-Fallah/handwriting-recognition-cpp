#include <iostream>
#include <fstream>
#include <string>
#include "tensor.hpp"
using namespace std;

const vector< vector<double>> v(28, vector<double>(28, 0));     //vector for Tensor; size 28x28

//for const 2d vectors; probably useless function, just for testing
int print2DVector (const vector <vector<double>> vec){
    vector<vector<double>>::const_iterator row;
    vector<double>::const_iterator col;
    for(row = vec.begin(); row != vec.end(); row++) {
        for(col = row->begin(); col != row->end(); col++) {
            cout << *col << " ";
        }
        cout << endl;
    }
    return 0;
}

int print1DVector (vector<size_t> vec) {
    for(auto i: vec){
        cout << i << " ";
    }
    return 0;
}

int getNumberOfImages () {

    return 0;
}

int getPixels () {

    return 0;
}

//fillTensor (Tensor<double> )


int main(int argc, char const *argv[]) {
    //type: char * argv[1]#
    //argc = 4; argv[0] = prog name; argv[1] = first arg; argv[2] = second arg; argv[3] = third arg

    //cout << "it works\n";
    
    const vector<size_t> vec(2, 28);
    Tensor<double> obj1;
    Tensor<double> ten(vec);
    //cout << ten;
    vector<size_t> vec1(2, 3);
    //vec1[0] = 10;
    vector<size_t> vec2(27, 20);
    //ten.operator()(vec1);
    cout << vec1.size() << "\n";
    cout << ten.rank() << "\n";
    ten.operator()(vec1);
    cout << ten << endl;


    return 0;
}