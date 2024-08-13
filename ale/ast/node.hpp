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
#include <optional>
#include <memory>
#include <any>

// ale includes
#include <ale/logger.hpp>
#include <ale/ast/node_type.hpp>
#include <ale/memory/memory.hpp>

namespace ale {
namespace AST {
namespace nodes {

/**
 * @brief The (abstract) node class.
 *
 * This class represents a node in the AST of the language. It can be of many
 * different types:
 * - @ref ale::AST::nodes::zero_ary_node
 * - @ref ale::AST::nodes::unary_node
 * - @ref ale::AST::nodes::n_ary_node
 */
class node {
public:
	/// Default constructor.
	node() noexcept { }
	/// Default destructor.
	virtual ~node() noexcept { }

	/// Deleted copy constructor.
	node(node&) noexcept = delete;
	/// Deleted move constructor.
	node(node&&) noexcept = delete;

	/// Deleted copy assignment operator.
	node& operator= (node&) noexcept = delete;
	/// Deleted move assignment operator.
	node& operator= (node&&) noexcept = delete;

	/* MODIFIERS */

	/// Clear the memory of this node entirely.
	virtual void clear() noexcept = 0;

	/**
	 * @brief Links this node to the program's memory it is associated to.
	 *
	 * This is reimplemented in
	 * - @ref ale::AST::nodes::variable_node.
	 */
	virtual void link_memory(std::shared_ptr<memory::memory>) noexcept { }

	/* GETTERS */

	/// Returns the type of this node.
	[[nodiscard]] virtual node_type get_node_type() const noexcept = 0;

	/// Is this node an n-ary node?
	[[nodiscard]] virtual bool is_n_ary_node() const noexcept = 0;
	/// Is this node a ternary node?
	[[nodiscard]] virtual bool is_ternary_node() const noexcept = 0;
	/// Is this node a binary node?
	[[nodiscard]] virtual bool is_binary_node() const noexcept = 0;
	/// Is this node a unary node?
	[[nodiscard]] virtual bool is_unary_node() const noexcept = 0;
	/// Is this node a terminal node?
	[[nodiscard]] virtual bool is_terminal_node() const noexcept = 0;

	/**
	 * @brief Evaluates this node
	 * @returns The result of the evaluation. The result may be empty.
	 */
	[[nodiscard]] virtual std::optional<std::any> evaluate() const noexcept = 0;

	/* OTHER */

	/**
	 * @brief Prints this node to an output stream in a human readable format.
	 * @param os Stream to print to.
	 * @param tab Indentation tabulator.
	 */
	virtual void print_code(stream& os, const std::string& tab = "")
	const noexcept = 0;

	/**
	 * @brief Prints this node to an output stream in a tree format.
	 *
	 * This function prints this node in the format of a tree, by recursively
	 * calling its subtrees, when appropriate.
	 * @param os Stream to print to.
	 * @param tab Indentation tabulator.
	 */
	virtual void print_tree(stream& os, const std::string& tab = "")
	const noexcept = 0;

	/**
	 * @brief Prints this node's string code.
	 *
	 * This function is used by @ref print_tree to print an identifier string
	 * for this node in the tree output.
	 * @param os Stream to print to.
	 */
	virtual void print_tree_id(stream& os) const noexcept = 0;

protected:
	/**
	 * @brief Clears the memory owned by the pointer @e v.
	 *
	 * The memory allocated by @e v has to be cleared by calling @ref clear.
	 * @tparam node_t Type of the input node.
	 * @param v Node to clear.
	 * @post The contents of @e v is 'nullptr'.
	 */
	static void delete_node(node *v) noexcept {
		if (v != nullptr) { delete v; }
	}
};

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
