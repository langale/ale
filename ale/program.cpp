/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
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

// ale includes
#include <ale/detail/any_output.hpp>
#include <ale/logger.hpp>
#include <ale/program.hpp>

namespace ale {

program::program() noexcept {
	m_memory = std::make_shared<memory::memory>();
	m_memory->initialize();
}

/* MODIFIERS */

void program::clear() noexcept {
	for (std::unique_ptr<AST::nodes::node>& i : m_instructions) {
		i->clear();
	}
	m_instructions.clear();
}

void program::push_node(std::unique_ptr<AST::nodes::node> n) noexcept {
	m_instructions.push_back(std::move(n));
}

void program::run_program(stream& os) noexcept {
	using detail::operator<<;

	for (std::unique_ptr<AST::nodes::node>& i : m_instructions) {
		const std::optional<std::any> r = i->evaluate();

		// the evaluation of this node failed and there is no reason to
		// continue the execution of the program.
		if (not r.has_value()) { break; }
		// (*r) is an object of type 'std::any'
		if ((*r).has_value()) {
			os << *r << '\n';
		}
	}
}

/* OTHERS */

void program::print_code(stream& os) const noexcept {
	for (const std::unique_ptr<AST::nodes::node>& i : m_instructions) {
		i->print_code(os, "");
		os << '\n';
	}
}

void program::print_tree(stream& os) const noexcept {
	os << "= [fixedsize=false shape=none]\n";
	os << "'PROGRAM'\n";
	for (const std::unique_ptr<AST::nodes::node>& i : m_instructions) {
		i->print_tree(os, " ");
	}
}

} // -- namespace ale
