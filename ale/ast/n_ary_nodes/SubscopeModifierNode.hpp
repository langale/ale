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

#include <ale/ast/utils/node_type_enum.hpp>
#include <ale/ast/NAryNode.hpp>

namespace ale {
namespace ast {

/**
 * @brief Subscope modifier.
 *
 * This node implements the pushing and popping of subscopes into the current
 * scope, and the execution of all the nodes between the push and pop operations.
 */
class SubscopeModifierNode : public NAryNode {
public:

	/// Constructor.
	SubscopeModifierNode() noexcept
		: NAryNode()
	{ }
	/// Deleted copy constructor.
	SubscopeModifierNode(const SubscopeModifierNode&) noexcept = delete;
	/// Deleted move constructor.
	SubscopeModifierNode(SubscopeModifierNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	SubscopeModifierNode&
	operator= (const SubscopeModifierNode&) noexcept = delete;
	/// Deleted move assignment operator.
	SubscopeModifierNode& operator= (SubscopeModifierNode&&) noexcept = delete;
	/// Default destructor.
	~SubscopeModifierNode() noexcept override = default;

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Subscope_Modifier;
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto scope = std::make_unique<SubscopeModifierNode>();
		for (const auto& child : m_children) {
			scope->push_node(child->clone(), false);
		}
		return scope;
	}

	/* OTHERS */

	void print_tree_id(std::ostream& os) const override
	{
		os << "Subscope modifier";
	}
};

} // namespace ast
} // namespace ale
