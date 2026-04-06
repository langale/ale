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

#include <ale/ast/binary_nodes/SequenceNode.hpp>

#include <ostream>
#include <memory>
#include <string>

#include <ale/ast/utils/node_type_to_string.hpp>

namespace ale {
namespace ast {

/* OTHERS */

void SequenceNode::print_tree_xml(
	std::ostream& os, const std::string& tab
) const
{
	os << tab << "<node type=\"" << get_node_type() << "\" m_operator=\"";
	if (m_operator) {
		os << *m_operator;
	}
	else {
		os << "??";
	}
	os << "\" m_depth=\"" << m_depth << "\">\n";

	const std::string new_tab = tab + "    ";
	if (m_left != nullptr) {
		m_left->print_tree_xml(os, new_tab);
	}
	if (m_right != nullptr) {
		m_right->print_tree_xml(os, new_tab);
	}

	os << tab << "</node>\n";
}

std::unique_ptr<Node> SequenceNode::clone() const
{
	auto seq = std::make_unique<SequenceNode>();
	seq->set_left_child(get_left_child()->clone());
	seq->set_right_child(get_right_child()->clone());
	seq->m_operator = m_operator;
	seq->m_depth = m_depth;
	return seq;
}

} // namespace ast
} // namespace ale
