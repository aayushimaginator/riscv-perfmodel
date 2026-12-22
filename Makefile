CXX=g++
CXXFLAGS=-O2 -Wall -Wextra -std=c++17
perfmodel: src/main.cpp src/trace.h
	$(CXX) $(CXXFLAGS) -o perfmodel src/main.cpp
test: perfmodel
	./perfmodel traces/sample.csv | grep "nt=2 t=1 btfn=1"
clean:
	rm -f perfmodel
