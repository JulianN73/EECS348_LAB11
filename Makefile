CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

all: lab11

lab11: Lab11.cpp
	$(CXX) $(CXXFLAGS) Lab11.cpp -o lab11

clean:
	rm -f lab11
