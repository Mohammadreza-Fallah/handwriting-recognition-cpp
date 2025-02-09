CXX = g++
CXXFLAGS = -Wall -std=c++20
read = read_dataset_images
read_O = read_dataset_images.o
labels = read_dataset_labels
labels_O = read_dataset_labels.o

.PHONY: all clean


all: $(read) $(labels)

#TODO: add all new executables and new .o objects
clean:
	rm -f $(read) $(read_O) $(labels) $(labels_O)

$(read): $(read_O)
	$(CXX) $(CXXFLAGS) -o $(read) $(read_O)

$(read_O): read_dataset_images.cpp
	$(CXX) $(CXXFLAGS) -c read_dataset_images.cpp

$(labels): $(labels_O)
	$(CXX) $(CXXFLAGS) -o $(labels) $(labels_O)

$(labels_O): read_dataset_labels.cpp
	$(CXX) $(CXXFLAGS) -c read_dataset_labels.cpp

#TODO: write build for new .cpp files here