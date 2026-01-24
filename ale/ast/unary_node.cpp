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

#include <ale/ast/unary_node.hpp>

// C++ includes
#include <string>

// ale includes
#include <ale/logger.hpp>

namespace ale {
namespace ast {

void unary_node::clear() noexcept
{
	if (m_child != nullptr) {
		m_child->clear();
	}
}

/* OTHERS */

void unary_node::print_tree(stream& os, const std::string& tab) const noexcept
{
	os << tab << '\'';
	print_tree_id(os);
	os << " " << (m_child != nullptr ? "x" : "-") << "'\n";

	if (m_child != nullptr) {
		m_child->print_tree(os, tab + " ");
	}
}

} // namespace ast
} // namespace ale
