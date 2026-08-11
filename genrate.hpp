#pragma once
#include "Parser.hpp"
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <variant>

class genrate {
	public:
		inline genrate(const Node_prog& e)
		:m_gen_root(std::move(e)) {}




		void gen_expre(Node_expre& c_expre){
			struct visitor_expre{
				genrate* str_gen_erpre ;
				visitor_expre(genrate* gen)
				:str_gen_erpre(gen) {};

				void operator()(const Node_int_lit& int_lit_operation){

					str_gen_erpre->m_output << "	mov rax, " << int_lit_operation.int_lit.value.value() << "\n";
					str_gen_erpre->push("rax");
				}

				void operator()(const Node_iden& iden_operation){
					if(!str_gen_erpre->m_vars.contains(iden_operation.iden_.value.value())){
						std::cerr <<"the variable is not define : " << iden_operation.iden_.value.value()<<std::endl;
						exit(EXIT_FAILURE);
					}

					const auto var = (str_gen_erpre->m_vars.at(iden_operation.iden_.value.value()));
					std::stringstream offset ;
					offset << "QWORD "<<"[ rsp + " <<(( str_gen_erpre->m_stack_size - var.var_location-1)*8) << "]";
					str_gen_erpre->push(offset.str());
				}
			};
			visitor_expre e_vistor(this);
			std::visit(e_vistor, c_expre.expre);
		}

		void gen_stats(const Node_stat& c_stat){
			struct visitor_stat{
				genrate* str_gen_stat ;
				visitor_stat(genrate* gen)
				:str_gen_stat(gen) {};

				void operator()(Node_exit exit_operation){
					str_gen_stat->gen_expre(exit_operation.e_expre);
					str_gen_stat->m_output << "	mov rax, 60\n";
					str_gen_stat->pop("rdi");
					str_gen_stat->m_output << "	syscall"<<"\n";
				};
				void operator()(Node_stat_let let_operation){

					str_gen_stat->m_vars.insert({let_operation.iden_.value.value(),var{.var_location = str_gen_stat->m_stack_size}});
					str_gen_stat->gen_expre(let_operation.create_expre);
				}
			};

			visitor_stat s_visitor(this);
			std::visit(s_visitor, c_stat.stat);

		}

		void gen_prog(){
			for( const Node_stat s : m_gen_root.stats){
				gen_stats(s);
			}

		}

		inline void genrate_to_asm(){

			std::fstream o_asm;
			o_asm.open("out.asm",std::ios::out);

			m_output << "global _start \n_start:"<<"\n";
			gen_prog();

			m_output << "	mov rax, 60\n";
			m_output << "	mov rdi, 0\n";
			m_output << "	syscall"<<"\n";
			o_asm << m_output.str();
			o_asm.close();

		};
	private:
		void push(const std::string reg){
			m_output<< "	push "<< reg << std::endl;
			m_stack_size++;
		}

		void pop(const std::string reg){

			m_output << "	pop "<< reg << std::endl;
			m_stack_size--;
		}

		struct var{
			size_t var_location ;
		};
		std::unordered_map<std::string, var> m_vars {};
		 const Node_prog m_gen_root;
		std::stringstream m_output ;
		size_t m_stack_size = 0;
};
