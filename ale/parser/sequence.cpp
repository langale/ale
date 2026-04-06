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
#include <ale/ast/binary_nodes/SequenceNode.hpp>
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
#include <ale/parser/utils/macros.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e

#define node_type_e ast::node_type_e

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
using VariableSequence = ast::SequenceNode;

/* -------------------------------------------------------------------------- */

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

ParseResult parse_sequence_nested(lexer::TokenVector& tokens, size_t i);

[[nodiscard]] static node_type_e get_operator_type(const token_type_e t)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, 0);
	ALE_PRINT_LOC2(logger::println, "Make node for operator {}.", t);

	switch (t) {
	case token_type_e::Equal:	  return node_type_e::Comparison_Equal;
	case token_type_e::Not_Equal: return node_type_e::Comparison_Not_Equal;
	case token_type_e::Greater_Equal:
		return node_type_e::Comparison_Greater_Equal;
	case token_type_e::Greater_Than:
		return node_type_e::Comparison_Greater_Than;
	case token_type_e::Less_Equal:	return node_type_e::Comparison_Less_Equal;
	case token_type_e::Less_Than:	return node_type_e::Comparison_Less_Than;
	case token_type_e::Logical_And: return node_type_e::Logical_And;
	case token_type_e::Logical_Or:	return node_type_e::Logical_Or;
	case token_type_e::Bitwise_And: return {};
	case token_type_e::Bitwise_Or:	return {};
	case token_type_e::Plus:		return node_type_e::Arithmetic_Addition;
	case token_type_e::Dash:		return node_type_e::Arithmetic_Subtraction;
	case token_type_e::Asterisk:	return node_type_e::Arithmetic_Multiplication;
	case token_type_e::Slash:		return node_type_e::Arithmetic_Division;
	case token_type_e::Caret:		return node_type_e::Arithmetic_Exponentiation;
	case token_type_e::Percentage:	return node_type_e::Arithmetic_Modulus;
	case token_type_e::Comma:		return node_type_e::Comma_Separated_Group;
	default:						return {};
	}
}

/* -------------------------------------------------------------------------- */

[[nodiscard]] ParseResult
parse_sequence_nested_d(lexer::TokenVector& tokens, size_t i, const size_t d);

/* -------------------------------------------------------------------------- */

[[nodiscard]] ParseResult
parse_sequence_d(lexer::TokenVector& tokens, size_t i, const size_t d)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Sequence);
	}
	if (tokens[TokenType{i}] != token_type_e::Identifier) {
		// this is not a variable sequence
		return make_unmatched_rule(rule_e::Parse_Sequence);
	}

	/* ---------------------------------------------------------------------- */
	// parse subscripted variable

	ParseResult first_var_w = parse_variable_literal_subscripted(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		first_var_w,
		rule_e::Parse_Sequence,
		error_e::Expected_Variable_Literal_Subscripted,
		"Error when parsing a subscripted variable."
	);
	if (result_is_unmatched_rule(first_var_w)) {
		return make_unmatched_rule(rule_e::Parse_Sequence);
	}

#if defined DEBUG
	assert(result_is_matched_rule(first_var_w));
#endif

	auto first_var = std::move(std::get<MatchedRule>(first_var_w));
	i = first_var.next_token;
	if (i == tokens.size()) {
		return UnmatchedRule{.rule = rule_e::Parse_Sequence};
	}

	/* ---------------------------------------------------------------------- */
	// parse:  op '...' op

	const auto op = tokens[TokenType{i}];

	ALE_PRINT_LOC2(
		logger::println, "Found operator {} for variable sequence.", op
	);

	++i;
	if (i == tokens.size()) {
		return make_unmatched_rule(rule_e::Parse_Sequence);
	}

	ALE_EXPECT_TOKEN(
		logger::println, token_type_e::Dotdotdot, rule_e::Parse_Sequence
	);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence,
		"Unexpected end of program after '...'."
	);

	ALE_PRINT_LOC(logger::println, "Ensuring that the operator is the same...");

	ALE_ENFORCE_TOKEN(logger::println, op, rule_e::Parse_Sequence);

	if (not is_operator_valid(op)) {
		ALE_PRINT_LOC2(logger::println, "Operator '{}' is not valid.", op);
		return make_match_error(
			std::vector{rule_e::Parse_Sequence, rule_e::Parse_Sequence},
			std::vector{
				error_e::Expected_Sequence_Valid_Operator,
				unexpected_token_error(op)
			},
			std::vector<std::string>{
				"Expected valid operator for variable sequence.",
				msg_found_unexpected_token_t(op)
			},
			std::vector{i, i}
		);
	}

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence,
		std::format("Unexpected end of program after '{}'.", op)
	);

	/* ---------------------------------------------------------------------- */

	ParseResult second_var_w = parse_variable_literal_subscripted(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		second_var_w,
		rule_e::Parse_Sequence,
		error_e::Expected_Variable_Literal_Subscripted,
		"Error when parsing a subscripted variable."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		second_var_w,
		rule_e::Parse_Variable_Literal_Subscripted,
		std::vector{rule_e::Parse_Sequence},
		std::vector{error_e::Expected_Variable_Literal_Subscripted},
		std::vector<std::string>{"Expected to find a subscripted variable."},
		std::vector{i}
	);

#if defined DEBUG
	assert(result_is_matched_rule(second_var_w));
#endif

	auto second_var = std::move(std::get<MatchedRule>(second_var_w));
	i = second_var.next_token;

	auto seq = std::make_unique<VariableSequence>();
	seq->set_left_child(std::move(first_var.node));
	seq->set_right_child(std::move(second_var.node));

	seq->set_operator_type(get_operator_type(op));
	seq->set_depth(d);

	/// TODO: Recall to write a semantic check that ensures correctness in
	/// the node that has just been constructed. Do not check correcntess
	/// in parsing.

	return make_matched_rule(std::move(seq), i, false);
}

[[nodiscard]] ParseResult parse_sequence_nested_simple(
	lexer::TokenVector& tokens, size_t i, const size_t d, ParseResult&& res1_w
)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	// The format to be parsed from here onwards is
	// ']' op ... op '[' VARIABLE_SEQUENCE ']'
	// The parameter 'res1_w' contains a match for a variable sequence

	MatchedRule m1 = std::move(std::get<MatchedRule>(res1_w));

	i = m1.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		"Unexpected end of program after matching a variable sequence."
	);

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Square_Bracket_Right,
		rule_e::Parse_Sequence
	);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format(
			"Unexpected end of program after '{}'.",
			token_type_e::Square_Bracket_Right
		)
	);

	// the first inferred operator
	const auto op = tokens[TokenType{i}];

	ALE_PRINT_LOC2(logger::println, "Found operator '{}'.", op);

	if (not is_operator_valid(op)) {
		ALE_PRINT_LOC2(logger::println, "Operator '{}' is not valid.", op);
		return make_match_error(
			std::vector{rule_e::Parse_Sequence, rule_e::Parse_Sequence},
			std::vector{
				error_e::Expected_Sequence_Valid_Operator,
				unexpected_token_error(op)
			},
			std::vector<std::string>{
				"Expected valid operator for variable sequence.",
				msg_found_unexpected_token_t(op)
			},
			std::vector{i, i}
		);
	}

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format("Unexpected end of program after token '{}'.", op)
	);

	ALE_ENFORCE_TOKEN(
		logger::println, token_type_e::Dotdotdot, rule_e::Parse_Sequence
	);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format(
			"Unexpected end of program after '{}'.", token_type_e::Dotdotdot
		)
	);

	ALE_ENFORCE_TOKEN(logger::println, op, rule_e::Parse_Sequence);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format("Unexpected end of program after '{}'.", op)
	);

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Square_Bracket_Left,
		rule_e::Parse_Sequence
	);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format(
			"Unexpected end of program after '{}'.",
			token_type_e::Square_Bracket_Left
		)
	);

	ParseResult res2_w = parse_sequence_d(tokens, i, d + 1);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res2_w,
		rule_e::Parse_Sequence_Nested,
		error_e::Expected_Sequence,
		"Error when parsing a variable sequence."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		res2_w,
		rule_e::Parse_Sequence,
		std::vector{rule_e::Parse_Sequence_Nested},
		std::vector{error_e::Expected_Sequence},
		std::vector<std::string>{"Expected variable sequence."},
		std::vector{i}
	);

	MatchedRule m2 = std::move(std::get<MatchedRule>(res2_w));

	i = m2.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		"Unexpected end of program after matching a variable sequence."
	);

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Square_Bracket_Right,
		rule_e::Parse_Sequence
	);

	auto seq = std::make_unique<ast::SequenceNode>();
	seq->set_left_child(std::move(m1.node));
	seq->set_right_child(std::move(m2.node));

	seq->set_operator_type(get_operator_type(op));
	seq->set_depth(d);

	/// TODO: Recall to write a semantic check that ensures correctness in
	/// the nodes that have just been constructed. Do not check correcntess
	/// in parsing.

	return make_matched_rule(std::move(seq), i + 1, false);
}

[[nodiscard]] ParseResult
parse_sequence_nested_recursive(lexer::TokenVector& tokens, size_t i, size_t d)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	// The format to be parsed from here onwards is
	// NESTED_VARIABLE_SEQUENCE(op) ')' op ... op '(' NESTED_VARIABLE_SEQUENCE(op) ')'
	// where the first '(' has already been parsed.

	ParseResult res1_w = parse_sequence_nested_d(tokens, i, d + 1);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res1_w,
		rule_e::Parse_Sequence_Nested,
		error_e::Expected_Sequence_Nested,
		"Error when parsing a nested variable sequence."
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		res1_w,
		rule_e::Parse_Sequence_Nested,
		std::vector{rule_e::Parse_Variable_Literal_Subscripted},
		std::vector{error_e::Expected_Sequence_Nested},
		std::vector<std::string>{"Expected a nested variable sequence."},
		std::vector{i, i}
	);

	MatchedRule m1 = std::move(std::get<MatchedRule>(res1_w));

	i = m1.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		"Unexpected end of program after matching a nested variable sequence."
	);

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Square_Bracket_Right,
		rule_e::Parse_Sequence
	);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format(
			"Unexpected end of program after '{}'.",
			token_type_e::Square_Bracket_Right
		)
	);

	const auto op = tokens[TokenType{i}];

	if (not is_operator_valid(op)) {
		ALE_PRINT_LOC2(logger::println, "Operator '{}' is not valid.", op);
		return make_match_error(
			std::vector{rule_e::Parse_Sequence, rule_e::Parse_Sequence},
			std::vector{
				error_e::Expected_Sequence_Valid_Operator,
				unexpected_token_error(op)
			},
			std::vector<std::string>{
				"Expected valid operator for variable sequence.",
				msg_found_unexpected_token_t(op)
			},
			std::vector{i, i}
		);
	}

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format("Unexpected end of program after '{}'.", op)
	);

	ALE_ENFORCE_TOKEN(
		logger::println, token_type_e::Dotdotdot, rule_e::Parse_Sequence
	);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format(
			"Unexpected end of program after '{}'.", token_type_e::Dotdotdot
		)
	);

	ALE_ENFORCE_TOKEN(logger::println, op, rule_e::Parse_Sequence);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format(
			"Unexpected end of program after '{}'.", token_type_e::Dotdotdot
		)
	);

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Square_Bracket_Left,
		rule_e::Parse_Sequence
	);

	++i;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format(
			"Unexpected end of program after '{}'.",
			token_type_e::Parenthesis_Left
		)
	);

	ParseResult res2_w = parse_sequence_nested_d(tokens, i, d + 1);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res2_w,
		rule_e::Parse_Sequence_Nested,
		error_e::Expected_Sequence_Nested,
		"Error when parsing a nested variable sequence"
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		res2_w,
		rule_e::Parse_Sequence,
		std::vector{rule_e::Parse_Sequence_Nested},
		std::vector{error_e::Expected_Sequence},
		std::vector<std::string>{"asdf"},
		std::vector{i}
	);

	MatchedRule m2 = std::move(std::get<MatchedRule>(res2_w));

	i = m2.next_token;
	ALE_UNEXPECTED_END_OF_INPUT(
		logger::println,
		rule_e::Parse_Sequence_Nested,
		std::format("Unexpected end of program after '{}'.", op)
	);

	ALE_ENFORCE_TOKEN(
		logger::println,
		token_type_e::Square_Bracket_Right,
		rule_e::Parse_Sequence
	);

	auto seq = std::make_unique<ast::SequenceNode>();
	seq->set_left_child(std::move(m1.node));
	seq->set_right_child(std::move(m2.node));

	seq->set_operator_type(get_operator_type(op));
	seq->set_depth(d);

	/// TODO: check correctness of the variable sequences
	// ensure that m1 and m2 were constructed using the same operator

	return make_matched_rule(std::move(seq), i, false);
}

ParseResult
parse_sequence_nested_d(lexer::TokenVector& tokens, size_t i, const size_t d)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Sequence_Nested);
	}
	if (tokens[TokenType{i}] != token_type_e::Square_Bracket_Left) {
		// this is not a nested variable sequence
		ALE_PRINT_LOC2(
			logger::println,
			"The sequence does not start with {}. It starts with {}.",
			token_type_e::Square_Bracket_Left,
			tokens[TokenType{i}]
		);
		return make_unmatched_rule(rule_e::Parse_Sequence_Nested);
	}

	++i;
	if (i == tokens.size()) {
		return make_unmatched_rule(rule_e::Parse_Sequence);
	}

	ParseResult res1_w = parse_sequence_d(tokens, i, d + 1);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res1_w,
		rule_e::Parse_Sequence_Nested,
		error_e::Expected_Sequence_Nested,
		"Error when parsing a nested variable sequence."
	);

	if (result_is_unmatched_rule(res1_w)) {
		ALE_PRINT_LOC(
			logger::println,
			"Could not match a variable sequence -> going to match a "
			"recursive-nested variable sequence."
		);

		// A variable sequence could not be matched. The format is
		// '[' NESTED_VARIABLE_SEQUENCE(op) ']' op ... op '[' NESTED_VARIABLE_SEQUENCE(op) ']'
		// where the first '[' has already been parsed.
		return parse_sequence_nested_recursive(tokens, i, d);
	}

	ALE_PRINT_LOC(
		logger::println,
		"Matched a variable sequence -> going to match a simple-nested "
		"variable sequence."
	);
	// A variable sequence has been matched. The format is
	// '[' VARIABLE_SEQUENCE(op) ']' op ... op '[' VARIABLE_SEQUENCE(op) ']'
	// where the first '[' has already been parsed.
	return parse_sequence_nested_simple(tokens, i, d, std::move(res1_w));
}

// -----------------------------------------------------------------------------

ParseResult parse_sequence(lexer::TokenVector& tokens, const size_t i)
{
	return parse_sequence_d(tokens, i, 0);
}

ParseResult parse_sequence_nested(lexer::TokenVector& tokens, const size_t i)
{
	return parse_sequence_nested_d(tokens, i, 0);
}

} // namespace parser
} // namespace ale
