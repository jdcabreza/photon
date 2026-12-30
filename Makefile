CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -g

render: build/photon
	./build/photon

test: build/photon
	echo "tested!"

# This needs to be run from the root directory
build: build/photon
	echo "built!"

clean:
	rm -rf build/*

build/photon: Makefile src/main.cpp | build/ images/
	$(CXX) $(CXXFLAGS) -o build/photon src/main.cpp

build/:
	mkdir build/

images/:
	mkdir images/

.PHONY: render build clean test
