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

/**
 * @brief Ternary node
 *
 * A node with only three children.
 */
class TernaryNode : public Node {
public:

	/// Constructor.
	TernaryNode() noexcept
		: Node()
	{ }
	/// Deleted copy constructor.
	TernaryNode(const TernaryNode&) noexcept = delete;
	/// Deleted move constructor.
	TernaryNode(TernaryNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	TernaryNode& operator= (const TernaryNode&) noexcept = delete;
	/// Deleted move assignment operator.
	TernaryNode& operator= (TernaryNode&&) noexcept = delete;
	/// Default destructor.
	~TernaryNode() noexcept override = default;

	/* MODIFIERS */

	void clear() noexcept override;

	/**
	 * @brief Sets the first child of this node.
	 * @param v Input node.
	 */
	void set_first_child(std::unique_ptr<Node> v) noexcept;
	/**
	 * @brief Sets the second child of this node.
	 * @param v Input node.
	 */
	void set_second_child(std::unique_ptr<Node> v) noexcept;
	/**
	 * @brief Sets the third child of this node.
	 * @param v Input node.
	 */
	void set_third_child(std::unique_ptr<Node> v) noexcept;

	/* GETTERS */

	[[nodiscard]] bool is_n_ary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] bool is_ternary_node() const noexcept override
	{
		return true;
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

	/// Returns a constant reference to the first child.
	[[nodiscard]] const std::unique_ptr<Node>& get_first_child() const noexcept
	{
		return m_first;
	}
	/// Moves the first child out of this node.
	[[nodiscard]] std::unique_ptr<Node> retrieve_first_child() noexcept
	{
		return std::move(m_first);
	}

	/// Returns a constant reference to the second child.
	[[nodiscard]] const std::unique_ptr<Node>& get_second_child() const noexcept
	{
		return m_second;
	}
	/// Moves the second child out of this node.
	[[nodiscard]] std::unique_ptr<Node> retrieve_second_child() noexcept
	{
		return std::move(m_second);
	}

	/// Returns a constant reference to the third child.
	[[nodiscard]] const std::unique_ptr<Node>& get_third_child() const noexcept
	{
		return m_third;
	}
	/// Moves the third child out of this node.
	[[nodiscard]] std::unique_ptr<Node> retrieve_third_child() noexcept
	{
		return std::move(m_third);
	}

	/* OTHERS */

	void print_tree_xml(
		std::ostream& os, const std::string& tab = ""
	) const override;

protected:

	/// The first child of this node.
	std::unique_ptr<Node> m_first;
	/// The second child of this node.
	std::unique_ptr<Node> m_second;
	/// The third child of this node.
	std::unique_ptr<Node> m_third;
};

} // namespace ast
} // namespace ale
