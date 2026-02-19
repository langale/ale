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

#include <concepts>

#include <ale/ast/zero_ary_nodes/literal_nodes/LiteralNumericNode.hpp>

namespace ale {
namespace ast {

template <std::integral type_t>
class LiteralIntegerNode : public LiteralNumericNode<type_t> {
public:

	/// Constructor.
	LiteralIntegerNode() noexcept
		: LiteralNumericNode<type_t>()
	{ }
	/// Deleted copy constructor.
	LiteralIntegerNode(const LiteralIntegerNode&) noexcept = delete;
	/// Deleted move constructor.
	LiteralIntegerNode(LiteralIntegerNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	LiteralIntegerNode& operator= (const LiteralIntegerNode&) noexcept = delete;
	/// Deleted move assignment operator.
	LiteralIntegerNode& operator= (LiteralIntegerNode&&) noexcept = delete;
	/// Default destructor.
	~LiteralIntegerNode() noexcept override = default;
};

} // namespace ast
} // namespace ale
