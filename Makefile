# =============================================================================
# MiniWarzone — Makefile
# Builds every .cpp file in every L*_* directory plus main.cpp into ./miniwz
# =============================================================================

# Compiler & flags
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g

# Find all .cpp files recursively (one per lecture + main.cpp)
SRCS := $(shell find . -name '*.cpp')
OBJS := $(SRCS:.cpp=.o)

# Output binary
TARGET := miniwz

# --- Default: build the binary -----------------------------------------------
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Generic rule: each .o is built from its matching .cpp.
# The -I flag adds each lecture directory to the include path so we can
# write `#include "Templates.h"` instead of `#include "L11_templates/Templates.h"`
# inside files within the same lecture folder.
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I. -c $< -o $@

# --- Convenience targets -----------------------------------------------------
run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) demo.txt

.PHONY: all run clean
