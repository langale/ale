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

#include <ale/ast/n-ary-node.hpp>

namespace ale {
namespace ast {

/// A comparison node.
class ComparisonNode : public NAryNode {
public:

	/// Constructor.
	constexpr ComparisonNode() noexcept
		: NAryNode()
	{ }
	/// Deleted copy constructor.
	ComparisonNode(const ComparisonNode&) noexcept = delete;
	/// Deleted move constructor.
	ComparisonNode(ComparisonNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	ComparisonNode& operator= (const ComparisonNode&) noexcept = delete;
	/// Deleted move assignment operator.
	ComparisonNode& operator= (ComparisonNode&&) noexcept = delete;
	/// Default destructor.
	~ComparisonNode() noexcept override = default;

	/* GETTERS */

	[[nodiscard]] virtual std::string_view
	get_operation_string() const noexcept = 0;
};

} // namespace ast
} // namespace ale
