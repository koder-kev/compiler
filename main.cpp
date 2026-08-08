#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <optional>
#include <vector>
#include "tokenization.hpp"

std::string tokens_to_asm(const std::vector<Token>& tokens){
	std::stringstream output ;




	output << "global _start \n_start:"<<"\n";
	output << "	mov rax, 60\n";
	output << "	mov rdi, "<<tokens[1].value.value()<< "\n";
	output << "	syscall"<<"\n";

	return output.str();
}

void write_to_file(const std::vector<Token>& t){
	std::fstream write;
	write.open("out.asm",std::ios::out);
	write << tokens_to_asm(t);
	write.close();
}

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



write_to_file(tokens);



	system("nasm -f elf64 out.asm");
	system("ld -o out out.o");







	return 0;
}
