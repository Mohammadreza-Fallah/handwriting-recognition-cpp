CXX = g++
CXXFLAGS = -Wall -std=c++20
read = read_dataset_images
read_O = read_dataset_images.o
labels = read_dataset_labels
labels_O = read_dataset_labels.o
mnist = mnist
mnist_O = mnist.o

.PHONY: all clean


all: $(read) $(labels) $(mnist)

#TODO: add all new executables and new .o objects
clean:
	rm -f $(read) $(read_O) $(labels) $(labels_O) $(mnist) $(mnist_O)

$(read): $(read_O)
	$(CXX) $(CXXFLAGS) -o $(read) $(read_O)

$(read_O): read_dataset_images.cpp
	$(CXX) $(CXXFLAGS) -c read_dataset_images.cpp

$(labels): $(labels_O)
	$(CXX) $(CXXFLAGS) -o $(labels) $(labels_O)

$(labels_O): read_dataset_labels.cpp
	$(CXX) $(CXXFLAGS) -c read_dataset_labels.cpp

$(mnist): $(mnist_O)
	$(CXX) $(CXXFLAGS) -o $(mnist) $(mnist_O)

$(mnist_O): mnist.cpp
	$(CXX) $(CXXFLAGS) -c mnist.cpp

#TODO: write build for new .cpp files here