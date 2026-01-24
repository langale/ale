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
#include <memory>

// ale includes
#include <ale/ast/node.hpp>

namespace ale {
namespace ast {

/// Node with many children.
class binary_node : public node {
public:

	/// Constructor.
	binary_node() noexcept
		: node()
	{ }
	/// Default destructor.
	virtual ~binary_node() noexcept = default;

	/* MODIFIERS */

	void clear() noexcept;

	/**
	 * @brief Sets the left child of this node.
	 * @param v Input node.
	 */
	void set_left_child(std::unique_ptr<node> v) noexcept;
	/**
	 * @brief Sets the right child of this node.
	 * @param v Input node.
	 */
	void set_right_child(std::unique_ptr<node> v) noexcept;

	/* GETTERS */

	[[nodiscard]] bool is_n_ary_node() const noexcept
	{
		return false;
	}
	[[nodiscard]] bool is_ternary_node() const noexcept
	{
		return false;
	}
	[[nodiscard]] bool is_binary_node() const noexcept
	{
		return true;
	}
	[[nodiscard]] bool is_unary_node() const noexcept
	{
		return false;
	}
	[[nodiscard]] bool is_zero_ary_node() const noexcept
	{
		return false;
	}

	/// Returns a non-owning reference to the left child.
	[[nodiscard]] const std::unique_ptr<node>& get_left_child() const noexcept
	{
		return m_left;
	}
	/// Returns a non-owning reference to the right child.
	[[nodiscard]] const std::unique_ptr<node>& get_right_child() const noexcept
	{
		return m_right;
	}

	/* OTHERS */

	void print_tree(stream& os, const std::string& tab = "") const noexcept;

protected:

	/// The left child of this node.
	std::unique_ptr<node> m_left;
	/// The left right of this node.
	std::unique_ptr<node> m_right;
};

} // namespace ast
} // namespace ale
