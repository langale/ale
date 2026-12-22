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

#include <ale/parser/parser.hpp>

#include <string>
using namespace std::string_literals;

#include <ale/ast/structure-nodes/program-node.hpp>
#include <ale/parser/parse-params.hpp>
#include <ale/parser/utils/parse-result.hpp>
#include <ale/parser/utils/macros.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e

/* -------------------------------------------------------------------------- */

using NAry = ast::NAryNode;
using SubscopeModifier = ast::ProgramNode;

/* -------------------------------------------------------------------------- */

ParseResult Parser::parse_program(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(p.i);

	if (p.i == m_num_tokens) {
		return make_end_of_program(rule_e::Parse_Program);
	}

	auto program = std::make_unique<ast::ProgramNode>();

	while (p.i < m_num_tokens and get_token_type(p.i) == token_type_e::Keyword_Function) {
		ParseResult function_w = parse_function(p);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			function_w,
			rule_e::Parse_Program,
			error_e::Expected_Program,
			"Error when parsing a program."
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			function_w,
			"",
			std::vector{rule_e::Parse_Program},
			std::vector{error_e::Expected_Program},
			std::vector{"Error when parsing a program"s},
			std::vector{p.i}
		);

		MatchedRule function = std::move(std::get<MatchedRule>(function_w));
		program->push_node(std::move(function.node), false);
		p.i = function.next_token;
	}

	return make_matched_rule(std::move(program), p.i, false);
}

} // namespace parser
} // namespace ale
