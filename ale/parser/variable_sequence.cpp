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

#if defined ALE_LOGGING_MESSAGES
#include <ale/logger/Logger.hpp>
#include <ale/logger/AutomaticTab.hpp>
#include <ale/logger/macros.hpp>
#endif
#include <ale/ast/binary_nodes/VariableSequenceNode.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalOrNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticDivisionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticModulusNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/utils/expected_token.hpp>
#include <ale/parser/variables.hpp>
#include <ale/parser/utils/messages.hpp>
#include <ale/parser/utils/unexpected_token.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e

using Logical = ast::LogicalNode;
using LogicalOr = ast::LogicalOrNode;
using LogicalAnd = ast::LogicalAndNode;

using Comparison = ast::ComparisonNode;
using ComparisonEqual = ast::ComparisonEqualNode;
using ComparisonNotEqual = ast::ComparisonNotEqualNode;
using ComparisonGreaterEqual = ast::ComparisonGreaterEqualNode;
using ComparisonGreaterThan = ast::ComparisonGreaterThanNode;
using ComparisonLessEqual = ast::ComparisonLessEqualNode;
using ComparisonLessThan = ast::ComparisonLessThanNode;

using ArithmeticAddition = ast::ArithmeticAdditionNode;
using ArithmeticSubtraction = ast::ArithmeticSubtractionNode;
using ArithmeticMultiplication = ast::ArithmeticMultiplicationNode;
using ArithmeticDivision = ast::ArithmeticDivisionNode;
using ArithmeticExponentiation = ast::ArithmeticExponentiationNode;
using ArithmeticModulus = ast::ArithmeticModulusNode;

/* -------------------------------------------------------------------------- */

using NAry = ast::NAryNode;
using SubscriptedVariable = ast::SubscriptedVariableNode;

using Binary = ast::BinaryNode;
using VariableSequence = ast::VariableSequenceNode;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size()) {                                                  \
		return unexpected_end_of_program_error(                                \
			rule, message, tokens[TokenType{i - 1}], tokens[LineNum{i - 1}], i \
		);                                                                     \
	}

[[nodiscard]] static bool is_operator_valid(const token_type_e t)
{
	switch (t) {
	case token_type_e::Comma:
	case token_type_e::Plus:
	case token_type_e::Dash:
	case token_type_e::Asterisk:
	case token_type_e::Slash:
	case token_type_e::Caret:
	case token_type_e::Percentage:
	case token_type_e::Logical_And:
	case token_type_e::Logical_Or:
	case token_type_e::Bitwise_And:
	case token_type_e::Bitwise_Or:
	case token_type_e::Equal:
	case token_type_e::Not_Equal:
	case token_type_e::Less_Than:
	case token_type_e::Less_Equal:
	case token_type_e::Greater_Than:
	case token_type_e::Greater_Equal: return true;
	default:						  return false;
	}
}

Result parse_nested_variable_sequence(lexer::TokenVector& tokens, size_t i);

[[nodiscard]] static std::unique_ptr<NAry> make_node(const token_type_e t)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, 0);
	ALE_PRINT_LOC2(logger::println, "Make node for operator {}.", t);
#endif

	switch (t) {
	case token_type_e::Equal:	  return std::make_unique<ComparisonEqual>();
	case token_type_e::Not_Equal: return std::make_unique<ComparisonNotEqual>();
	case token_type_e::Greater_Equal:
		return std::make_unique<ComparisonGreaterEqual>();
	case token_type_e::Greater_Than:
		return std::make_unique<ComparisonGreaterThan>();
	case token_type_e::Less_Equal:
		return std::make_unique<ComparisonLessEqual>();
	case token_type_e::Less_Than:	return std::make_unique<ComparisonLessThan>();
	case token_type_e::Logical_And: return std::make_unique<LogicalAnd>();
	case token_type_e::Logical_Or:	return std::make_unique<LogicalOr>();
	case token_type_e::Bitwise_And:
	case token_type_e::Bitwise_Or:	return nullptr;
	case token_type_e::Plus:		return std::make_unique<ArithmeticAddition>();
	case token_type_e::Dash:		return std::make_unique<ArithmeticSubtraction>();
	case token_type_e::Asterisk:
		return std::make_unique<ArithmeticMultiplication>();
	case token_type_e::Slash: return std::make_unique<ArithmeticDivision>();
	case token_type_e::Caret:
		return std::make_unique<ArithmeticExponentiation>();
	case token_type_e::Percentage: return std::make_unique<ArithmeticModulus>();
	case token_type_e::Comma:
		return std::make_unique<ast::CommaSeparatedGroupNode>();
	default: return nullptr;
	}
}

/* -------------------------------------------------------------------------- */

Result parse_variable_sequence(lexer::TokenVector& tokens, size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Variable_Sequence};
	}
	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		// this is not a variable sequence
		return UnmatchedRule{.rule = rule_e::Parse_Variable_Sequence};
	}

	/* ---------------------------------------------------------------------- */
	// parse subscripted variable

	Result first_var_w = parse_subscripted_variable(tokens, i);
	if (result_is_match_error(first_var_w) or
		result_is_end_of_program(first_var_w)) {
		return append_error(
			std::move(first_var_w),
			rule_e::Parse_Variable_Sequence,
			error_e::Expected_Variable_Subscripted,
			"Error when parsing a subscripted variable.",
			i
		);
	}
	if (result_is_unmatched_rule(first_var_w)) {
		return UnmatchedRule{.rule = rule_e::Parse_Variable_Sequence};
	}

#if defined DEBUG
	assert(result_is_matched_rule(first_var_w));
#endif

	auto first_var = std::move(std::get<MatchedRule>(first_var_w));
	i = first_var.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Variable_Sequence,
		"Unexpected end of program after subscripted variable."
	);

	/* ---------------------------------------------------------------------- */
	// parse:  op '...' op

	const auto op = tokens[TokenType{i}];

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC2(
		logger::println, "Found operator {} for variable sequence.", op
	);
#endif

	if (not is_operator_valid(op)) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(logger::println, "Operator {} is not valid", op);
#endif
		return MatchError{
			.rules =
				{rule_e::Parse_Variable_Sequence,
				 rule_e::Parse_Variable_Sequence},
			.errors =
				{error_e::Expected_Variable_Sequence_Valid_Operator,
				 unexpected_token_error(op)},
			.messages =
				{"Expected valid operator for variable sequence.",
				 found_unexpected_token(op)},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Variable_Sequence,
		std::format("Unexpected end of program after '{}'.", op)
	);

	if (tokens[TokenType{i}] != token_type_e::Dotdotdot) {
		return MatchError{
			.rules =
				{rule_e::Parse_Variable_Sequence,
				 rule_e::Parse_Variable_Sequence},
			.errors = {error_e::Unexpected_Token, error_e::Expected_Dotdotdot},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(token_type_e::Dotdotdot, tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Variable_Sequence,
		"Unexpected end of program after '...'."
	);

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC(logger::println, "Ensuring that the operator is the same...");
#endif

	if (tokens[TokenType{i}] != op) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Operator mismatch. Original is {}; found {}.",
			op,
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Variable_Sequence,
				 rule_e::Parse_Variable_Sequence},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 expected_token_error(op)},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(op, tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		};
	}
	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Variable_Sequence,
		std::format("Unexpected end of program after '{}'.", op)
	);

	/* ---------------------------------------------------------------------- */

	Result second_var_w = parse_subscripted_variable(tokens, i);
	if (result_is_match_error(second_var_w) or
		result_is_end_of_program(second_var_w)) {
		return append_error(
			std::move(second_var_w),
			rule_e::Parse_Variable_Sequence,
			error_e::Expected_Variable_Subscripted,
			"Error when parsing a subscripted variable.",
			i
		);
	}
	if (result_is_unmatched_rule(second_var_w)) {
		return MatchError{
			.rules = {rule_e::Parse_Variable_Sequence},
			.errors = {error_e::Expected_Variable_Subscripted},
			.messages = {"Expected to find a subscripted variable."},
			.program_token_numbers = {i}
		};
	}

#if defined DEBUG
	assert(result_is_matched_rule(second_var_w));
#endif

	auto second_var = std::move(std::get<MatchedRule>(second_var_w));
	i = second_var.next_token;

	auto var_seq = std::make_unique<VariableSequence>();
	var_seq->set_left_child(std::move(first_var.node));
	var_seq->set_right_child(std::move(second_var.node));

	auto operator_node = make_node(op);
	var_seq->set_operator(std::move(operator_node));

	/// TODO: Recall to write a semantic check that ensures correctness in
	/// the node that has just been constructed. Do not check correcntess
	/// in parsing.

	return MatchedRule{
		.node = std::move(var_seq), .next_token = i, .is_parenthesized = false
	};
}

[[nodiscard]] Result parse_simple_nested_variable_sequence(
	lexer::TokenVector& tokens, size_t i, Result&& res1_w
)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	// The format to be parsed from here onwards is
	// ')' op ... op '(' VARIABLE_SEQUENCE ')'
	// The parameter 'res1_w' contains a match for a variable sequence

	MatchedRule m1 = std::move(std::get<MatchedRule>(res1_w));

	i = m1.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		"Unexpected end of program after matching a variable sequence."
	);

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC2(
		logger::println,
		"Going to test existence of {}.",
		token_type_e::Parenthesis_Right
	);
#endif

	if (tokens[TokenType{i}] != token_type_e::Parenthesis_Right) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Found unexpected token '{}'.",
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Subscripted_Variable,
				 rule_e::Parse_Subscripted_Variable},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Parenthesis_Right},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(
					 token_type_e::Parenthesis_Right, tokens[TokenType{i}]
				 )},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format(
			"Unexpected end of program after '{}'.",
			token_type_e::Parenthesis_Right
		)
	);

	// the first inferred operator
	const auto op = tokens[TokenType{i}];

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC2(logger::println, "Found operator '{}'.", op);
#endif

	if (not is_operator_valid(op)) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(logger::println, "Operator {} is not valid", op);
#endif
		return MatchError{
			.rules =
				{rule_e::Parse_Variable_Sequence,
				 rule_e::Parse_Variable_Sequence},
			.errors =
				{error_e::Expected_Variable_Sequence_Valid_Operator,
				 unexpected_token_error(op)},
			.messages =
				{"Expected valid operator for variable sequence.",
				 found_unexpected_token(op)},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format("Unexpected end of program after token '{}'.", op)
	);

	if (tokens[TokenType{i}] != token_type_e::Dotdotdot) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Found unexpected token '{}'.",
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Subscripted_Variable,
				 rule_e::Parse_Subscripted_Variable},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Dotdotdot},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(token_type_e::Dotdotdot, tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format(
			"Unexpected end of program after '{}'.", token_type_e::Dotdotdot
		)
	);

	if (tokens[TokenType{i}] != op) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Found unexpected token '{}'.",
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Nested_Variable_Sequence,
				 rule_e::Parse_Nested_Variable_Sequence},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 expected_token_error(op)},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(op, tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format("Unexpected end of program after '{}'.", op)
	);

	if (tokens[TokenType{i}] != token_type_e::Parenthesis_Left) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Found unexpected token '{}'.",
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Subscripted_Variable,
				 rule_e::Parse_Subscripted_Variable},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Parenthesis_Left},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(
					 token_type_e::Parenthesis_Left, tokens[TokenType{i}]
				 )},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format(
			"Unexpected end of program after '{}'.",
			token_type_e::Parenthesis_Left
		)
	);

	Result res2_w = parse_variable_sequence(tokens, i);
	if (result_is_match_error(res2_w) or result_is_end_of_program(res2_w)) {
		return append_error(
			std::move(res2_w),
			rule_e::Parse_Nested_Variable_Sequence,
			error_e::Expected_Variable_Sequence,
			"Error when parsing a variable sequence.",
			i
		);
	}
	if (result_is_unmatched_rule(res2_w)) {
		return MatchError{
			.rules = {rule_e::Parse_Nested_Variable_Sequence},
			.errors = {error_e::Expected_Variable_Sequence},
			.messages = {"Expected variable sequence."},
			.program_token_numbers = {i}
		};
	}

	MatchedRule m2 = std::move(std::get<MatchedRule>(res2_w));

	i = m2.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		"Unexpected end of program after matching a variable sequence."
	);
	if (tokens[TokenType{i}] != token_type_e::Parenthesis_Right) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Found unexpected token '{}'.",
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Subscripted_Variable,
				 rule_e::Parse_Subscripted_Variable},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Parenthesis_Right},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(
					 token_type_e::Parenthesis_Right, tokens[TokenType{i}]
				 )},
			.program_token_numbers = {i, i}
		};
	}

	auto node = std::make_unique<ast::VariableSequenceNode>();
	node->set_left_child(std::move(m1.node));
	node->set_right_child(std::move(m2.node));
	node->set_operator(make_node(op));

	/// TODO: Recall to write a semantic check that ensures correctness in
	/// the nodes that have just been constructed. Do not check correcntess
	/// in parsing.

	return MatchedRule{
		.node = std::move(node), .next_token = i, .is_parenthesized = false
	};
}

[[nodiscard]] Result
parse_recursive_nested_variable_sequence(lexer::TokenVector& tokens, size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	// The format to be parsed from here onwards is
	// NESTED_VARIABLE_SEQUENCE(op) ')' op ... op '(' NESTED_VARIABLE_SEQUENCE(op) ')'
	// where the first '(' has already been parsed.

	Result res1_w = parse_nested_variable_sequence(tokens, i);
	if (result_is_match_error(res1_w) or result_is_end_of_program(res1_w)) {
		return append_error(
			std::move(res1_w),
			rule_e::Parse_Nested_Variable_Sequence,
			error_e::Expected_Nested_Variable_Sequence,
			"Error when parsing a nested variable sequence.",
			i
		);
	}
	if (result_is_unmatched_rule(res1_w)) {
		return MatchError{
			.rules = {rule_e::Parse_Subscripted_Variable},
			.errors = {error_e::Expected_Nested_Variable_Sequence},
			.messages = {"Expected a nested variable sequence."},
			.program_token_numbers = {i, i}
		};
	}

	MatchedRule m1 = std::move(std::get<MatchedRule>(res1_w));

	i = m1.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		"Unexpected end of program after matching a nested variable sequence."
	);
	if (tokens[TokenType{i}] != token_type_e::Parenthesis_Right) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Found unexpected token '{}'.",
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Subscripted_Variable,
				 rule_e::Parse_Subscripted_Variable},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Parenthesis_Right},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(
					 token_type_e::Parenthesis_Right, tokens[TokenType{i}]
				 )},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format(
			"Unexpected end of program after '{}'.",
			token_type_e::Parenthesis_Right
		)
	);

	const auto op = tokens[TokenType{i}];

	if (not is_operator_valid(op)) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(logger::println, "Operator {} is not valid", op);
#endif
		return MatchError{
			.rules =
				{rule_e::Parse_Variable_Sequence,
				 rule_e::Parse_Variable_Sequence},
			.errors =
				{error_e::Expected_Variable_Sequence_Valid_Operator,
				 unexpected_token_error(op)},
			.messages =
				{"Expected valid operator for variable sequence.",
				 found_unexpected_token(op)},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format("Unexpected end of program after '{}'.", op)
	);

	if (tokens[TokenType{i}] != token_type_e::Dotdotdot) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Found unexpected token '{}'.",
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Subscripted_Variable,
				 rule_e::Parse_Subscripted_Variable},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Dotdotdot},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(token_type_e::Dotdotdot, tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format(
			"Unexpected end of program after '{}'.", token_type_e::Dotdotdot
		)
	);

	if (tokens[TokenType{i}] != op) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Found unexpected token '{}'.",
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Subscripted_Variable,
				 rule_e::Parse_Subscripted_Variable},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 expected_token_error(op)},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(op, tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format(
			"Unexpected end of program after '{}'.", token_type_e::Dotdotdot
		)
	);

	if (tokens[TokenType{i}] != token_type_e::Parenthesis_Left) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Found unexpected token '{}'.",
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Subscripted_Variable,
				 rule_e::Parse_Subscripted_Variable},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Parenthesis_Left},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(
					 token_type_e::Parenthesis_Left, tokens[TokenType{i}]
				 )},
			.program_token_numbers = {i, i}
		};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format(
			"Unexpected end of program after '{}'.",
			token_type_e::Parenthesis_Left
		)
	);

	Result res2_w = parse_variable_sequence(tokens, i);
	if (result_is_match_error(res2_w) or result_is_end_of_program(res2_w)) {
		return append_error(
			std::move(res2_w),
			rule_e::Parse_Nested_Variable_Sequence,
			error_e::Expected_Nested_Variable_Sequence,
			"Error when parsing a nested variable sequence",
			i
		);
	}
	if (result_is_unmatched_rule(res2_w)) {
		return MatchError{
			.rules = {rule_e::Parse_Nested_Variable_Sequence},
			.errors = {error_e::Expected_Variable_Sequence},
			.messages = {"asdf"},
			.program_token_numbers = {i}
		};
	}

	MatchedRule m2 = std::move(std::get<MatchedRule>(res2_w));

	i = m2.next_token;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format("Unexpected end of program after '{}'.", op)
	);
	if (tokens[TokenType{i}] != token_type_e::Parenthesis_Right) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC2(
			logger::println,
			"Found unexpected token '{}'.",
			tokens[TokenType{i}]
		);
#endif

		return MatchError{
			.rules =
				{rule_e::Parse_Subscripted_Variable,
				 rule_e::Parse_Subscripted_Variable},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Parenthesis_Right},
			.messages =
				{found_unexpected_token(tokens[TokenType{i}]),
				 expected_token(
					 token_type_e::Parenthesis_Right, tokens[TokenType{i}]
				 )},
			.program_token_numbers = {i, i}
		};
	}

	auto node = std::make_unique<ast::VariableSequenceNode>();
	node->set_left_child(std::move(m1.node));
	node->set_right_child(std::move(m2.node));
	node->set_operator(make_node(op));

	/// TODO: check correctness of the variable sequences
	// ensure that m1 and m2 were constructed using the same operator

	return MatchedRule{
		.node = std::move(node), .next_token = i, .is_parenthesized = false
	};
}

Result parse_nested_variable_sequence(lexer::TokenVector& tokens, size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Nested_Variable_Sequence};
	}
	if (tokens[TokenType{i}] != token_type_e::Parenthesis_Left) {
		// this is not a nested variable sequence
		return UnmatchedRule{.rule = rule_e::Parse_Nested_Variable_Sequence};
	}

	++i;
	UNEXPECTED_END_OF_INPUT(
		rule_e::Parse_Nested_Variable_Sequence,
		std::format(
			"Unexpected end of program after '{}'.",
			token_type_e::Parenthesis_Left
		)
	);

	Result res1_w = parse_variable_sequence(tokens, i);
	if (result_is_match_error(res1_w) or result_is_end_of_program(res1_w)) {
		return append_error(
			std::move(res1_w),
			rule_e::Parse_Nested_Variable_Sequence,
			error_e::Expected_Nested_Variable_Sequence,
			"Error when parsing a nested variable sequence.",
			i
		);
	}
	if (result_is_unmatched_rule(res1_w)) {
#if defined ALE_LOGGING_MESSAGES
		ALE_PRINT_LOC(
			logger::println,
			"Could not match a variable sequence -> going to match a "
			"recursive-nested variable sequence."
		);
#endif

		// A variable sequence could not be matched. The format is
		// '(' NESTED_VARIABLE_SEQUENCE(op) ')' op ... op '(' NESTED_VARIABLE_SEQUENCE(op) ')'
		// where the first '(' has already been parsed.
		return parse_recursive_nested_variable_sequence(tokens, i);
	}

#if defined ALE_LOGGING_MESSAGES
	ALE_PRINT_LOC(
		logger::println,
		"Matched a variable sequence -> going to match a simple-nested "
		"variable sequence."
	);
#endif

	// A variable sequence has been matched. The format is
	// '(' VARIABLE_SEQUENCE(op) ')' op ... op '(' VARIABLE_SEQUENCE(op) ')'
	// where the first '(' has already been parsed.
	return parse_simple_nested_variable_sequence(tokens, i, std::move(res1_w));
}

} // namespace parser
} // namespace ale
