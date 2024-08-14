/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/lluisalemanypuig/alelang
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
 *     https://github.com/lluisalemanypuig
 *
 ********************************************************************/

#include <ale/ast/ternary_node.hpp>

// C++ includes
#include <string>

// ale includes
#include <ale/logger.hpp>

namespace ale {
namespace AST {
namespace nodes {

/* MODIFIERS */

void ternary_node::clear() noexcept {
	if (m_first != nullptr) { m_first->clear(); }
	if (m_second != nullptr) { m_second->clear(); }
	if (m_third != nullptr) { m_third->clear(); }
}

void ternary_node::set_first_child(std::unique_ptr<node> v) noexcept {
	m_first = std::move(v);
}
void ternary_node::set_second_child(std::unique_ptr<node> v) noexcept {
	m_second = std::move(v);
}
void ternary_node::set_third_child(std::unique_ptr<node> v) noexcept {
	m_third = std::move(v);
}

/* OTHERS */

void ternary_node::print_tree(stream& os, const std::string& tab)
const noexcept
{
	os << tab << "'ternary node\\n";
	print_tree_id(os);
	os << " "
	   << (m_first != nullptr ? "x" : "-")
	   << (m_second != nullptr ? "y" : "-")
	   << (m_third != nullptr ? "z" : "-")
	   << "'\n";

	const std::string new_tab = tab + " ";
	if (m_first != nullptr) {
		m_first->print_tree(os, new_tab);
	}
	if (m_second != nullptr) {
		m_second->print_tree(os, new_tab);
	}
	if (m_third != nullptr) {
		m_third->print_tree(os, new_tab);
	}
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
