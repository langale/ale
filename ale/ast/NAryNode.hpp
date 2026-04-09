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

#if defined DEBUG
#include <cassert>
#endif
#include <ostream>
#include <memory>
#include <vector>

#include <ale/ast/Node.hpp>

namespace ale {
namespace ast {

/// Node with many children.
class NAryNode : public Node {
public:

	/// Constructor.
	NAryNode() noexcept
		: Node()
	{ }
	/// Deleted copy constructor.
	NAryNode(const NAryNode&) noexcept = delete;
	/// Deleted move constructor.
	NAryNode(NAryNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	NAryNode& operator= (const NAryNode&) noexcept = delete;
	/// Deleted move assignment operator.
	NAryNode& operator= (NAryNode&&) noexcept = delete;
	/// Default destructor.
	~NAryNode() noexcept override = default;

	/* MODIFIERS */

	void clear() noexcept override;

	/**
	 * @brief Adds a node to the children of this summation.
	 * @param v Input node.
	 * @param uproot Move the children of @e v into this node.
	 */
	void push_node(std::unique_ptr<Node> v, const bool uproot) noexcept;

	[[nodiscard]] std::unique_ptr<Node> pop_node() noexcept
	{
#if defined DEBUG
		assert(m_children.size() > 0);
#endif
		auto n = std::move(m_children.back());
		m_children.pop_back();
		return n;
	}

	/* GETTERS */

	/// Returns the number of children in this node.
	[[nodiscard]] size_t get_num_children() const noexcept
	{
		return m_children.size();
	}

	[[nodiscard]] bool is_n_ary_node() const noexcept override
	{
		return true;
	}
	[[nodiscard]] bool is_ternary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] bool is_binary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] bool is_unary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] bool is_zero_ary_node() const noexcept override
	{
		return false;
	}

	/// Moves the vector of children @ref m_children out of this object.
	[[nodiscard]] std::vector<std::unique_ptr<Node>>
	retrieve_children() noexcept
	{
		return std::move(m_children);
	}

	/// Returns a constant reference to the children @ref m_children of this object.
	[[nodiscard]] const std::vector<std::unique_ptr<Node>>&
	get_children() const noexcept
	{
		return m_children;
	}
	/// Returns a non-constant reference to the children @ref m_children of this object.
	[[nodiscard]] std::vector<std::unique_ptr<Node>>& get_children() noexcept
	{
		return m_children;
	}

	/// Returns the i-th child of this node.
	[[nodiscard]] const std::unique_ptr<Node>&
	get_child(const size_t i) const noexcept
	{
#if defined DEBUG
		assert(i < m_children.size());
#endif
		return m_children[i];
	}

	/* OTHERS */

	void print_tree_xml(
		std::ostream& os, const std::string& tab = ""
	) const override;

protected:

	/// The children of this node.
	std::vector<std::unique_ptr<Node>> m_children;
};

} // namespace ast
} // namespace ale
