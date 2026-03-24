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
#include <format>

namespace ale {
namespace parser {

/// All the rules existing in this parser.
enum class rule_e : std::uint8_t {
	Parse_Variable_Literal_Subscripted,
	Parse_Variable_Literal,
	Parse_Variable_Literal_Types,

	Parse_Sequence,
	Parse_Sequence_Nested_Simple,
	Parse_Sequence_Nested_Recursive,
	Parse_Sequence_Nested,
	Parse_Sequence_Types,

	Parse_Variable_List_Element,

	Parse_Expression_Arithmetic_5,
	Parse_Expression_Arithmetic_4,
	Parse_Expression_Arithmetic_3,
	Parse_Expression_Arithmetic_2,
	Parse_Expression_Arithmetic_1,
	Parse_Expression_Arithmetic,

	Parse_Expression_Boolean_3_1,
	Parse_Expression_Boolean_3,
	Parse_Expression_Boolean_2_1,
	Parse_Expression_Boolean_2,
	Parse_Expression_Boolean_1_1,
	Parse_Expression_Boolean_1,
	Parse_Expression_Boolean,

	Parse_If_Statement,

	Parse_While_Statement,

	Parse_Declaration,
	Parse_Assignation,

	Parse_Instruction_Block,
	Parse_Element,
	Parse_Program,

	None
};

[[nodiscard]] constexpr std::string_view rule_to_string(const rule_e r) noexcept
{
	switch (r) {
	case rule_e::Parse_Variable_Literal: return "Parse_Variable_Literal";
	case rule_e::Parse_Variable_Literal_Subscripted:
		return "Parse_Variable_Subscripted";
	case rule_e::Parse_Variable_Literal_Types: return "Parse_Variable_Types";

	case rule_e::Parse_Sequence:			   return "Parse_Sequence";
	case rule_e::Parse_Sequence_Nested_Simple:
		return "Parse_Sequence_Nested_Simple";
	case rule_e::Parse_Sequence_Nested_Recursive:
		return "Parse_Sequence_Nested_Recursive";
	case rule_e::Parse_Sequence_Nested: return "Parse_Sequence_Nested";
	case rule_e::Parse_Sequence_Types:	return "Parse_Sequence_Types";

	case rule_e::Parse_Variable_List_Element:
		return "Parse_Variable_List_Element";

	case rule_e::Parse_Expression_Arithmetic_5:
		return "Parse_Expression_Arithmetic_5";
	case rule_e::Parse_Expression_Arithmetic_4:
		return "Parse_Expression_Arithmetic_4";
	case rule_e::Parse_Expression_Arithmetic_3:
		return "Parse_Expression_Arithmetic_3";
	case rule_e::Parse_Expression_Arithmetic_2:
		return "Parse_Expression_Arithmetic_2";
	case rule_e::Parse_Expression_Arithmetic_1:
		return "Parse_Expression_Arithmetic_1";
	case rule_e::Parse_Expression_Arithmetic:
		return "Parse_Expression_Arithmetic";

	case rule_e::Parse_Expression_Boolean_3_1:
		return "Parse_Expression_Boolean_3_1";
	case rule_e::Parse_Expression_Boolean_3:
		return "Parse_Expression_Boolean_3";
	case rule_e::Parse_Expression_Boolean_2_1:
		return "Parse_Expression_Boolean_2_1";
	case rule_e::Parse_Expression_Boolean_2:
		return "Parse_Expression_Boolean_2";
	case rule_e::Parse_Expression_Boolean_1_1:
		return "Parse_Expression_Boolean_1_1";
	case rule_e::Parse_Expression_Boolean_1:
		return "Parse_Expression_Boolean_1";
	case rule_e::Parse_Expression_Boolean: return "Parse_Expression_Boolean";

	case rule_e::Parse_If_Statement:	   return "Parse_If_Statement";
	case rule_e::Parse_While_Statement:	   return "Parse_While_Statement";
	case rule_e::Parse_Declaration:		   return "Parse_Declaration";
	case rule_e::Parse_Assignation:		   return "Parse_Assignation";
	case rule_e::Parse_Instruction_Block:  return "Parse_Instruction_Block";
	case rule_e::Parse_Element:			   return "Parse_Element";
	case rule_e::Parse_Program:			   return "Parse_Program";
	case rule_e::None:					   return "None";
	default:							   return "?";
	}
}

[[nodiscard]] constexpr std::optional<rule_e>
is_string_rule(const std::string_view name, const rule_e t)
{
	if (name == rule_to_string(t)) {
		return std::optional{t};
	}
	return {};
}

/// Converts a string to a node type.
[[nodiscard]] constexpr std::optional<rule_e>
string_to_rule(const std::string_view s) noexcept
{
	static constexpr auto N = std::to_underlying(rule_e::None);

	for (size_t i = 0; i < N; ++i) {
		const rule_e t = static_cast<rule_e>(i);
		auto res = is_string_rule(s, t);
		if (res) {
			return res;
		}
	}
	return {};
}

} // namespace parser
} // namespace ale

template <>
struct std::formatter<ale::parser::rule_e> : std::formatter<std::string> {
	auto format(const ale::parser::rule_e t, std::format_context& ctx) const
	{
		return std::format_to(ctx.out(), "{}", ale::parser::rule_to_string(t));
	}
};

namespace ale {
namespace parser {

template <typename stream_t>
stream_t& operator<< (stream_t& os, const rule_e t)
{
	os << rule_to_string(t);
	return os;
}

} // namespace parser
} // namespace ale
