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

#pragma once

#include <ostream>

#include <ale/ast/BinaryNode.hpp>

namespace ale {
namespace ast {

/**
 * @brief Declaration node.
 *
 * This node represents the declaration of a variable. The left child is the
 * left handside of the declaration, and the right child is the right hand
 * side of the declaration.
 */
class DeclarationNode : public BinaryNode {
public:

	/// Constructor.
	DeclarationNode() noexcept
		: BinaryNode(),
		  m_is_constant(false)
	{ }
	/// Deleted copy constructor.
	DeclarationNode(const DeclarationNode&) noexcept = delete;
	/// Deleted move constructor.
	DeclarationNode(DeclarationNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	DeclarationNode& operator= (const DeclarationNode&) noexcept = delete;
	/// Deleted move assignment operator.
	DeclarationNode& operator= (DeclarationNode&&) noexcept = delete;
	/// Default destructor.
	~DeclarationNode() noexcept override = default;

	/* SETTERS */

	/// Sets whether or not this declares a constant variable.
	void set_is_constant(const bool v) noexcept
	{
		m_is_constant = v;
	}

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Declaration;
	}

	/// Returns whether this declaration node is constant or not.
	[[nodiscard]] bool is_constant() const noexcept
	{
		return m_is_constant;
	}

	/* OTHERS */

	void print_tree_id(std::ostream& os) const override
	{
		if (m_right == nullptr) {
			os << "Non-initializer declare";
			return;
		}

		if (m_is_constant) {
			os << "Constant (const) declaration";
		}
		else {
			os << "Non-constant (let) declaration";
		}
		os << " (" << get_node_type() << ")";
	}

private:

	/// Does this declaration define a constant variable?
	bool m_is_constant;
};

} // namespace ast
} // namespace ale
