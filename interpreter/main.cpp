/*********************************************************************
 *
 * ALE interpreter -- a command line utility to run programs written in ALE
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of an interpreter for ALE.
 * The full code is available at:
 *
 *      https://github.com/LAL-project/linear-arrangement-library.git
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * Contact:
 *
 *     Lluís Alemany Puig
 *     lluis.alemany.puig@gmail.com
 *     https://github.com/lluisalemanypuig/alelang
 *
 ********************************************************************/

// C++ includes
#include <iostream>

// ale includes
#include <ale/program.hpp>
#include <ale/lexer/lexer.hpp>
#include <ale/parser/parser.hpp>

int main(int argc, char *argv[]) {
	if (argc == 1) {
		std::cout << "./ale filename\n";
		return 0;
	}

	std::optional<ale::lexer::token_vector> f =
		ale::lexer::read_file(argv[1]);

	if (not f.has_value()) {
		std::cerr << "File could not be opened.\n";
		return 1;
	}

	std::cout << "File contents: '" << f->get_all_chars() << "'\n";
	const bool res = ale::lexer::tokenize(*f);
	if (not res) {
		std::cerr << "Tokenization failed.\n";
		return 1;
	}

	/*
	for (const auto& [token, type] : res) {
		std::cout << token << '\n';
	}
	*/

	std::cout << "Parsing program...\n";
	ale::program p = ale::parser::parse_program(*f);

	std::cout << "---------------\n";
	std::cout << "Program's code:\n";
	p.print_code(ale::output());

	p.print_tree(ale::output());

	std::cout << "---------------\n";
	std::cout << "Program's evaluation:\n";
	p.run_program(ale::output());

	p.clear();
}
