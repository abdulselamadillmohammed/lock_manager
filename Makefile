CXX = /opt/homebrew/bin/g++-16
FLAGS = -std=c++20 -fmodules-ts -Wall -g -O2

main: main.cc table.o lockManager.o lockManager-impl.o benchmark.o benchmark-impl.o
	$(CXX) $(FLAGS) $^ -o main

table.o: table.cc table-impl.tpp
	$(CXX) $(FLAGS) -c table.cc

lockManager.o: lockManager.cc
	$(CXX) $(FLAGS) -c lockManager.cc

lockManager-impl.o: lockManager-impl.cc lockManager.o
	$(CXX) $(FLAGS) -c lockManager-impl.cc

benchmark.o: benchmark.cc lockManager.o
	$(CXX) $(FLAGS) -c benchmark.cc

benchmark-impl.o: benchmark-impl.cc benchmark.o
	$(CXX) $(FLAGS) -c benchmark-impl.cc

run: main
	./main

clean:
	rm -f *.o main