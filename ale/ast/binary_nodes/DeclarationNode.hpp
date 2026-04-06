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
 * left-hand side of the declaration, and the right child is the right hand
 * side of the declaration.
 */
class DeclarationNode : public BinaryNode {
public:

	/// Constructor.
	DeclarationNode() noexcept
		: BinaryNode()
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
	virtual ~DeclarationNode() noexcept override = default;

	/// Returns whether this declaration node is constant or not.
	[[nodiscard]] virtual bool is_constant() const noexcept = 0;

	/* SETTERS */

	void set_variable_type(std::string&& t)
	{
		m_variable_type = std::move(t);
	}

	/* GETTERS */

	[[nodiscard]] const std::string& get_variable_type() const noexcept
	{
		return m_variable_type;
	}

	/* OTHERS */

	void print_tree_xml(
		std::ostream& os, const std::string& tab = ""
	) const override;

protected:

	std::string m_variable_type;
};

} // namespace ast
} // namespace ale
