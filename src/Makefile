CXX = g++
CXXFLAGS = -Wall -std=c++20
read = read_dataset_images
read_O = read_dataset_images.o

.PHONY: all clean


all: $(read)

#TODO: add all new executables and new .o objects
clean:
	rm -f $(read) $(read_O)						

$(read): $(read_O)
	$(CXX) $(CXXFLAGS) -o $(read) $(read_O)

$(read_O): read_dataset_images.cpp tensor.hpp
	$(CXX) $(CXXFLAGS) -c read_dataset_images.cpp

#TODO: write build for new .cpp files here