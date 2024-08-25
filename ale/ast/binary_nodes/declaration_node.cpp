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
#include <optional>
#include <string>
#include <vector>
#include <any>

// ale includes
#include <ale/logger.hpp>

#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>

#include <ale/ast/n_ary_nodes/comma_separated_group_node.hpp>
#include <ale/ast/n_ary_nodes/subscripted_variable_node.hpp>

#include <ale/ast/binary_nodes/variable_sequence_node.hpp>

#include <ale/ast/zero_ary_nodes/variable_node.hpp>

namespace ale {
namespace ast {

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

		const std::optional<std::any> value = m_right->evaluate();
		if (not value.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of node failed.\n";
			return {};
		}

		std::any copy = *value;
		if (m_is_constant) {
			m_memory->declare_constant_variable(std::move(var_name), std::move(copy));
		}
		else {
			m_memory->declare_variable(std::move(var_name), std::move(copy));
		}
		return value;
	}

	if (m_left->get_node_type() == node_type::comma_separated_group) {
		std::vector<std::string> variable_names;
		const bool r = retrieve_variable_names_from_comma_separated_group(m_left.get(), variable_names);
		if (not r) {
			return {};
		}

		// This is a 'declare' node.
		if (m_right == nullptr) {
			for (std::string& var_name : variable_names) {
				m_memory->declare_variable(std::move(var_name), {});
			}
			return {{}};
		}

		const std::optional<std::any> value = m_right->evaluate();
		if (not value.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of node failed.\n";
			return {};
		}

		for (std::string& var_name : variable_names) {
			std::any copy = *value;
			if (m_is_constant) {
				m_memory->declare_constant_variable(std::move(var_name), std::move(copy));
			}
			else {
				m_memory->declare_variable(std::move(var_name), std::move(copy));
			}
		}

		return value;
	}

	if (m_left->get_node_type() == node_type::variable_sequence) {
		std::vector<std::string> variable_names;
		const bool r = retrieve_variable_names_from_variable_sequence(m_left.get(), variable_names);
		if (not r) {
			return {};
		}

		// This is a 'declare' node.
		if (m_right == nullptr) {
			for (std::string& var_name : variable_names) {
				m_memory->declare_variable(std::move(var_name), {});
			}
			return {{}};
		}

		const std::optional<std::any> value = m_right->evaluate();
		if (not value.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of node failed.\n";
			return {};
		}

		for (std::string& var_name : variable_names) {
			std::any copy = *value;
			if (m_is_constant) {
				m_memory->declare_constant_variable(std::move(var_name), std::move(copy));
			}
			else {
				m_memory->declare_variable(std::move(var_name), std::move(copy));
			}
		}

		return value;
	}

	if (m_left->get_node_type() == node_type::subscripted_variable) {
		const subscripted_variable_node * const n =
			dynamic_cast<subscripted_variable_node *>(m_left.get());

		std::string var_name = n->make_full_variable_name();

		// This is a 'declare' node.
		if (m_right == nullptr) {
			m_memory->declare_variable(std::move(var_name), {});
			return {{}};
		}

		const std::optional<std::any> value = m_right->evaluate();
		if (not value.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of node failed.\n";
			return {};
		}

		std::any copy = *value;
		if (m_is_constant) {
			m_memory->declare_constant_variable(std::move(var_name), std::move(copy));
		}
		else {
			m_memory->declare_variable(std::move(var_name), std::move(copy));
		}

		return value;
	}

	error() << ERROR_LOCATION << '\n';
	error() << "    Left handside of declaration is not:\n";
	error() << "        - a variable name\n";
	error() << "        - a comma-separated group\n";
	error() << "        - a variable sequence\n";
	error() << "    Found: '" << node_type_to_string(m_left->get_node_type()) << "'\n";
	return {};
}

/* PRIVATE */

bool declaration_node::retrieve_variable_names_from_variable_sequence
(const node * const n, std::vector<std::string>& names)
const noexcept
{
	const variable_sequence_node * const seq =
		dynamic_cast<variable_sequence_node const *>(n);

	variable_sequence_node_iterator iter_seq(*seq);
	while (not iter_seq.end()) {
		const std::vector<int64_t>& cur_indices = iter_seq.get_current_indices();

		std::string var_name = seq->make_variable_name(cur_indices);
		if (m_memory->variable_exists_shallow(var_name)) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Redeclaration of variable '" << var_name << "'.\n";
			return false;
		}
		names.push_back(std::move(var_name));
		iter_seq.next_indices();
	}

	return true;
}

bool declaration_node::retrieve_variable_names_from_comma_separated_group
(const node * const n, std::vector<std::string>& names)
const noexcept
{
	const comma_separated_group_node * const group =
		dynamic_cast<comma_separated_group_node const *>(n);

	n_ary_node_iterator iter(*group);

	while (not iter.end()) {
		const std::unique_ptr<node>& c = iter.next_child();
		if (c->get_node_type() == node_type::variable) {

			std::string var_name = dynamic_cast<const variable_node * const>(c.get())->get_name();
			if (m_memory->variable_exists_shallow(var_name)) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Redeclaration of variable '" << var_name << "'.\n";
				return false;
			}
			names.push_back(std::move(var_name));
		}
		else if (c->get_node_type() == node_type::variable_sequence) {

			const bool r = retrieve_variable_names_from_variable_sequence(c.get(), names);
			if (not r) {
				return false;
			}

		}
		else {
			error() << ERROR_LOCATION << '\n';
			error() << "    Child of comma-separated group is neither a variable or a variable sequence.\n";
			return false;
		}
	}
	return true;
}

} // -- namespace ast
} // -- namespace ale
