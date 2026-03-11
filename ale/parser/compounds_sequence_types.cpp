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

#include <ale/logger/macros.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/sequence.hpp>
#include <ale/parser/variables.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/utils/unexpected_token.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e
#define node_type_e ast::node_type_e

/* -------------------------------------------------------------------------- */

ParseResult parse_sequence_types(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return make_parse_result<EndOfProgram>(rule_e::Parse_Sequence_Types);
	}

	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return make_parse_result<UnmatchedRule>(rule_e::Parse_Sequence_Types);
	}

	ALE_PRINT_LOC(logger::println, "Try matching a nested sequence.");
	ParseResult res_w = parse_sequence_nested(tokens, i);
	ALE_PRINT_LOC(logger::println, "After trying to match a nested sequence.");

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res_w,
		rule_e::Parse_Sequence_Types,
		error_e::Expected_Sequence,
		"Error when parsing a nested variable sequence."
	);

	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(logger::println, "Sequence matched.");
		return res_w;
	}

	ALE_PRINT_LOC(logger::println, "Try matching a nested sequence.");
	res_w = parse_sequence(tokens, i);
	ALE_PRINT_LOC(logger::println, "After trying to match a nested sequence.");

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res_w,
		rule_e::Parse_Sequence_Types,
		error_e::Expected_Sequence,
		"Error when parsing a nested variable sequence."
	);

	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(logger::println, "Sequence matched.");
		return res_w;
	}

	ALE_PRINT_LOC(logger::println, "Could not match any type of sequence.");
	return make_parse_result<UnmatchedRule>(rule_e::Parse_Sequence_Types);
}

} // namespace parser
} // namespace ale
