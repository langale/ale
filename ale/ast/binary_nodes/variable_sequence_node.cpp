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
#include <optional>
#include <vector>
#include <string>
#include <any>

// ale includes
#include <ale/logger.hpp>

#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>

#include <ale/ast/binary_nodes/variable_sequence_node.hpp>
#include <ale/ast/n_ary_nodes/subscripted_variable_node.hpp>

namespace ale {
namespace ast {

bool variable_sequence_node::check_range_is_Ok() const noexcept {
	if (m_left->get_node_type() != ast::node_type::subscripted_variable) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Left child of variable sequence node is not a subscripted variable.\n";
		return false;
	}
	if (m_right->get_node_type() != ast::node_type::subscripted_variable) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Right child of variable sequence node is not a subscripted variable.\n";
		return false;
	}

	subscripted_variable_node const * const left =
		dynamic_cast<subscripted_variable_node *>(m_left.get());

	subscripted_variable_node const * const right =
		dynamic_cast<subscripted_variable_node *>(m_right.get());

	if (left->get_variable_name() != right->get_variable_name()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Variable names do not coincide.\n";
		error() << "    Left variable: '" << left->get_variable_name() << "'.\n";
		error() << "    Right variable: '" << right->get_variable_name() << "'.\n";
		return false;
	}

	return true;
}

std::optional<std::any> variable_sequence_node::evaluate() const noexcept {
	error() << ERROR_LOCATION << '\n';
	error() << "    Variable sequence nodes cannot be evaluated.\n";
	return {};
}

std::optional<std::any> variable_sequence_node::get_variable_value
(const std::string& var)
const noexcept
{
	if (not m_memory->variable_exists(var)) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Trying to use an undeclared variable '"
				<< var
				<< "'.\n";
		return {};
	}

	std::optional<memory::variable_value> variable_value = m_memory->get_variable(var);
	if (not variable_value.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Variable '" << var << "' exists but it has no value.\n";
		return {};
	}

	return std::move(variable_value->value);
}

std::string variable_sequence_node::make_variable_name
(const std::vector<int64_t>& indices)
const noexcept
{
#if defined DEBUG
	assert(m_left->get_node_type() == ast::node_type::subscripted_variable);
#endif

	std::string var_name = dynamic_cast<subscripted_variable_node *>(m_left.get())->get_variable_name();
	for (int64_t v : indices) {
		var_name += "_" + std::to_string(v);
	}
	return var_name;
}

// -------------------------------------------------------------------------- //

variable_sequence_node_iterator::variable_sequence_node_iterator
(const variable_sequence_node& node)
noexcept
	:
	m_node(node)
{
#if defined DEBUG
	assert(m_node.get_left_child()->get_node_type() == ast::node_type::subscripted_variable);
	assert(m_node.get_right_child()->get_node_type() == ast::node_type::subscripted_variable);
#endif

	m_first_indices = dynamic_cast<subscripted_variable_node *>(m_node.get_left_child())->get_index_sequence();
	m_current_indices = m_first_indices;
	m_last_indices = dynamic_cast<subscripted_variable_node *>(m_node.get_right_child())->get_index_sequence();
	m_reached_end = false;
}

std::size_t variable_sequence_node_iterator::size() const noexcept {
	std::size_t s = 1;
	for (std::size_t i = 0; i < m_first_indices.size(); ++i) {
		const int64_t diff = m_last_indices[i] - m_first_indices[i];
#if defined DEBUG
		assert(diff >= 0);
#endif
		s *= detail::to_uint64(diff);
	}
	return s;
}

void variable_sequence_node_iterator::next_indices() noexcept {
	std::size_t i = 0;
	if (m_current_indices[i] < m_last_indices[i]) {
		++m_current_indices[i];
		return;
	}

	while (i < m_current_indices.size() and m_current_indices[i] == m_last_indices[i]) {
		m_current_indices[i] = m_first_indices[i];
		++i;
	}

	if (i == m_current_indices.size()) {
		m_reached_end = true;
		return;
	}

	++m_current_indices[i];
}

} // -- namespace ast
} // -- namespace ale
