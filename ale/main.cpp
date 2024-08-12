// C++ includes
#include <iostream>
#include <fstream>

// ale includes
#include <ale/program.hpp>
#include <ale/ast/n_ary_node.hpp>
#include <ale/ast/n_ary_nodes/arithmetic_addition_node.hpp>
#include <ale/ast/n_ary_nodes/arithmetic_division_node.hpp>
#include <ale/ast/n_ary_nodes/arithmetic_multiplication_node.hpp>
#include <ale/ast/n_ary_nodes/arithmetic_subtraction_node.hpp>
#include <ale/ast/zero_ary_node.hpp>
#include <ale/ast/unary_node.hpp>
#include <ale/ast/unary_nodes/negation_node.hpp>
#include <ale/detail/output_any.hpp>

#include <ale/lexer/lexer.hpp>
#include <ale/lexer/token_vector.hpp>
#include <ale/parser/parser.hpp>

int main(int argc, char *argv[]) {
	if (argc == 1) {
		std::cout << "./ale filename\n";
		return 0;
	}

	std::optional<ale::lexer::token_vector> f =
		ale::lexer::read_file(argv[1]);

	if (f.has_value()) {
		std::cout << "File contents: '" << f->get_all_chars() << "'\n";
		ale::lexer::tokenize(*f);

		/*
		for (const auto& [token, type] : res) {
			std::cout << token << '\n';
		}
		*/

		std::cout << "Parsing program...\n";
		ale::program p = ale::parser::parse_program(*f);

		std::cout << "---------------\n";
		std::cout << "Program's code:\n";
		p.print_code(std::cout);

		std::ofstream fout("proves.txt");
		p.print_tree(fout);

		std::cout << "---------------\n";
		std::cout << "Program's evaluation:\n";
		p.run_program();

		p.clear();
	}
	else {
		std::cout << "File could not be opened.\n";
	}
}
