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
expected_var_sequence_error(const lexer::token_type_e t)
{
	switch (t) {
	case lexer::token_type_e::Equal:
		return error_e::Expected_Variable_Sequence_Equal;
	case lexer::token_type_e::Less_Than:
		return error_e::Expected_Variable_Sequence_Less_Than;
	case lexer::token_type_e::Less_Equal:
		return error_e::Expected_Variable_Sequence_Less_Equal;
	case lexer::token_type_e::Greater_Than:
		return error_e::Expected_Variable_Sequence_Greater_Than;
	case lexer::token_type_e::Greater_Equal:
		return error_e::Expected_Variable_Sequence_Greater_Equal;
	case lexer::token_type_e::Plus:
		return error_e::Expected_Variable_Sequence_Plus;
	case lexer::token_type_e::Dash:
		return error_e::Expected_Variable_Sequence_Dash;
	case lexer::token_type_e::Asterisk:
		return error_e::Expected_Variable_Sequence_Asterisk;
	case lexer::token_type_e::Slash:
		return error_e::Expected_Variable_Sequence_Slash;
	case lexer::token_type_e::Caret:
		return error_e::Expected_Variable_Sequence_Caret;
	case lexer::token_type_e::Percentage:
		return error_e::Expected_Variable_Sequence_Percentage;
	default: return error_e::Unknown_Error;
	}
}

} // namespace parser
} // namespace ale
