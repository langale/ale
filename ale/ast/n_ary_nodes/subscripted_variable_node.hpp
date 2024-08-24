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

#pragma once

// ale includes
#include <ale/ast/n_ary_node.hpp>

namespace ale {
namespace ast {

/**
 * @brief Subscripted variable node.
 *
 * This implements the operation of subcripting a variable such as 'x_{1}'.
 */
class subscripted_variable_node : public n_ary_node {
public:
	/// Constructor.
	subscripted_variable_node() noexcept : n_ary_node() {}
	/// Default destructor.
	virtual ~subscripted_variable_node() noexcept = default;

	/* MODIFIERS */

	void link_memory(const std::shared_ptr<memory::memory>& mem) noexcept {
		m_memory = mem;
	}

	/* SETTERS */

	/// Sets the name of the variable of this subscripted variable.
	void set_variable_name(std::string&& s) noexcept {
		m_variable_name = std::move(s);
	}
	/// Sets the name of the variable of this subscripted variable.
	void set_variable_name(const std::string& s) noexcept {
		m_variable_name = s;
	}

	/* GETTERS */

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept;

	[[nodiscard]] node_type get_node_type() const noexcept {
		return node_type::subscripted_variable;
	}

	/// Returns a constant reference to the name of the variable of this
	/// subscripted variable.
	[[nodiscard]] const std::string& get_variable_name() const noexcept {
		return m_variable_name;
	}
	/// Returns a non-constant reference to the name of the variable of this
	/// subscripted variable.
	[[nodiscard]] std::string& get_variable_name() noexcept {
		return m_variable_name;
	}

	/// Returns the full variable name of this variable.
	[[nodiscard]] std::string make_full_variable_name() const noexcept;

	/// Returns the set of subscripts of this variable.
	[[nodiscard]] std::vector<uint64_t> get_index_sequence() const noexcept;

	/* OTHERS */

	void print_tree_id(stream& os) const noexcept {
		os << "Subscripted variable (" << get_variable_name() << ')';
	}

private:
	/// The name of the variable of this subscripted variable.
	std::string m_variable_name;

	/// Pointer to the memory of the program this node is associated to.
	std::shared_ptr<memory::memory> m_memory;
};

} // -- namespace ast
} // -- namespace ale
