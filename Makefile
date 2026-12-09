# IMS projekt T9
#   make             preklad
#   make run         zakladni scenar
#   make experimenty vsechny experimenty (cca 15 min)
#   make grafy       grafy z vysledku (python3 + matplotlib)

CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall
LDLIBS = -lsimlib -lm

SRC = $(wildcard src/*.cc)
OBJ = $(SRC:.cc=.o)

gasmodel: $(OBJ)
	$(CXX) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)

src/%.o: src/%.cc src/*.h
	$(CXX) $(CXXFLAGS) -c -o $@ $<

run: gasmodel
	./gasmodel

experimenty: gasmodel
	sh experiments/run_all.sh

grafy:
	python3 experiments/grafy.py

clean:
	rm -rf gasmodel src/*.o out
