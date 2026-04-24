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

#include <ale/parser/Parser.hpp>

#include <string>
using namespace std::string_literals;

#include <ale/logger/macros.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/utils/unexpected_token.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

#define aleprln logger::println
#define token_type_e lexer::token_type_e
#define node_type_e ast::node_type_e

/* -------------------------------------------------------------------------- */

ParseResult Parser::parse_compound_multiple_variables(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_num_tokens) {
		return make_end_of_program(rule_e::Parse_Compound_Multiple_Variable);
	}

	if (get_token_type(p.i) != token_type_e::Identifier) {
		return make_unmatched_rule(rule_e::Parse_Compound_Multiple_Variable);
	}

	ALE_PRINT_LOC(aleprln, "Try matching a sequence.");

	ParseResult res_w = parse_compound_sequence_types(p);
	if (result_is_match_error(res_w)) {
		const auto& error = std::get<MatchError>(res_w);

		const auto err = error.errors.front();
		if (err != error_e::Expected_Sequence_Valid_Operator and
			err != error_e::Unexpected_End_Of_Program) {

			ALE_PRINT_LOC(
				aleprln,
				"Error '{}' occurred during parsing of a variable.",
				error.errors.front()
			);
			return append_error(
				std::move(res_w),
				rule_e::Parse_Compound_Multiple_Variable,
				error_e::Expected_Sequence,
				"Error when parsing a variable sequence.",
				p.i
			);
		}
	}

	if (result_is_matched_rule(res_w)) {
		MatchedRule res = std::move(std::get<MatchedRule>(res_w));

#if defined DEBUG
		assert(res.node->get_node_type() == node_type_e::Sequence);
#endif

		const auto& n = *static_cast<ast::SequenceNode *>(res.node.get());

		if (not n.get_operator_type()) {
			ALE_PRINT_LOC(aleprln, "The operator should exist.");
			return make_match_error(
				std::vector{rule_e::Parse_Compound_Multiple_Variable},
				std::vector{error_e::Expected_Sequence_Comma},
				std::vector{"Operator node was not created"s},
				std::vector{p.i, p.i}
			);
		}

		ALE_PRINT_LOC(
			aleprln,
			"Variable sequence matched with operator type '{}'.",
			*n.get_operator_type()
		);
		return res;
	}

	ALE_PRINT_LOC(aleprln, "Try matching a subscripted variable.");

	res_w = parse_compound_single_variable(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		res_w,
		rule_e::Parse_Compound_Multiple_Variable,
		error_e::Expected_Variable_Literal_Subscripted,
		"Error when parsing a subscripted variable."
	);
	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(aleprln, "Subscripted variable matched.");
		return res_w;
	}

	ALE_PRINT_LOC(aleprln, "Could not match any type of variable.");
	return make_unmatched_rule(rule_e::Parse_Compound_Multiple_Variable);
}

} // namespace parser
} // namespace ale
