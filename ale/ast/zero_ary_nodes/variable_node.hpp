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

// C++ includes
#include <memory>
#include <string>

// ale includes
#include <ale/memory/memory.hpp>
#include <ale/ast/node_type.hpp>
#include <ale/ast/zero_ary_node.hpp>

namespace ale {
namespace ast {

/// Node containing the name of a variable.
class variable_node : public zero_ary_node {
public:
	/// Constructor.
	variable_node() noexcept : zero_ary_node() { }
	/// Default destructor.
	virtual ~variable_node() noexcept = default;

	/* MODIFIERS */

	void clear() noexcept { }

	void link_memory(const std::shared_ptr<memory::memory>& mem) noexcept {
		m_memory = mem;
	}

	/* SETTERS */

	/// Sets the variable name to this node.
	void set_name(std::string&& v) noexcept;
	/// Sets the variable name to this node.
	void set_name(const std::string& v) noexcept;

	/* GETTERS */

	/**
	 * @brief The name of this variable.
	 * @returns A constant reference to the std::string that contains the name
	 * of the variable.
	 */
	[[nodiscard]] const std::string& get_name() const noexcept {
		return m_name;
	}
	/**
	 * @brief The name of this variable.
	 * @returns A non-constant reference to the std::string that contains the
	 * name of the variable.
	 */
	[[nodiscard]] std::string& get_name() noexcept {
		return m_name;
	}

	[[nodiscard]] node_type get_node_type() const noexcept {
		return node_type::variable;
	}

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept;

	/* OTHERS */

	void print_tree_id(stream& os) const noexcept {
		os << "(terminal node)\\nvalue:";
		os << " variable: " << get_name();
	}

private:
	/// The name of this variable.
	std::string m_name;

	/// Pointer to the memory of the program this node is associated to.
	std::shared_ptr<memory::memory> m_memory;
};

/// Factory method to create a variable node.
[[nodiscard]]
inline std::unique_ptr<variable_node> make_variable_node(std::string&& v) noexcept {
	std::unique_ptr<variable_node> n = std::make_unique<variable_node>();
	n->set_name(std::move(v));
	return n;
}
/// Factory method to create a variable node.
[[nodiscard]]
inline std::unique_ptr<variable_node> make_variable_node(const std::string& v) noexcept {
	std::unique_ptr<variable_node> n = std::make_unique<variable_node>();
	n->set_name(v);
	return n;
}

} // -- namespace ast
} // -- namespace ale
