#pragma once

#include "tokenization.hpp"
#include <cstdlib>
#include <iostream>
#include <optional>
#include <variant>
#include <vector>
struct Node_int_lit{
	Token int_lit;
};
struct Node_iden{
	Token iden_;
};
struct Node_expre{
	std::variant<Node_int_lit,Node_iden> expre;
};

struct Node_exit{
	Node_expre e_expre;
};
struct Node_stat_let{
	Token iden_ ;
	Node_expre create_expre ;
};
struct Node_stat{
	std::variant<Node_exit,Node_stat_let> stat;

};
struct Node_prog{
	std::vector<Node_stat> stats;
};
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

	inline std::optional<Node_expre> expre_parse(){
		if(peak().has_value() && peak().value().name == Tokentype::int_lit){
			return Node_expre {.expre = Node_int_lit{.int_lit = consume()}};
			}

		else if (peak().has_value() && peak().value().name == Tokentype::iden_) {
			return  Node_expre{.expre = Node_iden{.iden_ = consume()}};
		}
		else {
			std::cout <<"invalid token" <<std::endl;
			return {};
		}

	}

	inline Node_prog parsing(){

		std::vector<Node_stat> stats;


		while (peak().has_value()) {
			if( peak().value().name == Tokentype::exit  ){
				consume();
				if(peak().has_value() && peak().value().name == Tokentype::l_paren){
					consume();
				}
				else {
					std::cout << "invalid expression : enter the l_parathesis"<< std::endl;
					exit(EXIT_FAILURE);
				}
				if(auto node_expr = expre_parse()){

					stats.push_back({Node_exit{.e_expre = node_expr.value()}});
				}
				else {
					exit(EXIT_FAILURE);
				}

				if (peak().has_value() && peak().value().name == Tokentype::r_paren){
					consume();

				}
				else {
					std::cout << "invalid expression : enter the r_parathesis"<< std::endl;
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
			else if (peak().value().name == Tokentype::let) {
				Node_stat_let stat_let;
				consume();
				if (peak().has_value() && peak().value().name == Tokentype::iden_ && peak(1).has_value()&& peak(1).value().name == Tokentype::equals){

					stat_let = Node_stat_let{.iden_ = consume()};
					consume();
					if(auto node_let_expre = expre_parse()){

						stat_let.create_expre = node_let_expre.value();
					}
				}
				if (peak().has_value() && peak().value().name == Tokentype::semicolon) {
					consume();
				}
				else {
					std::cout << "add semicolen" << std::endl;
					exit(EXIT_FAILURE);
				}
				stats.push_back(Node_stat{.stat = stat_let});
			}
			else {
				std::cout << "something went wrong " << std::endl ;
				exit(EXIT_FAILURE);
			}
		}

		return {.stats = stats};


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
