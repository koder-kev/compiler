#pragma once

#include "tokenization.hpp"
#include <cstdlib>
#include <optional>
#include <vector>
struct Expre{
	Token int_lit ;
};
struct Exit {

	Expre Exit_expre ;
};
class Parser{
	public:
	Parser(std::vector<Token>& t)
	:token_vector(std::move(t)) {};

	inline std::optional<Expre> expre_parse(){
		if(peak().has_value() && peak().value().name == Tokentype::int_lit){
			return Expre {.int_lit = consume()};
			}
		else {
			std::cout <<"invalid token" <<std::endl;
			return {};
		}

	}

	inline Exit parsing(){
		Exit exit_node ;
		while (peak().has_value()) {
			if( peak()->name == Tokentype::exit){
				consume();
				if(auto node_expr = expre_parse()){

					exit_node = Exit{.Exit_expre = node_expr.value()};
				}
				else {
					exit(EXIT_FAILURE);
				}

				if(peak().has_value() && peak().value().name == Tokentype::semicolon){
					consume();

				}
				else {
					std::cout << "add semicolon " << std::endl;
					exit(EXIT_FAILURE);
				}
			}
		}

		return exit_node;


		exit(EXIT_SUCCESS);

	}


	private:
		inline std::optional<Token> peak(int offset = 0 ){
			if(m_index + offset >= token_vector.size()){
				return {};
			}

			return token_vector.at(m_index + offset );
		}

		inline Token consume(){
			return token_vector.at(m_index++);
		}

		std::vector<Token> token_vector;
		size_t m_index = 0 ;
};
