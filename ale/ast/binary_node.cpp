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

#include <ale/ast/binary_node.hpp>

// C++ includes
#include <string>

// ale includes
#include <ale/logger.hpp>

namespace ale {
namespace AST {
namespace nodes {

/* MODIFIERS */

void binary_node::clear() noexcept {
	m_left->clear();
	m_right->clear();
}

void binary_node::set_left_child(std::unique_ptr<node> v) noexcept {
	m_left = std::move(v);
}
void binary_node::set_right_child(std::unique_ptr<node> v) noexcept {
	m_right = std::move(v);
}

/* OTHERS */

void binary_node::print_code(stream& os, const std::string& tab)
const noexcept
{
	auto output_node = [&](const std::unique_ptr<node>& v) {
		if (not v->is_terminal_node()) {
			os << '(';
			v->print_code(os);
			os << ')';
		}
		else {
			v->print_code(os);
		}
	};

	os << tab;
	output_node(m_left);
	os << ' ' << get_operation_string() << ' ';
	output_node(m_right);
}

void binary_node::print_tree(stream& os, const std::string& tab)
const noexcept
{
	os << tab << "'binary node\\n";
	print_tree_id(os);
	os << '\'';
	os << '\n';

	const std::string new_tab = tab + " ";
	m_left->print_tree(os, new_tab);
	m_right->print_tree(os, new_tab);
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
