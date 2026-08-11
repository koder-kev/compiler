#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <optional>
#include <vector>
#include "Parser.hpp"
#include "genrate.hpp"
#include "tokenization.hpp"




int main()
{

	std :: string contents;
	{
		std::stringstream contents_stream;
		std::fstream input("srcc.hy");
		contents_stream << input.rdbuf();
		contents = contents_stream.str();

	}



	Tokenizer tokenizer (std::move(contents));
	std::vector<Token> tokens = tokenizer.Tokenize();

	Parser parse(tokens);
	Node_prog program = parse.parsing();

	genrate genrator_m (program);
	genrator_m.genrate_to_asm();









	system("nasm -f elf64 out.asm");
	system("ld -o out out.o");







	return 0;
}
