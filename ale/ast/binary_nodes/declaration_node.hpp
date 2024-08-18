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
#include <ale/ast/binary_node.hpp>
#include <ale/memory/memory.hpp>

namespace ale {
namespace AST {
namespace nodes {

/**
 * @brief Declaration node.
 *
 * This node represents the declaration of a variable. The left child is the
 * left handside of the declaration, and the right child is the right hand
 * side of the declaration.
 */
class declaration_node : public binary_node {
public:
	/// Constructor.
	declaration_node() noexcept : binary_node() { }
	/// Default destructor.
	virtual ~declaration_node() noexcept = default;

	/* SETTERS */

	/// Sets whether or not this declares a constant variable.
	void set_is_constant(bool v) noexcept { m_is_constant = v; }

	/* MODIFIERS */

	void link_memory(std::shared_ptr<memory::memory> mem) noexcept {
		m_memory = mem;
	}

	/* GETTERS */

	[[nodiscard]] node_type get_node_type() const noexcept {
		return node_type::declaration;
	}

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept;

	/* OTHERS */

	void print_tree_id(stream& os) const noexcept {
		if (m_right == nullptr) {
			os << "Non-initializer declaration (declare)";
			return;
		}

		if (m_is_constant) {
			os << "Constant (const) declaration (=)";
		}
		else {
			os << "Non-constant (let) declaration (=)";
		}
	}

private:
	/// Retrieve all the names of the variables in a @ref ale::AST::nodes::variable_sequence_node.
	bool retrieve_variable_names_from_variable_sequence
	(const node *n, std::vector<std::string>& names)
	const noexcept;

	/// Retrieve all the names of the variables in a @ref ale::AST::nodes::comma_separated_group_node.
	bool retrieve_variable_names_from_comma_separated_group
	(const node *n, std::vector<std::string>& names)
	const noexcept;

private:
	/// Does this declaration define a constant variable?
	bool m_is_constant;

	/// Pointer to the memory of the program this node is associated to.
	std::shared_ptr<memory::memory> m_memory;
};

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
