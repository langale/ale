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

#include <ale/ast/utils/node-type-enum.hpp>
#include <ale/ast/structure-nodes/declaration-node.hpp>

namespace ale {
namespace ast {

/**
 * @brief Declaration Declare node.
 *
 * This node represents the declaration of a variable. The left child is the
 * left-hand side of the declaration, and the right child is the right hand
 * side of the declaration.
 */
class DeclarationDeclareNode : public DeclarationNode {
public:

	/// Constructor.
	constexpr DeclarationDeclareNode() noexcept
		: DeclarationNode()
	{ }
	/// Deleted copy constructor.
	DeclarationDeclareNode(const DeclarationDeclareNode&) noexcept = delete;
	/// Deleted move constructor.
	DeclarationDeclareNode(DeclarationDeclareNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	DeclarationDeclareNode&
	operator= (const DeclarationDeclareNode&) noexcept = delete;
	/// Deleted move assignment operator.
	DeclarationDeclareNode&
	operator= (DeclarationDeclareNode&&) noexcept = delete;
	/// Default destructor.
	~DeclarationDeclareNode() noexcept override = default;

	/* GETTERS */

	[[nodiscard]] constexpr node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Declaration_Declare;
	}

	/// Returns whether this declaration node is constant or not.
	[[nodiscard]] bool is_constant() const noexcept override
	{
		return false;
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto declaration = std::make_unique<DeclarationDeclareNode>();
		declaration->set_left_child(get_left_child()->clone());
		declaration->set_right_child(get_right_child()->clone());
		declaration->m_variable_type = m_variable_type;
		return declaration;
	}
};

} // namespace ast
} // namespace ale
