CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Sous Windows l'executable s'appelle teeshirt.exe, sous Linux ou macOS teeshirt
ifeq ($(OS),Windows_NT)
    EXE = teeshirt.exe
else
    EXE = teeshirt
endif

SRC = $(wildcard src/*.cpp src/strategies/*.cpp)
OBJ = $(SRC:src/%.cpp=build/%.o)
HDR = $(wildcard src/*.hpp src/strategies/*.hpp)

$(EXE): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: src/%.cpp $(HDR)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build teeshirt teeshirt.exe

.PHONY: clean
