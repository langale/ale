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

#include <memory>

#include <ale/ast/node.hpp>

namespace ale {
namespace ast {

/**
 * @brief Unary node
 *
 * Node with only one child.
 */
class UnaryNode : public Node {
public:

	/// Constructor.
	constexpr UnaryNode() noexcept
		: Node(),
		  m_child(nullptr)
	{ }
	/// Deleted copy constructor.
	UnaryNode(const UnaryNode&) noexcept = delete;
	/// Deleted move constructor.
	UnaryNode(UnaryNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	UnaryNode& operator= (const UnaryNode&) noexcept = delete;
	/// Deleted move assignment operator.
	UnaryNode& operator= (UnaryNode&&) noexcept = delete;
	/// Default destructor.
	~UnaryNode() noexcept override = default;

	/* MODIFIERS */

	void clear() noexcept override;

	/**
	 * @brief Sets the child of this node.
	 * @param c Child node.
	 * @post This node takes ownership of node @e c.
	 */
	void set_child(std::unique_ptr<Node> c) noexcept
	{
		m_child = std::move(c);
	}

	/* GETTERS */

	[[nodiscard]] constexpr bool is_n_ary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] constexpr bool is_ternary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] constexpr bool is_binary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] constexpr bool is_unary_node() const noexcept override
	{
		return true;
	}
	[[nodiscard]] constexpr bool is_zero_ary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] constexpr bool is_hybrid_node() const noexcept override
	{
		return false;
	}

	[[nodiscard]] const std::unique_ptr<Node>& get_child() const noexcept
	{
		return m_child;
	}
	[[nodiscard]] std::unique_ptr<Node> retrieve_child() noexcept
	{
		return std::move(m_child);
	}

protected:

	/// The only child of this node.
	std::unique_ptr<Node> m_child;
};

} // namespace ast
} // namespace ale
