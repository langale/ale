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

#include <ale/ast/zero_ary_nodes/LiteralNode.hpp>

namespace ale {
namespace ast {

enum class bits_e : std::int8_t {
	b0,
	b8,
	b16,
	b32,
	b64
};

template <typename type_t>
concept is_numeric_literal_c =
	std::is_integral_v<type_t> or std::is_floating_point_v<type_t>;

template <is_numeric_literal_c type_t>
class LiteralNumericNode : public LiteralNode<type_t> {
public:

	/// Constructor.
	LiteralNumericNode() noexcept
		: LiteralNode<type_t>()
	{ }
	/// Deleted copy constructor.
	LiteralNumericNode(const LiteralNumericNode&) noexcept = delete;
	/// Deleted move constructor.
	LiteralNumericNode(LiteralNumericNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	LiteralNumericNode& operator= (const LiteralNumericNode&) noexcept = delete;
	/// Deleted move assignment operator.
	LiteralNumericNode& operator= (LiteralNumericNode&&) noexcept = delete;
	/// Default destructor.
	~LiteralNumericNode() noexcept override = default;

	/* SETTERS */

	void set_num_bits(const bits_e b) noexcept
	{
		m_num_bits = b;
	}

	/* GETTERS */

	[[nodiscard]] bits_e get_num_bits() const noexcept
	{
		return m_num_bits;
	}

protected:

	bits_e m_num_bits = bits_e::b0;
};

} // namespace ast
} // namespace ale
