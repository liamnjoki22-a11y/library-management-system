CXX = g++
CC = gcc
CXXFLAGS = -Wall -Wextra -std=c++17 -Isrc/headers
CFLAGS = -Wall -Wextra -std=c11 -Isrc/headers
CPP_SOURCES = src/cpp/main.cpp src/cpp/Library.cpp src/cpp/Book.cpp src/cpp/Student.cpp
C_SOURCES = src/c/string_utils.c
OBJECTS = $(CPP_SOURCES:.cpp=.o) $(C_SOURCES:.c=.o)

all: CampusLibrarySystem

CampusLibrarySystem: $(OBJECTS)
	$(CXX) $(OBJECTS) -o CampusLibrarySystem

src/cpp/%.o: src/cpp/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

src/c/%.o: src/c/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) CampusLibrarySystem CampusLibrarySystem.exe

.PHONY: all clean
