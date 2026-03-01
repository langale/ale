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

#include <ale/ast/utils/node_type_enum.hpp>
#include <ale/ast/Node.hpp>

namespace ale {
namespace ast {

/**
 * @brief Zero-ary node.
 *
 * Node with no children. This is a terminal node.
 */
class ZeroAryNode : public Node {
public:

	/// Constructor.
	ZeroAryNode() noexcept
		: Node()
	{ }
	/// Deleted copy constructor.
	ZeroAryNode(const ZeroAryNode&) noexcept = delete;
	/// Deleted move constructor.
	ZeroAryNode(ZeroAryNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	ZeroAryNode& operator= (const ZeroAryNode&) noexcept = delete;
	/// Deleted move assignment operator.
	ZeroAryNode& operator= (ZeroAryNode&&) noexcept = delete;
	/// Default destructor.
	~ZeroAryNode() noexcept override = default;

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
		return false;
	}
	[[nodiscard]] bool is_unary_node() const noexcept override
	{
		return false;
	}
	[[nodiscard]] bool is_zero_ary_node() const noexcept override
	{
		return true;
	}

	/* OTHERS */

	void print_tree(std::ostream& os, const std::string& tab) const override;
};

} // namespace ast
} // namespace ale
