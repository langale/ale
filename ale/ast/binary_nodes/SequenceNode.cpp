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

#include <vector>
#include <string>

#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>

namespace ale {
namespace ast {

std::string SequenceNode::make_variable_name(
	const std::vector<int64_t>& indices
) const noexcept
{
#if defined DEBUG
	assert(m_left->get_node_type() == ast::node_type_e::Subscripted_Variable);
#endif

	std::string var_name = dynamic_cast<SubscriptedVariableNode *>(m_left.get())
							   ->get_variable_name();
	for (const int64_t v : indices) {
		var_name += "_" + std::to_string(v);
	}
	return var_name;
}

} // namespace ast
} // namespace ale
