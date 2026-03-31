/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 - 2026 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/langale/ale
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

#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>

#include <ostream>

#include <ale/ast/utils/node_type_to_string.hpp>

namespace ale {
namespace ast {

void LiteralUnsignedIntegerNode::print_tree_xml(
	std::ostream& os, const std::string& tab
) const
{
	std::string num_bits_str;
	if (m_num_bits == bits_e::b0) {
		num_bits_str = "0";
	}
	else if (m_num_bits == bits_e::b8) {
		num_bits_str = "8";
	}
	else if (m_num_bits == bits_e::b16) {
		num_bits_str = "16";
	}
	else if (m_num_bits == bits_e::b32) {
		num_bits_str = "32";
	}
	else if (m_num_bits == bits_e::b64) {
		num_bits_str = "64";
	}

	os << tab << "<node type=\"" << this->get_node_type() << "\" m_value=\""
	   << this->m_value << "\" m_bits=\"" << num_bits_str << "\"></node>\n";
}

} // namespace ast
} // namespace ale
