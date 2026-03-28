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

#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/parser/utils/error_enum.hpp>

namespace ale {
namespace parser {

[[nodiscard]] constexpr error_e
unexpected_token_error(const lexer::token_type_e t) noexcept
{
	switch (t) {
	case lexer::token_type_e::Literal_Number:
		return error_e::Unexpected_Literal_Number;
	case lexer::token_type_e::Literal_String:
		return error_e::Unexpected_Literal_String;
	case lexer::token_type_e::Literal_True:
		return error_e::Unexpected_Literal_True;
	case lexer::token_type_e::Literal_False:
		return error_e::Unexpected_Literal_False;
	case lexer::token_type_e::Identifier: return error_e::Unexpected_Identifier;
	case lexer::token_type_e::Plus:		  return error_e::Unexpected_Plus;
	case lexer::token_type_e::Dash:		  return error_e::Unexpected_Dash;
	case lexer::token_type_e::Asterisk:	  return error_e::Unexpected_Asterisk;
	case lexer::token_type_e::Slash:	  return error_e::Unexpected_Slash;
	case lexer::token_type_e::Caret:	  return error_e::Unexpected_Caret;
	case lexer::token_type_e::Percentage: return error_e::Unexpected_Percentage;
	case lexer::token_type_e::Not:		  return error_e::Unexpected_Not;
	case lexer::token_type_e::Logical_Or: return error_e::Unexpected_Logical_Or;
	case lexer::token_type_e::Logical_And:
		return error_e::Unexpected_Logical_And;
	case lexer::token_type_e::Bitwise_Or: return error_e::Unexpected_Bitwise_Or;
	case lexer::token_type_e::Bitwise_And:
		return error_e::Unexpected_Bitwise_And;
	case lexer::token_type_e::Equal:	  return error_e::Unexpected_Equal;
	case lexer::token_type_e::Not_Equal:  return error_e::Unexpected_Not_Equal;
	case lexer::token_type_e::Less_Equal: return error_e::Unexpected_Less_Equal;
	case lexer::token_type_e::Less_Than:  return error_e::Unexpected_Less_Than;
	case lexer::token_type_e::Greater_Equal:
		return error_e::Unexpected_Greater_Equal;
	case lexer::token_type_e::Greater_Than:
		return error_e::Unexpected_Greater_Than;
	case lexer::token_type_e::Assignation:
		return error_e::Unexpected_Assignation;
	case lexer::token_type_e::Underscore: return error_e::Unexpected_Underscore;
	case lexer::token_type_e::Parenthesis_Left:
		return error_e::Unexpected_Parenthesis_Left;
	case lexer::token_type_e::Parenthesis_Right:
		return error_e::Unexpected_Parenthesis_Right;
	case lexer::token_type_e::Curly_Bracket_Left:
		return error_e::Unexpected_Curly_Bracket_Left;
	case lexer::token_type_e::Curly_Bracket_Right:
		return error_e::Unexpected_Curly_Bracket_Right;
	case lexer::token_type_e::Square_Bracket_Left:
		return error_e::Unexpected_Square_Bracket_Left;
	case lexer::token_type_e::Square_Bracket_Right:
		return error_e::Unexpected_Square_Bracket_Right;
	case lexer::token_type_e::Keyword_Let:
		return error_e::Unexpected_Keyword_Let;
	case lexer::token_type_e::Keyword_Const:
		return error_e::Unexpected_Keyword_Const;
	case lexer::token_type_e::Keyword_Declare:
		return error_e::Unexpected_Keyword_Declare;
	case lexer::token_type_e::Keyword_If: return error_e::Unexpected_Keyword_If;
	case lexer::token_type_e::Keyword_Else:
		return error_e::Unexpected_Keyword_Else;
	case lexer::token_type_e::Keyword_While:
		return error_e::Unexpected_Keyword_While;
	case lexer::token_type_e::Colon:	 return error_e::Unexpected_Colon;
	case lexer::token_type_e::Semicolon: return error_e::Unexpected_Semicolon;
	case lexer::token_type_e::Comma:	 return error_e::Unexpected_Comma;
	case lexer::token_type_e::Dotdotdot: return error_e::Unexpected_Dotdotdot;
	default:							 return error_e::Unknown_Error_Unexpected;
	}
}

} // namespace parser
} // namespace ale
