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
 * @brief While loop node.
 *
 * This node implements the tree structure of a while loop statement.
 */
class WhileLoopNode : public BinaryNode {
public:

	/// Constructor.
	WhileLoopNode() noexcept
		: BinaryNode()
	{ }
	/// Deleted copy constructor.
	WhileLoopNode(const WhileLoopNode&) noexcept = delete;
	/// Deleted move constructor.
	WhileLoopNode(WhileLoopNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	WhileLoopNode& operator= (const WhileLoopNode&) noexcept = delete;
	/// Deleted move assignment operator.
	WhileLoopNode& operator= (WhileLoopNode&&) noexcept = delete;
	/// Default destructor.
	~WhileLoopNode() noexcept override = default;

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::While_Loop;
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto while_node = std::make_unique<WhileLoopNode>();
		while_node->set_left_child(get_left_child()->clone());
		while_node->set_right_child(get_right_child()->clone());
		return while_node;
	}

	/* OTHERS */

	void print_tree_id(std::ostream& os) const override
	{
		os << "while loop (" << get_node_type() << ")";
	}
};

} // namespace ast
} // namespace ale
