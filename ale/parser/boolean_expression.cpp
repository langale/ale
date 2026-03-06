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
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalOrNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/sequence.hpp>
#include <ale/parser/compounds.hpp>
#include <ale/parser/utils/messages.hpp>
#include <ale/parser/utils/unexpected_token.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e
#define node_type_e ast::node_type_e

/* -------------------------------------------------------------------------- */

using Node = ast::Node;

using NAry = ast::NAryNode;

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

/* -------------------------------------------------------------------------- */

#define ERROR_PARSING_BOOLEAN_EXPR(type)                                       \
	"Error when parsing a Boolean expression (" type ")."

#define EXPECTED_BOOLEAN_EXPR(type, token)                                     \
	msg_expected_x_after_token_t("boolean expression (" type ")", token)

/* -------------------------------------------------------------------------- */

[[nodiscard]] static std::unique_ptr<NAry> make_node(const token_type_e t)
{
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
	default:						return nullptr;
	}
}

[[nodiscard]] static ParseResult
parse_boolean_expression_3_1(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_3_1};
	}

	ALE_PRINT_LOC(logger::println, "Try matching a sequence type.");
	ParseResult res_w = parse_sequence_types(tokens, i);
	ALE_PRINT_LOC(logger::println, "After trying to match a sequence type.");

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res_w,
		rule_e::Parse_Expression_Boolean_3_1,
		error_e::Expected_Expression_Boolean,
		"Error when parsing a sequence."
	);

	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(logger::println, "Sequence matched.");

		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		const auto n =
			dynamic_cast<const ast::SequenceNode * const>(res.node.get());
#if defined DEBUG
		assert(n != nullptr);
#endif

		if (n->get_operator() != nullptr) {
			const auto op_type = n->get_operator()->get_node_type();
			ALE_PRINT_LOC2(logger::println, "Operator type: {}.", op_type);

			const bool is_valid =
				op_type == node_type_e::Comparison_Equal or
				op_type == node_type_e::Comparison_Not_Equal or
				op_type == node_type_e::Comparison_Less_Equal or
				op_type == node_type_e::Comparison_Less_Than or
				op_type == node_type_e::Comparison_Greater_Equal or
				op_type == node_type_e::Comparison_Greater_Than;

			if (is_valid) {
				return MatchedRule{
					.node = std::move(res.node),
					.next_token = res.next_token,
					.is_parenthesized = res.is_parenthesized
				};
			}
		}
	}

	ALE_PRINT_LOC(
		logger::println,
		"Could not match a sequence. Trying arithmetic expression."
	);
	return parse_arithmetic_expression(tokens, i);
}

[[nodiscard]] static ParseResult
parse_boolean_expression_3(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_3};
	}

	ParseResult left_w = parse_boolean_expression_3_1(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Boolean_3,
		error_e::Expected_Expression_Boolean,
		ERROR_PARSING_BOOLEAN_EXPR("4_1")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Boolean_3_1,
		MatchError{
			.rules = {rule_e::Parse_Expression_Boolean_3},
			.errors = {error_e::Expected_Expression_Boolean},
			.messages = {EXPECTED_BOOLEAN_EXPR("4_1", tokens[TokenType{i}])},
			.program_token_numbers = {i}
		}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Equal or t == token_type_e::Not_Equal or
			   t == token_type_e::Greater_Equal or
			   t == token_type_e::Greater_Than or
			   t == token_type_e::Less_Equal or t == token_type_e::Less_Than;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

		ALE_PRINT_LOC2(
			logger::println,
			"Operator '{}' found at token {}.",
			tokens[TokenType{i}],
			i
		);
		ParseResult right_w = parse_boolean_expression_3_1(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Boolean_3,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPR("4_1")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Boolean_3_1,
			MatchError{
				.rules = {rule_e::Parse_Expression_Boolean_3},
				.errors = {error_e::Expected_Expression_Boolean},
				.messages =
					{EXPECTED_BOOLEAN_EXPR("4_1", tokens[TokenType{i}])},
				.program_token_numbers = {i}
			}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		i = right.next_token;

		std::unique_ptr<NAry> op = make_node(tokens[TokenType{op_i}]);

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(left.node), left.is_parenthesized);
			op->push_node(std::move(right.node), right.is_parenthesized);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(std::move(right.node), right.is_parenthesized);
		}
		parent = std::move(op);
	}

	return MatchedRule{
		.node = (parent == nullptr ? std::move(left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized = (parent == nullptr ? left.is_parenthesized : false)
	};
}

[[nodiscard]] static ParseResult
parse_boolean_expression_2_1(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_2_1};
	}

	ALE_PRINT_LOC(logger::println, "Try matching a sequence type.");
	ParseResult res_w = parse_sequence_types(tokens, i);
	ALE_PRINT_LOC(logger::println, "After trying to match a sequence type.");

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res_w,
		rule_e::Parse_Expression_Boolean_2_1,
		error_e::Expected_Sequence_And,
		"Error when parsing a sequence."
	);

	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(logger::println, "Sequence matched.");

		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		const auto n =
			dynamic_cast<const ast::SequenceNode * const>(res.node.get());
#if defined DEBUG
		assert(n != nullptr);
#endif

		if (n->get_operator() != nullptr) {
			const auto op_type = n->get_operator()->get_node_type();
			ALE_PRINT_LOC2(logger::println, "Operator type: {}.", op_type);
			if (op_type == node_type_e::Logical_And) {
				return MatchedRule{
					.node = std::move(res.node),
					.next_token = res.next_token,
					.is_parenthesized = res.is_parenthesized
				};
			}
		}
	}

	ALE_PRINT_LOC2(
		logger::println,
		"Could not match variable sequence with operator '{}'.",
		token_type_e::Logical_And
	);
	return parse_boolean_expression_3(tokens, i);
}

[[nodiscard]] static ParseResult
parse_boolean_expression_2(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_2};
	}

	ParseResult left_w = parse_boolean_expression_2_1(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Boolean_2,
		error_e::Expected_Expression_Boolean,
		ERROR_PARSING_BOOLEAN_EXPR("2_1")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Boolean_2_1,
		MatchError{
			.rules = {rule_e::Parse_Expression_Boolean_2},
			.errors = {error_e::Expected_Expression_Boolean},
			.messages = {EXPECTED_BOOLEAN_EXPR("4", tokens[TokenType{i}])},
			.program_token_numbers = {i}
		}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Logical_And;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

		ALE_PRINT_LOC2(
			logger::println,
			"Operator '{}' found at token {}.",
			tokens[TokenType{i}],
			i
		);
		ParseResult right_w = parse_boolean_expression_2_1(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Boolean_2,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPR("2_1")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Boolean_2_1,
			MatchError{
				.rules = {rule_e::Parse_Expression_Boolean_2},
				.errors = {error_e::Expected_Expression_Boolean},
				.messages =
					{EXPECTED_BOOLEAN_EXPR("2_1", tokens[TokenType{i}])},
				.program_token_numbers = {i}
			}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		i = right.next_token;

		std::unique_ptr<NAry> op = make_node(tokens[TokenType{op_i}]);

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(left.node), left.is_parenthesized);
			op->push_node(std::move(right.node), right.is_parenthesized);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(std::move(right.node), right.is_parenthesized);
		}
		parent = std::move(op);
	}

	return MatchedRule{
		.node = (parent == nullptr ? std::move(left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized = (parent == nullptr ? left.is_parenthesized : false)
	};
}

[[nodiscard]] static ParseResult
parse_boolean_expression_1_1(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_1_1};
	}

	ALE_PRINT_LOC(logger::println, "Try matching a sequence type.");
	ParseResult res_w = parse_sequence_types(tokens, i);
	ALE_PRINT_LOC(logger::println, "After trying to match a sequence type.");

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		res_w,
		rule_e::Parse_Expression_Boolean_1_1,
		error_e::Expected_Sequence_And,
		"Error when parsing a sequence."
	);

	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(logger::println, "Sequence matched.");

		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		const auto n =
			dynamic_cast<const ast::SequenceNode * const>(res.node.get());
#if defined DEBUG
		assert(n != nullptr);
#endif

		if (n->get_operator() != nullptr) {
			const auto op_type = n->get_operator()->get_node_type();
			ALE_PRINT_LOC2(logger::println, "Operator type: {}.", op_type);
			if (op_type == node_type_e::Logical_Or) {
				return MatchedRule{
					.node = std::move(res.node),
					.next_token = res.next_token,
					.is_parenthesized = res.is_parenthesized
				};
			}
		}
	}

	ALE_PRINT_LOC2(
		logger::println,
		"Could not match variable sequence with operator '{}'.",
		token_type_e::Logical_Or
	);
	return parse_boolean_expression_2(tokens, i);
}

[[nodiscard]] static ParseResult
parse_boolean_expression_1(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_1};
	}

	ALE_PRINT_LOC(logger::println, "Try matching a Boolean expression.");

	ParseResult left_w = parse_boolean_expression_1_1(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Boolean_1,
		error_e::Expected_Expression_Boolean,
		ERROR_PARSING_BOOLEAN_EXPR("1_1")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		left_w,
		"",
		MatchError{
			.rules = {rule_e::Parse_Expression_Boolean_1},
			.errors = {error_e::Expected_Expression_Boolean},
			.messages = {EXPECTED_BOOLEAN_EXPR("1_1", tokens[TokenType{i}])},
			.program_token_numbers = {i}
		}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Logical_Or;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

		ALE_PRINT_LOC2(
			logger::println,
			"Operator '{}' found at token {}.",
			tokens[TokenType{i}],
			i
		);
		ParseResult right_w = parse_boolean_expression_1_1(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Boolean_1,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPR("1_1")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Boolean_1_1,
			MatchError{
				.rules = {rule_e::Parse_Expression_Boolean_1},
				.errors = {error_e::Expected_Expression_Boolean},
				.messages =
					{EXPECTED_BOOLEAN_EXPR("1_1", tokens[TokenType{i}])},
				.program_token_numbers = {i}
			}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		i = right.next_token;

		std::unique_ptr<NAry> op = make_node(tokens[TokenType{op_i}]);

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(left.node), left.is_parenthesized);
			op->push_node(std::move(right.node), right.is_parenthesized);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(std::move(right.node), right.is_parenthesized);
		}
		parent = std::move(op);
	}

	return MatchedRule{
		.node = (parent == nullptr ? std::move(left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized = (parent == nullptr ? left.is_parenthesized : false)
	};
}

ParseResult parse_boolean_expression(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);
	return parse_boolean_expression_1(tokens, i);
}

} // namespace parser
} // namespace ale
