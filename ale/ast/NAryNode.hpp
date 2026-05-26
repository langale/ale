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
#include <memory>
#include <vector>

#include <ale/ast/Node.hpp>

namespace ale {
namespace ast {

class NAryNode : public Node {
public:

	constexpr NAryNode() noexcept
		: Node()
	{ }
	NAryNode(const NAryNode&) noexcept = delete;
	NAryNode(NAryNode&&) noexcept = delete;
	NAryNode& operator= (const NAryNode&) noexcept = delete;
	NAryNode& operator= (NAryNode&&) noexcept = delete;
	~NAryNode() noexcept override = default;

	/* MODIFIERS */

	void clear() noexcept override;

	void push_node(std::unique_ptr<Node> v, const bool uproot) noexcept;

	[[nodiscard]] std::unique_ptr<Node> pop_front_node() noexcept;

	[[nodiscard]] std::unique_ptr<Node> pop_back_node() noexcept;

	/* GETTERS */

	[[nodiscard]] size_t get_num_children() const noexcept
	{
		return m_children.size();
	}

	[[nodiscard]] constexpr bool is_n_ary_node() const noexcept override
	{
		return true;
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

	[[nodiscard]] std::vector<std::unique_ptr<Node>>
	retrieve_children() noexcept
	{
		return std::move(m_children);
	}

	[[nodiscard]] const std::vector<std::unique_ptr<Node>>&
	get_children() const noexcept
	{
		return m_children;
	}
	[[nodiscard]] std::vector<std::unique_ptr<Node>>& get_children() noexcept
	{
		return m_children;
	}

	[[nodiscard]] const std::unique_ptr<Node>& get_child(const size_t i
	) const noexcept
	{
#if defined DEBUG
		assert(i < m_children.size());
#endif
		return m_children[i];
	}

protected:

	std::vector<std::unique_ptr<Node>> m_children;
};

} // namespace ast
} // namespace ale
