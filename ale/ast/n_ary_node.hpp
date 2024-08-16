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
#if defined DEBUG
#include <cassert>
#endif
#include <memory>
#include <vector>

// ale includes
#include <ale/ast/node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/// Node with many children.
class n_ary_node : public node {
public:
	/// Constructor.
	n_ary_node() noexcept : node() { }
	/// Default destructor.
	virtual ~n_ary_node() noexcept = default;

	/* MODIFIERS */

	void clear() noexcept;

	/**
	 * @brief Adds a node to the children of this summation.
	 * @param v Input node.
	 * @param prevent_uproot Prevent moving the children of @e v into this node.
	 */
	void push_node(std::unique_ptr<node> v, bool prevent_uproot) noexcept;

	/* GETTERS */

	/// Returns the number of children in this node.
	[[nodiscard]] std::size_t get_num_children() const noexcept {
		return m_children.size();
	}

	[[nodiscard]] bool is_n_ary_node() const noexcept { return true; }
	[[nodiscard]] bool is_ternary_node() const noexcept { return false; }
	[[nodiscard]] bool is_binary_node() const noexcept { return false; }
	[[nodiscard]] bool is_unary_node() const noexcept { return false; }
	[[nodiscard]] bool is_terminal_node() const noexcept { return false; }

	[[nodiscard]]
	virtual std::string_view get_operation_string() const noexcept = 0;

	/// Moves the vector of children @ref m_children out of this object.
	[[nodiscard]]
	std::vector<std::unique_ptr<node>>&& retrieve_children() noexcept {
		return std::move(m_children);
	}

	/// Returns a constant reference to the children @ref m_children of this object.
	[[nodiscard]]
	const std::vector<std::unique_ptr<node>>& get_children() const noexcept {
		return m_children;
	}
	/// Returns a non-constant reference to the children @ref m_children of this object.
	[[nodiscard]] std::vector<std::unique_ptr<node>>& get_children() noexcept {
		return m_children;
	}

	/// Returns the i-th child of this node.
	[[nodiscard]] std::unique_ptr<node>& get_child(std::size_t i) noexcept {
#if defined DEBUG
		assert(i < m_children.size());
#endif
		return m_children[i];
	}

	/* OTHERS */

	void print_tree(stream& os, const std::string& tab = "") const noexcept;

protected:
	/// The children of this node.
	std::vector<std::unique_ptr<node>> m_children;
};

class n_ary_node_iterator {
public:
	/// Constructor
	n_ary_node_iterator(n_ary_node& node) noexcept : m_node(node) {
		m_current_child = 0;
	}

	/// Default destructor.
	~n_ary_node_iterator() noexcept = default;

	/* GETTERS */

	/// Did we reach the end of the iteration?
	[[nodiscard]] bool end() const noexcept;

	/// Returns the current child and moves the iteration forward.
	[[nodiscard]] std::unique_ptr<node>& next_child() noexcept;

private:
	/// Constant reference to the node iterated on.
	n_ary_node& m_node;
	/// Current index to the list of children of @ref m_node.
	std::size_t m_current_child;
};

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
