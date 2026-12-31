# On Windows (MinGW) this uses the GLFW files in this repository. Everywhere else it uses
# the installed GLFW, e.g. from "apt install libglfw3-dev"
CXXFLAGS ?= -O2 -Wall -Wextra

ifeq ($(OS),Windows_NT)
GLFW_INCLUDE = -I"GLFW/include"
LDLIBS = -L"GLFW/lib" -l:libglfw3dll.a -l:libglfw3.a -lopengl32 -lglfw3
else ifeq ($(shell uname -s),Darwin)
GLFW_INCLUDE = $(shell pkg-config --cflags glfw3) -DGL_SILENCE_DEPRECATION
LDLIBS = $(shell pkg-config --libs glfw3) -framework OpenGL
else
LDLIBS = -lglfw -lGL
endif

# The test to run, e.g. "make DEMO=circle"
DEMO ?=

.PHONY: all compile link execute test format lint

all: compile link execute

compile:
	$(CXX) -std=c++20 $(CXXFLAGS) $(GLFW_INCLUDE) -I"src" -c src/main.cpp -o build/main.o

link:
	$(CXX) build/main.o -o build/main $(LDLIBS)

execute:
	./build/main $(DEMO)

test:
	$(CXX) -std=c++20 $(CXXFLAGS) $(GLFW_INCLUDE) -I"src" tests/test.cpp -o build/test $(LDLIBS)
	./build/test

# Every file that belongs to this project
FILES = $(shell git ls-files --cached --others --exclude-standard "src/*.h" "src/*.hpp" "src/*.cpp" "tests/*.cpp")

# Format everything, with the style in .clang-format
format:
	clang-format -i $(FILES)

# Check the format, and look for missing curly brackets and common mistakes
lint:
	clang-format --dry-run -Werror $(FILES)
	clang-tidy --quiet src/main.cpp tests/test.cpp -- -std=c++20 $(GLFW_INCLUDE) -I"src"
