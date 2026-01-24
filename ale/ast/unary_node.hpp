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

/**
 * @brief Unary node
 *
 * Node with only one child.
 */
class unary_node : public node {
public:

	/// Constructor.
	unary_node() noexcept
		: node(),
		  m_child(nullptr)
	{ }

	/// Default destructor.
	virtual ~unary_node() noexcept = default;

	/* MODIFIERS */

	void clear() noexcept;

	/**
	 * @brief Sets the child of this node.
	 * @param c Child node.
	 * @post This node takes ownership of node @e c.
	 */
	void set_child(std::unique_ptr<node> c) noexcept
	{
		m_child = std::move(c);
	}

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
		return false;
	}
	[[nodiscard]] bool is_unary_node() const noexcept
	{
		return true;
	}
	[[nodiscard]] bool is_zero_ary_node() const noexcept
	{
		return false;
	}

	[[nodiscard]] const std::unique_ptr<node>& get_child() const noexcept
	{
		return m_child;
	}

	/* OTHERS */

	void print_tree(stream& os, const std::string& tab = "") const noexcept;

protected:

	/// The only child of this node.
	std::unique_ptr<node> m_child;
};

} // namespace ast
} // namespace ale
