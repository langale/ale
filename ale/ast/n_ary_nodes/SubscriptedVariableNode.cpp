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

#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>

#include <ostream>
#include <ranges>

#include <ale/ast/utils/node_type_to_string.hpp>

namespace ale {
namespace ast {

void SubscriptedVariableNode::print_tree_xml(
	std::ostream& os, const std::string& tab
) const
{
	os << tab << "<node m_type=\"" << get_node_type() << "\" m_variable_name=\""
	   << m_variable_name << "\" m_indices_order=\"";
	if (m_indices_order.size() > 0) {
		os << m_indices_order.at(0);
		for (const size_t idx : m_indices_order | std::views::drop(1)) {
			os << ',' << idx;
		}
	}
	os << "\">\n";

	const std::string new_tab = tab + "    ";
	for (const auto& child : m_children) {
		child->print_tree_xml(os, new_tab);
	}
	os << tab << "</node>\n";
}

[[nodiscard]] std::unique_ptr<Node> SubscriptedVariableNode::clone() const
{
	auto variable = std::make_unique<SubscriptedVariableNode>();
	for (const auto& child : m_children) {
		variable->push_node(child->clone(), false);
	}
	variable->m_variable_name = get_variable_name();
	variable->m_indices_order = get_indices_order();
	return variable;
}

} // namespace ast
} // namespace ale
