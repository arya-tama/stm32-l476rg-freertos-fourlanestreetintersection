# Host-side tests for the intersection logic. Runs on a PC, not on the board:
#   make -C Tests
# Needs make and a C++ compiler (g++), e.g. from MSYS2 on Windows.
# CubeIDE only builds Core, Drivers and Middlewares, so this folder is ignored there.

CXX ?= g++
CXXFLAGS = -std=gnu++14 -Wall -Wextra -Werror -Istubs -I../Core/Inc
SOURCES = intersection_test.cpp ../Core/Src/intersection.cpp ../Core/Src/traffic_light.cpp \
          ../Core/Src/seven_segment.cpp

run: intersection_test
	./intersection_test

intersection_test: $(SOURCES) $(wildcard stubs/*.h) $(wildcard ../Core/Inc/*.hpp)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

clean:
	rm -f intersection_test intersection_test.exe

.PHONY: run clean
