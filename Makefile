# Makefile for Stock Buy-Sell Analyzer
# Usage: make        -> build
#        make run    -> build and run
#        make clean  -> remove binary

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET   = stock_analyzer
SOURCES  = main.cpp greedy.cpp dp.cpp

all: $(TARGET)

$(TARGET): $(SOURCES) greedy.h dp.h
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)
	@echo "Build successful! Run with: ./$(TARGET)"

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
