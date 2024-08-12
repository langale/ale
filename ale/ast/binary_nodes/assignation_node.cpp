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

#include <ale/ast/binary_nodes/assignation_node.hpp>

// C++ includes
#if defined DEBUG
#include <cassert>
#endif

// ale includes
#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>
#include <ale/logger.hpp>

#include <ale/ast/zero_ary_nodes/variable_node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/* OTHERS */

std::optional<std::any> assignation_node::evaluate() const noexcept {
#if defined DEBUG
	assert(m_left);
	assert(m_right);
#endif

	if (m_left->get_node_type() != node_type::Variable) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Left handside of assignation is not a variable name.\n";
		return {};
	}

	variable_node *left_var = dynamic_cast<variable_node *>(m_left.get());
	const std::string var_name = left_var->get_name();

	// when the current scope is a local scope, we need to look for 'var_name'
	// in both the global scope and the current scope (and all of its subscopes).

	std::optional<memory::variable_value> var = m_memory->get_variable(var_name);
	if (not var.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error()
			<< "    Trying to set a value to an undeclared variable '"
			<< var_name << "'.\n";
		return {};
	}

	if (var->is_constant) {
		error() << ERROR_LOCATION << '\n';
		error()
			<< "    Trying to assign a value to constant variable '"
			<< var_name << "'.\n";
		return {};
	}

	std::optional<std::any> value = m_right->evaluate();
	if (not value.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Evaluation of node failed.\n";
		return {};
	}

	std::optional<std::any> copy = value;
	m_memory->get_current_scope().set_variable_value(var_name, std::move(*value));

	return copy;
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
