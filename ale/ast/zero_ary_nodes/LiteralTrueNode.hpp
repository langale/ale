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

#include <ale/ast/utils/node_type_enum.hpp>
#include <ale/ast/ZeroAryNode.hpp>

namespace ale {
namespace ast {

/// Node containing the 'true' value.
class LiteralTrueNode : public ZeroAryNode {
public:

	/// Constructor.
	LiteralTrueNode() noexcept
		: ZeroAryNode()
	{ }
	/// Deleted copy constructor.
	LiteralTrueNode(const LiteralTrueNode&) noexcept = delete;
	/// Deleted move constructor.
	LiteralTrueNode(LiteralTrueNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	LiteralTrueNode& operator= (const LiteralTrueNode&) noexcept = delete;
	/// Deleted move assignment operator.
	LiteralTrueNode& operator= (LiteralTrueNode&&) noexcept = delete;
	/// Default destructor.
	~LiteralTrueNode() noexcept override = default;

	/* MODIFIERS */

	void clear() noexcept override { }

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Literal_True;
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		return std::make_unique<LiteralTrueNode>();
	}
};

} // namespace ast
} // namespace ale
