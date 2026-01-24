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
 * @brief Ternary node
 *
 * A node with only three children.
 */
class ternary_node : public node {
public:

	/// Constructor.
	ternary_node() noexcept
		: node()
	{ }
	/// Default destructor.
	virtual ~ternary_node() noexcept = default;

	/* MODIFIERS */

	void clear() noexcept;

	/**
	 * @brief Sets the first child of this node.
	 * @param v Input node.
	 */
	void set_first_child(std::unique_ptr<node> v) noexcept;
	/**
	 * @brief Sets the second child of this node.
	 * @param v Input node.
	 */
	void set_second_child(std::unique_ptr<node> v) noexcept;
	/**
	 * @brief Sets the third child of this node.
	 * @param v Input node.
	 */
	void set_third_child(std::unique_ptr<node> v) noexcept;

	/* GETTERS */

	[[nodiscard]] bool is_n_ary_node() const noexcept
	{
		return false;
	}
	[[nodiscard]] bool is_ternary_node() const noexcept
	{
		return true;
	}
	[[nodiscard]] bool is_binary_node() const noexcept
	{
		return false;
	}
	[[nodiscard]] bool is_unary_node() const noexcept
	{
		return false;
	}
	[[nodiscard]] bool is_zero_ary_node() const noexcept
	{
		return false;
	}

	/// Returns a constant reference to the first child.
	[[nodiscard]] const std::unique_ptr<node>& get_first_child() const noexcept
	{
		return m_first;
	}

	/// Returns a constant reference to the second child.
	[[nodiscard]] const std::unique_ptr<node>& get_second_child() const noexcept
	{
		return m_second;
	}

	/// Returns a constant reference to the third child.
	[[nodiscard]] const std::unique_ptr<node>& get_third_child() const noexcept
	{
		return m_third;
	}

	/* OTHERS */

	void print_tree(stream& os, const std::string& tab = "") const noexcept;

protected:

	/// The first child of this node.
	std::unique_ptr<node> m_first;
	/// The second child of this node.
	std::unique_ptr<node> m_second;
	/// The third child of this node.
	std::unique_ptr<node> m_third;
};

} // namespace ast
} // namespace ale
