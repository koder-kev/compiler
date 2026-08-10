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
	Exit exit__ = parse.parsing();

	genrate genrator (exit__);
	genrator.genrate_to_asm();







	system("nasm -f elf64 out.asm");
	system("ld -o out out.o");







	return 0;
}
