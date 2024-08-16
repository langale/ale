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

#include <ale/ast/binary_nodes/declaration_node.hpp>

// C++ includes
#if defined DEBUG
#include <cassert>
#endif
#include <string>
#include <vector>

// ale includes
#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>
#include <ale/logger.hpp>

#include <ale/ast/n_ary_nodes/comma_separated_group_node.hpp>
#include <ale/ast/zero_ary_nodes/variable_node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/* OTHERS */

std::optional<std::any> declaration_node::evaluate() const noexcept {
#if defined DEBUG
	assert(m_left != nullptr);
#endif

	if (m_left->get_node_type() == node_type::variable) {
		std::string var_name = dynamic_cast<variable_node *>(m_left.get())->get_name();

		if (m_memory->variable_exists_shallow(var_name)) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Redeclaration of variable '" << var_name << "'.\n";
			return {};
		}

		// This is a 'declare' node.
		if (m_right == nullptr) {
			m_memory->declare_variable(std::move(var_name), {});
			return {{}};
		}

		std::optional<std::any> value = m_right->evaluate();
		if (not value.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of node failed.\n";
			return {};
		}

		std::optional<std::any> copy = value;
		if (m_is_constant) {
			m_memory->declare_constant_variable(std::move(var_name), std::move(*copy));
		}
		else {
			m_memory->declare_variable(std::move(var_name), std::move(*copy));
		}
		return value;
	}

	if (m_left->get_node_type() == node_type::comma_separated_group) {
		comma_separated_group_node *n = dynamic_cast<comma_separated_group_node *>(m_left.get());
		n_ary_node_iterator iter(*n);

		std::vector<std::string> variable_names;
		variable_names.reserve(n->get_num_children());

		while (not iter.end()) {
			std::unique_ptr<node>& c = iter.next_child();
			if (c->get_node_type() == node_type::variable) {
				std::string var_name = dynamic_cast<variable_node *>(c.get())->get_name();
				if (m_memory->variable_exists_shallow(var_name)) {
					error() << ERROR_LOCATION << '\n';
					error() << "    Redeclaration of variable '" << var_name << "'.\n";
					return {};
				}
				variable_names.push_back(std::move(var_name));
			}
		}

		// This is a 'declare' node.
		if (m_right == nullptr) {
			for (std::string& var_name : variable_names) {
				m_memory->declare_variable(std::move(var_name), {});
			}
			return {{}};
		}

		std::optional<std::any> value = m_right->evaluate();
		if (not value.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of node failed.\n";
			return {};
		}

		for (std::string& var_name : variable_names) {
			std::optional<std::any> copy = value;
			if (m_is_constant) {
				m_memory->declare_constant_variable(std::move(var_name), std::move(*copy));
			}
			else {
				m_memory->declare_variable(std::move(var_name), std::move(*copy));
			}
		}

		return std::move(*value);
	}

	error() << ERROR_LOCATION << '\n';
	error() << "    Left handside of assignation is not a variable name or a comma-separated group.\n";
	return {};
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
