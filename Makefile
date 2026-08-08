CC = clang++

all: m_complier

m_complier: main.cpp tokenization.hpp srcc.hy
	$(CC) main.cpp -o act
	./act

make r:
	echo$?
