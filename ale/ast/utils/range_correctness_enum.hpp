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

#include <string_view>
#include <cstdint>

namespace ale {
namespace ast {
namespace variable_sequence_node {

enum class range_correctness_e : std::uint8_t {
	Ok,
	Left_Child_Is_Not_Subscripted_Variable,
	Right_Child_Is_Not_Subscripted_Variable,
	Different_Variable_Names
};

[[nodiscard]] constexpr inline std::string_view
range_correctness_to_string(const range_correctness_e e) noexcept
{
	switch (e) {
	case range_correctness_e::Ok: return "Ok";
	case range_correctness_e::Left_Child_Is_Not_Subscripted_Variable:
		return "Left Child Is Not Subscripted Variable";
	case range_correctness_e::Right_Child_Is_Not_Subscripted_Variable:
		return "Right Child Is Not Subscripted Variable";
	case range_correctness_e::Different_Variable_Names:
		return "Different Variable Names";
	default: return "?";
	}
}

} // namespace variable_sequence_node
} // namespace ast
} // namespace ale

template <>
struct std::formatter<ale::ast::variable_sequence_node::range_correctness_e>
	: std::formatter<std::string> {
	auto format(
		const ale::ast::variable_sequence_node::range_correctness_e t,
		std::format_context& ctx
	) const
	{
		return std::format_to(
			ctx.out(),
			"{}",
			ale::ast::variable_sequence_node::range_correctness_to_string(t)
		);
	}
};

template <typename stream_t>
stream_t& operator<< (
	stream_t& os, const ale::ast::variable_sequence_node::range_correctness_e t
)
{
	os << ale::ast::variable_sequence_node::range_correctness_to_string(t);
	return os;
}
