#include <iostream>
#include <fstream>
#include <string>
#include "Eigen/Core"
using namespace std;

const vector< vector<double>> v(28, vector<double>(28, 0));     //vector for Tensor; size 28x28; not used
const double linear = 1.0 / 255;

//for const 2d vectors; not used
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

//for 1d vector; not used
int print1DVector (vector<size_t> vec) {
    for(auto i: vec){
        cout << i << " ";
    }
    return 0;
}

//not used
Eigen::MatrixXd createMatrix () {
    Eigen::MatrixXd m(2,2);
    m(0,0) = 3;
    m(1,0) = 4;
    m(0,1) = 9;
    m(1,1) = 7;
    return m;
}

//not used
int getDir () {
    char* name = get_current_dir_name();
    cout << "Current working directory: " << name << "\n";
    free(name);
    return 0;
}

int checkFileError (ifstream& file) {
    if (!file) {                                                           //checks for errors with f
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

//not used
int printEntireFile (ifstream& file) {
    string s;
    while(getline(file, s)) {
        cout << s << endl;
    }
    return 0;
}

//not used
ifstream& goToLine (ifstream& file, int line) {                          //returns pointer to specified line --> doen't point to beginning of file anymore --> TODO: Change!
    file.seekg(ios::beg);
    for (int i = 0; i < line - 1; ++i) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
    }                                                                   //TODO: add message if line higher than amount of lines in file (?)
    return file;
}

//not used
int printLine (ifstream& file, int line) {                              //prints specified Line to cout --> after call to function, file doesn't point to beginning anymore --> TODO: Change!
    file.seekg(ios::beg);
    for (int i = 0; i < line - 1; ++i) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
    }                                                                   //TODO: add message if line higher than amount of lines in file (?)
    string l;
    getline(file, l);
    cout << l << endl;
    return 0;
}

//not used
int checkEndian() {
    unsigned int i = 1;
    char *c = (char*)&i;
    if (*c)   
        cout << "Little endian" << endl;
    else
        cout << "Big endian" << endl;
    getchar();
    return 0;
}

int reverseInt (int i) 
{
    unsigned char c1, c2, c3, c4;

    c1 = i & 255;
    c2 = (i >> 8) & 255;
    c3 = (i >> 16) & 255;
    c4 = (i >> 24) & 255;

    return ((int)c1 << 24) + ((int)c2 << 16) + ((int)c3 << 8) + c4;
}

double mapLinear(int value) {
    double result = linear * value;
    return result;
}

//not used
Eigen::MatrixXd readOneImage(ifstream& file, int n_rows, int n_cols) {
    Eigen::MatrixXd m(28,28);
    int pixelValue = 1;
    //for(int i=0;i<number_of_images;++i)
    for(int r = 0; r < n_rows; ++r) {
        for(int c = 0; c < n_cols; ++c) {
            file.read((char*)&pixelValue, sizeof(byte));
            m(r, c) = mapLinear(pixelValue);
        }
    }
    return m;
}

int skipToImage(ifstream& file, int n_rows, int n_cols, int index, int pixelValue) {         //TODO: in main check if index <= amount of images;
    int check = 0;
    for(int i = 0; i < index ; ++i){
        for(int r = 0; r < n_rows; ++r) {
            for(int c = 0; c < n_cols; ++c) {
                file.read((char*)&pixelValue, sizeof(byte));
            }
        }
        ++check;
    }
    return 0;
}

int readOneImageToFile (ifstream& file, string outputFile, int n_rows, int n_cols, int index) {
    int pixelValue = 1;
    ofstream fileOut(outputFile);
    if(fileOut.is_open()) {
        fileOut << 2 << "\n";
        fileOut << n_rows << "\n";
        fileOut << n_cols << "\n";
        if (index > 0) {
            skipToImage(file, n_rows, n_cols, index, pixelValue);
        }
        for(int r = 0; r < n_rows; ++r) {
            for(int c = 0; c < n_cols; ++c) {
                file.read((char*)&pixelValue, sizeof(byte));
                fileOut << mapLinear(pixelValue) << "\n";
            }
        }
        fileOut.close();
        return 0;
    }
    return 1;
}



int main(int argc, char const *argv[]) {
    //argc = 4; argv[0] = prog name; argv[1] = first arg; argv[2] = second arg; argv[3] = third arg

    string input = argv[1];
    string output = argv[2];
    

    //convert third argument to int
    istringstream str(argv[3]);
    int index;
    if ((str >> index) && str.eof()) {
        //successfully converted

        //stream for image dataset file & check for specific errors
        ifstream f(input, ios::binary);
        if(checkFileError(f) == 1) {
           return 1;
        }

        //initializes magic number, number of images, number of rows, and number of columns
        int magic_number=0;
        int number_of_images=0;
        int n_rows=0;
        int n_cols=0;
            //check if file is opened
        if(f.is_open()) {
            f.read((char*)&magic_number,sizeof(magic_number)); 
            magic_number= reverseInt(magic_number);
            f.read((char*)&number_of_images,sizeof(number_of_images));
            number_of_images= reverseInt(number_of_images);
            f.read((char*)&n_rows,sizeof(n_rows));
            n_rows= reverseInt(n_rows);
            f.read((char*)&n_cols,sizeof(n_cols));
            n_cols= reverseInt(n_cols);

        } else {
            //if f not open, ends here
            cerr << "Couldn't open file" << endl;
            return 1;
            
        }

        //save number of images for loop over all images in mnist.cpp
        if (argc == 5) {
            string flag = argv[4];
            if (flag == "true") {
                ofstream amountOfImages("number_of_images.txt");
                if(amountOfImages.is_open()) {
                    amountOfImages << number_of_images;
                    amountOfImages.close();
            }
            }
        }

        //read image to file
        readOneImageToFile(f, output, n_rows, n_cols, index);
        f.close();

    } else {
        //problems with conversion
        cerr << "Problem with third argument" << endl;
        return 1;
    }
    
    return 0;
}