#ifndef tokenization
#define tokenization
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>
#include <optional>
#include <vector>

enum class Tokentype {
	exit,
	Return,
	space,
	int_lit,
	semicolon,
	iden_,
	l_paren,
	r_paren,
	let,
	equals,
};

struct Token{
	Tokentype name ;
	int line;
	std::optional<std::string> value ;

};

class Tokenizer {
	public:
		inline Tokenizer (const std::string& src)
		:m_src(std::move(src)){}

		std::vector<Token> Tokenize()
		{
			std::vector<Token> Tokens ;
			std::string buff ;

			while (peek().has_value()) {
				if (std::isalpha(peek().value())) {
					buff.push_back(consume());
					while(peek().has_value() && std::isalnum(peek().value())){
						buff.push_back(consume());
					}

					if(buff == "exit"){
						Tokens.push_back({Tokentype::exit});
						buff.clear();
					}

					else if (buff == "Return") {
						Tokens.push_back({Tokentype::Return});
						buff.clear();

					}

					else if (buff == "let"){
						Tokens.push_back({Tokentype::let});
						buff.clear();
					}
					else {
						Tokens.push_back({.name = Tokentype::iden_ ,.line=1,.value=buff});

							buff.clear();
					}

				}
				else if (std::isdigit(peek().value())) {
					buff.push_back(consume());
					while (peek().has_value() && std::isdigit(peek().value())) {
						buff.push_back(consume());
					}
					Tokens.push_back({Tokentype::int_lit ,1,buff});
					buff.clear();


				}
				else if (peek().value() == '=') {
					Tokens.push_back({Tokentype::equals});
					consume();
				}


				else if(peek().value() == '('){
					Tokens.push_back({Tokentype::l_paren});
					consume();
				}
				else if (peek().value() == ')') {
					Tokens.push_back({Tokentype ::r_paren});
					consume();
				}

				else if (peek().value() ==';')
				{
					Tokens.push_back({Tokentype::semicolon});
					consume();

				}

				else if( std::isspace(peek().value())){
					consume();
				}

				else {
					std::cout << "some shit gone out " << std::endl;
					std::exit(EXIT_FAILURE);
				}

			}

			 if (Tokens.empty()){
			 	std::cout << "the file is empty "<<std::endl;
			 	std::exit(EXIT_FAILURE);
			}

			return Tokens ;
		}


	private:
	inline std::optional<char> peek(int offset = 1)
	{

		if(m_index + offset > m_src.length()-1)
		{
			return {};
		}
		else {
			return m_src.at(m_index+offset);
		}
	}

	char consume()
	{
		return m_src.at(++m_index);
	}
	const std::string m_src;
	int m_index = -1;
};

#endif
