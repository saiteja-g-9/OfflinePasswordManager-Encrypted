# Makefile for Offline Password Manager
CXX = g++
CXXFLAGS = -std=c++17 -O2

all: PasswordManager

PasswordManager: PasswordManager.cpp
	$(CXX) $(CXXFLAGS) -o PasswordManager PasswordManager.cpp

clean:
	rm -f PasswordManager
make         # compiles PasswordManager
./PasswordManager   # runs the program
make clean   # deletes the executable
