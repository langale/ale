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

class BinaryNode : public Node {
public:

	constexpr BinaryNode() noexcept
		: Node()
	{ }
	BinaryNode(const BinaryNode&) noexcept = delete;
	BinaryNode(BinaryNode&&) noexcept = delete;
	BinaryNode& operator= (const BinaryNode&) noexcept = delete;
	BinaryNode& operator= (BinaryNode&&) noexcept = delete;
	~BinaryNode() noexcept override = default;

	/* MODIFIERS */

	void clear() noexcept override;

	void set_left_child(std::unique_ptr<Node> v) noexcept
	{
		m_left = std::move(v);
	}

	void set_right_child(std::unique_ptr<Node> v) noexcept
	{
		m_right = std::move(v);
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
		return true;
	}
	[[nodiscard]] constexpr bool is_unary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] constexpr bool is_zero_ary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] constexpr bool is_hybrid_node() const noexcept override
	{
		return false;
	}

	[[nodiscard]] const std::unique_ptr<Node>& get_left_child() const noexcept
	{
		return m_left;
	}
	[[nodiscard]] std::unique_ptr<Node> retrieve_left_child() noexcept
	{
		return std::move(m_left);
	}

	[[nodiscard]] const std::unique_ptr<Node>& get_right_child() const noexcept
	{
		return m_right;
	}
	[[nodiscard]] std::unique_ptr<Node> retrieve_right_child() noexcept
	{
		return std::move(m_right);
	}

protected:

	std::unique_ptr<Node> m_left;
	std::unique_ptr<Node> m_right;
};

} // namespace ast
} // namespace ale
