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
#include <memory>

#include <ale/ast/utils/node_type_enum.hpp>

namespace ale {
namespace ast {

/**
 * @brief The (abstract) node class.
 *
 * This class represents a node in the AST of the language. It can be of many
 * different types:
 * - @ref ale::ast::ZeroAryNode
 * - @ref ale::ast::NAryNode
 * - @ref ale::ast::NAryNode
 */
class Node {
public:

	/// Default constructor.
	Node() noexcept = default;
	/// Deleted copy constructor.
	Node(const Node&) noexcept = delete;
	/// Deleted move constructor.
	Node(Node&&) noexcept = delete;
	/// Deleted copy assignment operator.
	Node& operator= (const Node&) noexcept = delete;
	/// Deleted move assignment operator.
	Node& operator= (Node&&) noexcept = delete;
	/// Default destructor.
	virtual ~Node() noexcept = default;

	/* MODIFIERS */

	/// Clear the memory of this node entirely.
	virtual void clear() noexcept = 0;

	/* GETTERS */

	/// Returns the type of this node.
	[[nodiscard]] virtual node_type_e get_node_type() const noexcept = 0;

	/// Is this node an n-ary node?
	[[nodiscard]] virtual bool is_n_ary_node() const noexcept = 0;
	/// Is this node a ternary node?
	[[nodiscard]] virtual bool is_ternary_node() const noexcept = 0;
	/// Is this node a binary node?
	[[nodiscard]] virtual bool is_binary_node() const noexcept = 0;
	/// Is this node a unary node?
	[[nodiscard]] virtual bool is_unary_node() const noexcept = 0;
	/// Is this node a terminal node?
	[[nodiscard]] virtual bool is_zero_ary_node() const noexcept = 0;

	[[nodiscard]] virtual std::unique_ptr<Node> clone() const = 0;

	/* OTHER */

	/**
	 * @brief Prints this node to an output stream in a tree format.
	 *
	 * This function prints this node in the format of a tree, by recursively
	 * calling its subtrees, when appropriate.
	 * @param os Stream to print to.
	 * @param tab Indentation tabulator.
	 */
	virtual void
	print_tree(std::ostream& os, const std::string& tab = "") const = 0;

	/**
	 * @brief Prints this node's string code.
	 *
	 * This function is used by @ref print_tree to print an identifier string
	 * for this node in the tree output.
	 * @param os Stream to print to.
	 */
	virtual void print_tree_id(std::ostream& os) const = 0;
};

} // namespace ast
} // namespace ale
