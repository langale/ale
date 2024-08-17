/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/lluisalemanypuig/alelang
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

// C++ includes
#include <optional>

// ale includes
#include <ale/program.hpp>
#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>
#include <ale/parser/result.hpp>

namespace ale {
namespace parser {

/**
 * @brief Parses a program written in Ale.
 *
 * See method @ref parse_program(ale::lexer::token_vector& tokens) for details
 * on the grammar.
 *
 * This method starts at token @e i and links all nodes created to the program's
 * memory pointed by @e mem.
 * @param tokens List of tokens.
 * @param i Where to start parsing tokens.
 * @param mem Pointer to the program's memory the result will be associated to.
 * @returns Whether parsing starting at @e i resulted in a match for a program in
 * Ale.
 */
[[nodiscard]]
result parse_program
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory>& mem)
noexcept;

/**
 * @brief Parses a program written in Ale.
 *
 * The grammar (in ANTLR format) of Ale is as follows:
@verbatim
PROGRAM :
	(
		ASSIGNATION ';' |
		bool1 ';' |
		IF_STATEMENT |
		WHILE_LOOP |
		'{' PROGRAM '}' |
		';'
	)*
@endverbatim
 * where
 * - ASSIGNATION is a @ref ale::parser::parse_assignation_declaration,
 * - 'bool1' is a @ref ale::parser::parse_boolean_expression,
 * - IF_STATEMENT is a @ref ale::parser::parse_if_else_statement,
 * - WHILE_LOOP is a @ref ale::parser::parse_while_loop_statement.
 *
 * This method links all nodes created to the program's memory.
 * @param tokens The tokens of the program.
 * @returns An executable program.
 */
[[nodiscard]]
std::optional<program> parse_program(lexer::token_vector& tokens) noexcept;

} // -- namespace parser
} // -- namespace ale
