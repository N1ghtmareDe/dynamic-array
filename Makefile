CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

main: src/main.cpp src/DynamicArray.cpp include/DynamicArray.h
	$(CXX) $(CXXFLAGS) src/*.cpp -o main

run: main
	./main

asan: src/main.cpp src/DynamicArray.cpp include/DynamicArray.h
	$(CXX) $(CXXFLAGS) -fsanitize=address -g src/*.cpp -o main_asan
	./main_asan

clean:
	rm -f main main_asan

.PHONY: run asan clean
