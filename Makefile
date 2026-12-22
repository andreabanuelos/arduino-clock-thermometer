# Runs the sketch on your computer (fake LCD, buttons and clock) and checks every screen.
CXX      := c++
CXXFLAGS := -std=c++17 -Wall -Wextra -Itest

test: build/simulation
	./build/simulation

build/simulation: test/simulation.cpp test/LiquidCrystal.h erloju_tenp/erloju_tenp.ino
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ test/simulation.cpp

clean:
	rm -rf build

re: clean test

.PHONY: test clean re
