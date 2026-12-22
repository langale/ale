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
#include <utility>
#include <format>

#include <ale/ast/utils/node-type-enum.hpp>

namespace ale {
namespace ast {

/// Converts a node type to a string.
[[nodiscard]] constexpr std::string_view node_type_to_string(const node_type_e t
) noexcept
{
	switch (t) {
		// n-ary nodes

	case node_type_e::Arithmetic_Addition:	  return "Arithmetic_Addition";
	case node_type_e::Arithmetic_Subtraction: return "Arithmetic_Subtraction";
	case node_type_e::Arithmetic_Multiplication:
		return "Arithmetic_Multiplication";
	case node_type_e::Arithmetic_Division: return "Arithmetic_Division";
	case node_type_e::Arithmetic_Exponentiation:
		return "Arithmetic_Exponentiation";
	case node_type_e::Arithmetic_Modulus:	   return "Arithmetic_Modulus";

	case node_type_e::Comparison_Equal:		   return "Comparison_Equal";
	case node_type_e::Comparison_Not_Equal:	   return "Comparison_Not_Equal";
	case node_type_e::Comparison_Less_Than:	   return "Comparison_Less_Than";
	case node_type_e::Comparison_Less_Equal:   return "Comparison_Less_Equal";
	case node_type_e::Comparison_Greater_Than: return "Comparison_Greater_Than";
	case node_type_e::Comparison_Greater_Equal:
		return "Comparison_Greater_Equal";

	case node_type_e::Logical_And:			 return "Logical_And";
	case node_type_e::Logical_Or:			 return "Logical_Or";

	case node_type_e::Comma_Separated_Group: return "Comma_Separated_Group";
	case node_type_e::Subscope_Modifier:	 return "Subscope_Modifier";
	case node_type_e::Subscripted_Variable:	 return "Subscripted_Variable";

	case node_type_e::Program:
		return "Program";

		// ternary nodes

	case node_type_e::If_Else_Statement:
		return "If_Else";

		// binary nodes

	case node_type_e::Assignation:		   return "Assignation";
	case node_type_e::Declaration_Declare: return "Declaration_Declare";
	case node_type_e::Declaration_Let:	   return "Declaration_Let";
	case node_type_e::Declaration_Const:   return "Declaration_Const";
	case node_type_e::Sequence:			   return "Sequence";
	case node_type_e::While_Loop:
		return "While_Loop";

		// unary nodes

	case node_type_e::Function: return "Function";
	case node_type_e::Negation: return "Negation";
	case node_type_e::Negative: return "Negative";
	case node_type_e::Positive:
		return "Positive";

		// zero-ary nodes

	case node_type_e::Literal_True:			  return "Literal_True";
	case node_type_e::Literal_False:		  return "Literal_False";
	case node_type_e::Variable:				  return "Variable";
	case node_type_e::Literal_Decimal:		  return "Literal_Decimal";
	case node_type_e::Literal_Signed_Integer: return "Literal_Signed_Integer";
	case node_type_e::Literal_Unsigned_Integer:
		return "Literal_Unsigned_Integer";
	case node_type_e::Literal_String:
		return "Literal_String";

		// invalid values

	case node_type_e::None: return "None";
	}
	return "?";
}

/// Converts a string to a node type.
[[nodiscard]] constexpr std::optional<node_type_e>
string_to_node_type(const std::string_view s) noexcept
{
	static constexpr auto N = std::to_underlying(node_type_e::None);

	for (size_t i = 0; i < N; ++i) {
		const auto nt = static_cast<node_type_e>(i);
		if (s == node_type_to_string(nt)) {
			return {nt};
		}
	}
	return {};
}

} // namespace ast
} // namespace ale

template <>
struct std::formatter<ale::ast::node_type_e> : std::formatter<std::string> {
	auto format(const ale::ast::node_type_e t, std::format_context& ctx) const
	{
		return std::format_to(
			ctx.out(), "{}", ale::ast::node_type_to_string(t)
		);
	}
};

namespace ale {
namespace ast {

template <typename stream_t>
stream_t& operator<< (stream_t& os, const node_type_e t)
{
	os << node_type_to_string(t);
	return os;
}

} // namespace ast
} // namespace ale
