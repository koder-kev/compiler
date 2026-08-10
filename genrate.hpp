#pragma once
#include "Parser.hpp"
#include <fstream>
#include <ios>
#include <sstream>

class genrate {
	public:
		inline genrate(Exit& e)
		:genrate_box(std::move(e)) {}

		inline void genrate_to_asm(){
			std::stringstream book ;
			std::fstream o_asm;
			o_asm.open("out.asm",std::ios::out);
			book << "global _start \n_start:"<<"\n";
			book << "	mov rax, 60\n";
			book << "	mov rdi, "<<genrate_box.Exit_expre.int_lit.value.value()<< "\n";
			book << "	syscall"<<"\n";
			o_asm << book.str();
			o_asm.close();

		};
	private:
		Exit genrate_box;
};
