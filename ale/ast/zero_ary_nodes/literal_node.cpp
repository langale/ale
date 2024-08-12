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

// C++ includes
#include <string>

// ale includes
#include <ale/detail/any_output.hpp>

#include <ale/ast/zero_ary_nodes/literal_node.hpp>
#include <ale/logger.hpp>

namespace ale {
namespace AST {
namespace nodes {

/* OTHERS */

void literal_node::print_code(stream& os, const std::string& tab)
const noexcept
{
	using detail::operator<<;
	os << tab << m_value;
}

void literal_node::print_tree_id(stream& os) const noexcept {
	using detail::operator<<;

	os << "(terminal node)\\nvalue:";
	os << " literal: " << m_value;
}

} // -- nodes
} // -- AST
} // -- namespace
