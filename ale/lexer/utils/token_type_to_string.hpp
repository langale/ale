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

#include <ale/lexer/utils/token_type_enum.hpp>

namespace ale {
namespace lexer {

[[nodiscard]] constexpr std::string_view
token_type_to_string(const token_type_e& t) noexcept
{
	switch (t) {
	case token_type_e::Number:				 return "Number";
	case token_type_e::String:				 return "String";
	case token_type_e::True:				 return "True";
	case token_type_e::False:				 return "False";
	case token_type_e::Identifier:			 return "Identifier";
	case token_type_e::Plus:				 return "Plus";
	case token_type_e::Dash:				 return "Dash";
	case token_type_e::Asterisk:			 return "Asterisk";
	case token_type_e::Slash:				 return "Slash";
	case token_type_e::Caret:				 return "Caret";
	case token_type_e::Percentage:			 return "Percentage";
	case token_type_e::Exclamation_Mark:	 return "Exclamation_Mark";
	case token_type_e::Ampersand2:			 return "Ampersand2";
	case token_type_e::Ampersand:			 return "Ampersand";
	case token_type_e::Pipe2:				 return "Pipe2";
	case token_type_e::Pipe:				 return "Pipe";
	case token_type_e::Not:					 return "Not";
	case token_type_e::And:					 return "And";
	case token_type_e::Or:					 return "Or";
	case token_type_e::Equal2:				 return "Equal2";
	case token_type_e::Not_Equal:			 return "Not_Equal";
	case token_type_e::Less_Than_Equal:		 return "Less_Than_Equal";
	case token_type_e::Less_Than:			 return "Less_Than";
	case token_type_e::Greater_Than_Equal:	 return "Greater_Than_Equal";
	case token_type_e::Greater_Than:		 return "Greater_Than";
	case token_type_e::Equal:				 return "Equal";
	case token_type_e::Parenthesis_Left:	 return "Parenthesis_Left";
	case token_type_e::Parenthesis_Right:	 return "Parenthesis_Right";
	case token_type_e::Curly_Bracket_Left:	 return "Curly_Bracket_Left";
	case token_type_e::Curly_Bracket_Right:	 return "Curly_Bracket_Right";
	case token_type_e::Square_Bracket_Left:	 return "Square_Bracket_Left";
	case token_type_e::Square_Bracket_Right: return "Square_Bracket_Right";
	case token_type_e::Keyword_Let:			 return "Keyword_Let";
	case token_type_e::Keyword_Const:		 return "Keyword_Const";
	case token_type_e::Keyword_Declare:		 return "Keyword_Declare";
	case token_type_e::Keyword_If:			 return "Keyword_If";
	case token_type_e::Keyword_Else:		 return "Keyword_Else";
	case token_type_e::Keyword_While:		 return "Keyword_While";
	case token_type_e::Keyword_Function:	 return "Keyword_Function";
	case token_type_e::Colon:				 return "Colon";
	case token_type_e::Semicolon:			 return "Semicolon";
	case token_type_e::Comma:				 return "Comma";
	case token_type_e::Dot3:				 return "Dot3";
	case token_type_e::Underscore:			 return "Underscore";
	case token_type_e::None:				 return "None";
	}
	return "?";
}

/// Converts a string to a token type.
[[nodiscard]] constexpr std::optional<token_type_e>
string_to_node_type(const std::string_view s) noexcept
{
	static constexpr auto N = std::to_underlying(token_type_e::None);

	for (size_t i = 0; i < N; ++i) {
		const auto tt = static_cast<token_type_e>(i);
		if (s == token_type_to_string(tt)) {
			return {tt};
		}
	}
	return {};
}

} // namespace lexer
} // namespace ale

template <>
struct std::formatter<ale::lexer::token_type_e> : std::formatter<std::string> {
	auto
	format(const ale::lexer::token_type_e t, std::format_context& ctx) const
	{
		return std::format_to(
			ctx.out(), "{}", ale::lexer::token_type_to_string(t)
		);
	}
};

namespace ale {
namespace lexer {

template <typename stream_t>
stream_t& operator<< (stream_t& os, const token_type_e t)
{
	os << token_type_to_string(t);
	return os;
}

} // namespace lexer
} // namespace ale
