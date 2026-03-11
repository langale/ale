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

#if defined DEBUG
#include <cassert>
#endif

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

ParseResult
parse_variable_list_element(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return make_parse_result<EndOfProgram>(
			rule_e::Parse_Variable_List_Element
		);
	}

	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		return make_parse_result<UnmatchedRule>(
			rule_e::Parse_Variable_List_Element
		);
	}

	ALE_PRINT_LOC(logger::println, "Try matching a variable sequence.");

	ParseResult res_w = parse_sequence(tokens, i);
	if (result_is_match_error(res_w)) {
		const auto& error = std::get<MatchError>(res_w);

		const auto err = error.errors.front();
		if (err != error_e::Expected_Sequence_Valid_Operator and
			err != error_e::Unexpected_End_Of_Program) {

			ALE_PRINT_LOC2(
				logger::println,
				"Error '{}' occurred during parsing of a variable.",
				error.errors.front()
			);
			return append_error(
				std::move(res_w),
				rule_e::Parse_Variable_List_Element,
				error_e::Expected_Sequence,
				"Error when parsing a variable sequence.",
				i
			);
		}
	}

	if (result_is_matched_rule(res_w)) {
		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		const auto n =
			dynamic_cast<const ast::SequenceNode * const>(res.node.get());
#if defined DEBUG
		assert(n != nullptr);
#endif

		if (n->get_operator() == nullptr) {
			ALE_PRINT_LOC(logger::println, "The operator should exist.");
			return make_parse_result<MatchError>(
				std::vector{rule_e::Parse_Variable_List_Element},
				std::vector{error_e::Expected_Sequence_Comma},
				std::vector<std::string>{"Operator node was not created."},
				std::vector{i, i}
			);
		}

		ALE_PRINT_LOC(logger::println, "Variable sequence matched.");
		return res;
	}

	ALE_PRINT_LOC(logger::println, "Try matching a subscripted variable.");

	res_w = parse_variable_literal_subscripted(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res_w,
		rule_e::Parse_Variable_List_Element,
		error_e::Expected_Variable_Literal_Subscripted,
		"Error when parsing a subscripted variable."
	);
	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(logger::println, "Subscripted variable matched.");
		return res_w;
	}

	ALE_PRINT_LOC(logger::println, "Try matching a variable.");

	res_w = parse_variable_literal(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res_w,
		rule_e::Parse_Variable_List_Element,
		error_e::Expected_Variable_Literal_Subscripted,
		"Error when parsing a subscripted variable."
	);
	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(logger::println, "Variable matched.");
		return res_w;
	}

	ALE_PRINT_LOC(logger::println, "Could not match any type of variable.");
	return make_parse_result<UnmatchedRule>(
		rule_e::Parse_Variable_List_Element
	);
}

} // namespace parser
} // namespace ale
