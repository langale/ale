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

#include <ale/lexer/token-vector.hpp>
#include <ale/parser/utils/parse-result.hpp>
#include <ale/parser/utils/rule-enum.hpp>
#include <ale/parser/parse-params.hpp>

namespace ale {
namespace parser {

class Parser {
public:

	Parser(lexer::TokenVector& v)
		: m_tokens(v),
		  m_num_tokens(m_tokens.size())
	{ }

	[[nodiscard]] ParseResult parse_program(ParseParams);
	[[nodiscard]] ParseResult parse_element(ParseParams p);
	[[nodiscard]] ParseResult parse_instruction_block(ParseParams);
	[[nodiscard]] ParseResult parse_function(ParseParams);

	// expressions
	[[nodiscard]] ParseResult parse_expression_arithmetic(ParseParams);
	[[nodiscard]] ParseResult parse_expression_boolean(ParseParams);

	// non-nested sequences
	[[nodiscard]] ParseResult parse_sequence_d(ParseParams p, size_t d);
	[[nodiscard]] ParseResult parse_sequence(ParseParams);

	// nested sequences
	[[nodiscard]] ParseResult
	parse_sequence_nested_simple(ParseParams p, size_t d, ParseResult&& res1_w);
	[[nodiscard]] ParseResult
	parse_sequence_nested_recursive(ParseParams p, size_t d);
	[[nodiscard]] ParseResult parse_sequence_nested_d(ParseParams p, size_t d);
	[[nodiscard]] ParseResult parse_sequence_nested(ParseParams);

	// parsing functions that try various other parsing functions
	[[nodiscard]] ParseResult parse_compound_single_variable(ParseParams);
	[[nodiscard]] ParseResult parse_compound_sequence_types(ParseParams);
	[[nodiscard]] ParseResult parse_compound_multiple_variables(ParseParams);
	[[nodiscard]] ParseResult
		parse_compound_multiple_boolean_expressions(ParseParams);

	// comma-separated lists
	[[nodiscard]] ParseResult parse_comma_list_variables(ParseParams);
	[[nodiscard]] ParseResult parse_comma_list_expressions_boolean(ParseParams);

	// variables
	[[nodiscard]] ParseResult parse_variable_literal_subscripted(ParseParams);
	[[nodiscard]] ParseResult parse_variable_literal(ParseParams);

	// statements
	[[nodiscard]] ParseResult parse_while_loop_statement(ParseParams);
	[[nodiscard]] ParseResult parse_if_else_statement(ParseParams);
	[[nodiscard]] ParseResult parse_assignation(ParseParams);
	[[nodiscard]] ParseResult parse_declaration(ParseParams);

private:

	// arithmetic expressions
	[[nodiscard]] ParseResult parse_expression_arithmetic_7(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_arithmetic_6(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_arithmetic_5(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_arithmetic_4(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_arithmetic_3(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_arithmetic_2(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_arithmetic_1(ParseParams p);

	// boolean expressions
	[[nodiscard]] ParseResult parse_expression_boolean_6(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_boolean_5(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_boolean_4(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_boolean_3(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_boolean_2(ParseParams p);
	[[nodiscard]] ParseResult parse_expression_boolean_1(ParseParams p);

private:

	[[nodiscard]] size_t get_line_num(const std::size_t i) const
	{
		return m_tokens[lexer::LineNum{i}];
	}
	[[nodiscard]] std::string& get_token(const std::size_t i)
	{
		return m_tokens[lexer::Token{i}];
	}
	[[nodiscard]] lexer::token_type_e get_token_type(const std::size_t i) const
	{
		return m_tokens[lexer::TokenType{i}];
	}

private:

	lexer::TokenVector& m_tokens;
	const size_t m_num_tokens;
};

using ParsingFunction = ParseResult (Parser::*)(ParseParams);

[[nodiscard]] constexpr ParsingFunction
make_parsing_function(const rule_e func_name) noexcept
{
	if (func_name == rule_e::Parse_Expression_Arithmetic) {
		return &Parser::parse_expression_arithmetic;
	}
	if (func_name == rule_e::Parse_Assignation) {
		return &Parser::parse_assignation;
	}
	if (func_name == rule_e::Parse_Expression_Boolean) {
		return &Parser::parse_expression_boolean;
	}
	if (func_name == rule_e::Parse_Declaration) {
		return &Parser::parse_declaration;
	}
	if (func_name == rule_e::Parse_If_Statement) {
		return &Parser::parse_if_else_statement;
	}
	if (func_name == rule_e::Parse_Instruction_Block) {
		return &Parser::parse_instruction_block;
	}
	if (func_name == rule_e::Parse_Function) {
		return &Parser::parse_function;
	}
	if (func_name == rule_e::Parse_Program) {
		return &Parser::parse_program;
	}
	if (func_name == rule_e::Parse_Sequence) {
		return &Parser::parse_sequence;
	}
	if (func_name == rule_e::Parse_Sequence_Nested) {
		return &Parser::parse_sequence_nested;
	}
	if (func_name == rule_e::Parse_Comma_List_Expressions_Boolean) {
		return &Parser::parse_compound_multiple_boolean_expressions;
	}
	if (func_name == rule_e::Parse_Variable_Literal_Subscripted) {
		return &Parser::parse_variable_literal_subscripted;
	}
	if (func_name == rule_e::Parse_Variable_Literal) {
		return &Parser::parse_variable_literal;
	}
	if (func_name == rule_e::Parse_Compound_Single_Variable) {
		return &Parser::parse_compound_single_variable;
	}
	if (func_name == rule_e::Parse_While_Statement) {
		return &Parser::parse_while_loop_statement;
	}

	return nullptr;
}

} // namespace parser
} // namespace ale
