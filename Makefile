CC = clang++
CXXFLAGS = -std=c++20

all: m_complier

m_complier: main.cpp tokenization.hpp srcc.hy Parser.hpp genrate.hpp
	$(CC) $(CXXFLAGS) main.cpp -o act
	./act

make r:
	echo$?

d :
	$(CC) $(CXXFLAGS) -g -O0 main.cpp -o act
