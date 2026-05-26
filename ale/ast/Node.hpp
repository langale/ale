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

#include <ale/ast/utils/node_type_enum.hpp>

namespace ale {
namespace ast {

class Node {
public:

	constexpr Node() noexcept = default;
	Node(const Node&) noexcept = delete;
	Node(Node&&) noexcept = delete;
	Node& operator= (const Node&) noexcept = delete;
	Node& operator= (Node&&) noexcept = delete;
	virtual ~Node() noexcept = default;

	/* MODIFIERS */

	virtual void clear() noexcept = 0;

	/* GETTERS */

	[[nodiscard]] virtual constexpr node_type_e
	get_node_type() const noexcept = 0;

	[[nodiscard]] virtual constexpr bool is_n_ary_node() const noexcept = 0;
	[[nodiscard]] virtual constexpr bool is_ternary_node() const noexcept = 0;
	[[nodiscard]] virtual constexpr bool is_binary_node() const noexcept = 0;
	[[nodiscard]] virtual constexpr bool is_unary_node() const noexcept = 0;
	[[nodiscard]] virtual constexpr bool is_zero_ary_node() const noexcept = 0;
	[[nodiscard]] virtual constexpr bool is_hybrid_node() const noexcept = 0;

	[[nodiscard]] virtual std::unique_ptr<Node> clone() const = 0;
};

} // namespace ast
} // namespace ale
