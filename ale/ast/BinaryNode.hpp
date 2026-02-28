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

#include <ale/ast/Node.hpp>

namespace ale {
namespace ast {

/// Node with many children.
class BinaryNode : public Node {
public:

	/// Constructor.
	BinaryNode() noexcept
		: Node()
	{ }
	/// Deleted copy constructor.
	BinaryNode(const BinaryNode&) noexcept = delete;
	/// Deleted move constructor.
	BinaryNode(BinaryNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	BinaryNode& operator= (const BinaryNode&) noexcept = delete;
	/// Deleted move assignment operator.
	BinaryNode& operator= (BinaryNode&&) noexcept = delete;
	/// Default destructor.
	~BinaryNode() noexcept override = default;

	/* MODIFIERS */

	void clear() noexcept override;

	/**
	 * @brief Sets the left child of this node.
	 * @param v Input node.
	 */
	void set_left_child(std::unique_ptr<Node> v) noexcept
	{
		m_left = std::move(v);
	}
	
	/**
	 * @brief Sets the right child of this node.
	 * @param v Input node.
	 */
	void set_right_child(std::unique_ptr<Node> v) noexcept
	{
		m_right = std::move(v);
	}

	/* GETTERS */

	[[nodiscard]] bool is_n_ary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] bool is_ternary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] bool is_binary_node() const noexcept override
	{
		return true;
	}
	[[nodiscard]] bool is_unary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] bool is_zero_ary_node() const noexcept override
	{
		return false;
	}

	/// Returns a non-owning reference to the left child.
	[[nodiscard]] const std::unique_ptr<Node>& get_left_child() const noexcept
	{
		return m_left;
	}
	/// Moves the left child out of this node.
	[[nodiscard]] std::unique_ptr<Node> retrieve_left_child() noexcept
	{
		return std::move(m_left);
	}

	/// Returns a non-owning reference to the right child.
	[[nodiscard]] const std::unique_ptr<Node>& get_right_child() const noexcept
	{
		return m_right;
	}
	/// Moves the right child out of this node.
	[[nodiscard]] std::unique_ptr<Node> retrieve_right_child() noexcept
	{
		return std::move(m_right);
	}

	/* OTHERS */

	void
	print_tree(std::ostream& os, const std::string& tab = "") const override;

protected:

	/// The left child of this node.
	std::unique_ptr<Node> m_left;
	/// The left right of this node.
	std::unique_ptr<Node> m_right;
};

} // namespace ast
} // namespace ale
