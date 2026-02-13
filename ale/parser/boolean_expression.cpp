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

#if defined ALE_LOGGING_MESSAGES
#include <ale/Logger.hpp>
#endif
#include <ale/lexer/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalOrNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/variable_sequence.hpp>
#include <ale/parser/utils/messages.hpp>

namespace ale {
namespace parser {

[[nodiscard]] Result
parse_boolean_expression_1(lexer::TokenVector& tokens, size_t i);

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e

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

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size()) {                                                  \
		return unexpected_end_of_program_error(                                \
			rule, message, tokens[TokenType{i - 1}], tokens[LineNum{i - 1}], i \
		);                                                                     \
	}

#define ERROR_PARSING_BOOLEAN_EXPRESSION(type)                                 \
	"Error when parsing a Boolean expression (" type ")."

#define EXPECTED_BOOLEAN_EXPRESSION(type, token)                               \
	expected_after_token("boolean expression (" type ")", token)

/* -------------------------------------------------------------------------- */

[[nodiscard]] inline error_e expected_var_sequence_error(const token_type_e t)
{
	switch (t) {
	case token_type_e::Op_Equal:
		return error_e::Expected_Variable_Sequence_Operator_Equal;
	case token_type_e::Op_Less_Than:
		return error_e::Expected_Variable_Sequence_Operator_Less_Than;
	case token_type_e::Op_Less_Equal:
		return error_e::Expected_Variable_Sequence_Operator_Less_Equal;
	case token_type_e::Op_Greater_Than:
		return error_e::Expected_Variable_Sequence_Operator_Greater_Than;
	case token_type_e::Op_Greater_Equal:
		return error_e::Expected_Variable_Sequence_Operator_Greater_Equal;
	default: return error_e::Unknown_Error;
	}
}

[[nodiscard]] std::unique_ptr<NAry> make_node(const token_type_e t)
{
	switch (t) {
	case token_type_e::Op_Equal: return std::make_unique<ComparisonEqual>();
	case token_type_e::Op_Not_Equal:
		return std::make_unique<ComparisonNotEqual>();
	case token_type_e::Op_Greater_Equal:
		return std::make_unique<ComparisonGreaterEqual>();
	case token_type_e::Op_Greater_Than:
		return std::make_unique<ComparisonGreaterThan>();
	case token_type_e::Op_Less_Equal:
		return std::make_unique<ComparisonLessEqual>();
	case token_type_e::Op_Less_Than:
		return std::make_unique<ComparisonLessThan>();
	case token_type_e::Op_Log_And: return std::make_unique<LogicalAnd>();
	case token_type_e::Op_Log_Or:  return std::make_unique<LogicalOr>();
	default:					   return nullptr;
	}
}

template <typename type_t>
[[nodiscard]] Result
check_op(lexer::TokenVector& tokens, const size_t i, const token_type_e& tt)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(ale::logger::println, i);
	logger::println("Trying operator '{}'.", tt);
#endif

	Result local_res_w = parse_variable_sequence(tokens, i, tt);
	if (result_is_match_error(local_res_w)) {
		return append_error(
			std::move(std::get<MatchError>(local_res_w)),
			rule_e::Parse_Expression_Boolean,
			expected_var_sequence_error(tt),
			std::format(
				"Error when parsing a variable sequence with operator '{}'.", tt
			),
			i
		);
	}
	if (result_is_matched_rule(local_res_w)) {
		auto local_res = std::move(std::get<MatchedRule>(local_res_w));
		std::unique_ptr<Comparison> op = std::make_unique<type_t>();
		op->push_node(std::move(local_res.node), true);
		return MatchedRule{
			.node = std::move(op),
			.next_token = local_res.next_token,
			.is_parenthesized = local_res.is_parenthesized
		};
	}
	return UnmatchedRule{.rule = rule_e::Parse_Expression_Boolean_4_1};
}

[[nodiscard]] Result
parse_boolean_expression_4_1(lexer::TokenVector& tokens, const size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(ale::logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_4_1};
	}

	Result res;

	res = check_op<ComparisonEqual>(tokens, i, token_type_e::Op_Equal);
	if (result_is_match_error(res) or result_is_matched_rule(res)) {
		return res;
	}

	res = check_op<ComparisonGreaterEqual>(
		tokens, i, token_type_e::Op_Greater_Equal
	);
	if (result_is_match_error(res) or result_is_matched_rule(res)) {
		return res;
	}

	res = check_op<ComparisonGreaterThan>(
		tokens, i, token_type_e::Op_Greater_Than
	);
	if (result_is_match_error(res) or result_is_matched_rule(res)) {
		return res;
	}

	res = check_op<ComparisonLessEqual>(tokens, i, token_type_e::Op_Less_Equal);
	if (result_is_match_error(res) or result_is_matched_rule(res)) {
		return res;
	}

	res = check_op<ComparisonLessThan>(tokens, i, token_type_e::Op_Less_Than);
	if (result_is_match_error(res) or result_is_matched_rule(res)) {
		return res;
	}

#if defined ALE_LOGGING_MESSAGES
	logger::println(
		"No comparison operator was matched. Trying arithmetic expression."
	);
#endif

	return parse_arithmetic_expression(tokens, i);
}

[[nodiscard]] Result
parse_boolean_expression_4(lexer::TokenVector& tokens, size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(ale::logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_4};
	}

	Result left_w = parse_boolean_expression_4_1(tokens, i);
	if (result_is_match_error(left_w) or result_is_end_of_program(left_w)) {
		return append_error(
			std::move(left_w),
			rule_e::Parse_Expression_Boolean_4,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPRESSION("4_1"),
			i
		);
	}
	if (result_is_unmatched_rule(left_w)) {
#if defined ALE_LOGGING_MESSAGES
		logger::println(
			"Higher-priority rule '{}' could not be matched.",
			rule_e::Parse_Expression_Boolean_4_1
		);
#endif
		return MatchError{
			.rules =
				{rule_e::Parse_Expression_Boolean_4_1,
				 rule_e::Parse_Expression_Boolean_4},
			.errors =
				{error_e::Unexpected_Token,
				 error_e::Expected_Expression_Boolean},
			.messages =
				{found_token(tokens[TokenType{i + 1}]),
				 EXPECTED_BOOLEAN_EXPRESSION("4_1", tokens[TokenType{i}])},
			.program_token_numbers = {i + 1, i}
		};
	}

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Op_Equal or
			   t == token_type_e::Op_Greater_Equal or
			   t == token_type_e::Op_Greater_Than or
			   t == token_type_e::Op_Less_Equal or
			   t == token_type_e::Op_Less_Than;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

#if defined ALE_LOGGING_MESSAGES
		logger::println(
			"Operator '{}' found at token {}.", tokens[TokenType{i}], i
		);
#endif

		Result right_w = parse_boolean_expression_4_1(tokens, i + 1);
		if (result_is_match_error(right_w) or
			result_is_end_of_program(right_w)) {
			return append_error(
				std::move(right_w),
				rule_e::Parse_Expression_Boolean_4,
				error_e::Expected_Expression_Boolean,
				ERROR_PARSING_BOOLEAN_EXPRESSION("4_1"),
				i
			);
		}
		if (result_is_unmatched_rule(right_w)) {
#if defined ALE_LOGGING_MESSAGES
			logger::println(
				"Higher-priority rule '{}' could not be matched. Error.",
				rule_e::Parse_Expression_Boolean_4_1
			);
#endif
			return MatchError{
				.rules =
					{rule_e::Parse_Expression_Boolean_4_1,
					 rule_e::Parse_Expression_Boolean_4},
				.errors =
					{error_e::Unexpected_Token,
					 error_e::Expected_Expression_Boolean},
				.messages =
					{found_token(tokens[TokenType{i + 1}]),
					 EXPECTED_BOOLEAN_EXPRESSION("4_1", tokens[TokenType{i}])},
				.program_token_numbers = {i + 1, i}
			};
		}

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

[[nodiscard]] Result
parse_boolean_expression_3(lexer::TokenVector& tokens, size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(ale::logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_3};
	}

	Result left_w = parse_boolean_expression_4(tokens, i);
	if (result_is_match_error(left_w) or result_is_end_of_program(left_w)) {
		return append_error(
			std::move(left_w),
			rule_e::Parse_Expression_Boolean_3,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPRESSION("4_1"),
			i
		);
	}
	if (result_is_unmatched_rule(left_w)) {
#if defined ALE_LOGGING_MESSAGES
		logger::println(
			"Higher-priority rule '{}' could not be matched.",
			rule_e::Parse_Expression_Boolean_4
		);
#endif
		return MatchError{
			.rules =
				{rule_e::Parse_Expression_Boolean_4,
				 rule_e::Parse_Expression_Boolean_3},
			.errors =
				{error_e::Unexpected_Token,
				 error_e::Expected_Expression_Boolean},
			.messages =
				{found_token(tokens[TokenType{i + 1}]),
				 EXPECTED_BOOLEAN_EXPRESSION("4", tokens[TokenType{i}])},
			.program_token_numbers = {i + 1, i}
		};
	}

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Op_Not_Equal;
	};

	std::unique_ptr<NAry> parent;
	if (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

#if defined ALE_LOGGING_MESSAGES
		logger::println(
			"Operator '{}' found at token {}.", tokens[TokenType{i}], i
		);
#endif

		Result right_w = parse_boolean_expression_4(tokens, i + 1);
		if (result_is_match_error(right_w) or
			result_is_end_of_program(right_w)) {
			return append_error(
				std::move(right_w),
				rule_e::Parse_Expression_Boolean_3,
				error_e::Expected_Expression_Boolean,
				ERROR_PARSING_BOOLEAN_EXPRESSION("4_1"),
				i
			);
		}
		if (result_is_unmatched_rule(right_w)) {
#if defined ALE_LOGGING_MESSAGES
			logger::println(
				"Higher-priority rule '{}' could not be matched.",
				rule_e::Parse_Expression_Boolean_4
			);
#endif
			return MatchError{
				.rules =
					{rule_e::Parse_Expression_Boolean_4,
					 rule_e::Parse_Expression_Boolean_3},
				.errors =
					{error_e::Unexpected_Token,
					 error_e::Expected_Expression_Boolean},
				.messages =
					{found_token(tokens[TokenType{i + 1}]),
					 EXPECTED_BOOLEAN_EXPRESSION("4", tokens[TokenType{i}])},
				.program_token_numbers = {i + 1, i}
			};
		}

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

[[nodiscard]] Result
parse_boolean_expression_2_1(lexer::TokenVector& tokens, const size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(ale::logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_2_1};
	}

	Result res_w = parse_variable_sequence(tokens, i, token_type_e::Op_Log_And);
	if (result_is_match_error(res_w) or result_is_end_of_program(res_w)) {
		return append_error(
			std::move(std::get<MatchError>(res_w)),
			rule_e::Parse_Expression_Boolean_2_1,
			error_e::Expected_Variable_Sequence_Operator_And,
			"Error when parsing a variable sequence.",
			i
		);
	}
	if (result_is_matched_rule(res_w)) {
		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		std::unique_ptr<Logical> op = std::make_unique<LogicalAnd>();
		op->push_node(std::move(res.node), true);
		return MatchedRule{
			.node = std::move(op),
			.next_token = res.next_token,
			.is_parenthesized = res.is_parenthesized
		};
	}

#if defined ALE_LOGGING_MESSAGES
	logger::println(
		"Variable sequence with operator '{}' could not be matched.",
		token_type_e::Op_Log_And
	);
#endif

	return parse_boolean_expression_3(tokens, i);
}

[[nodiscard]] Result
parse_boolean_expression_2(lexer::TokenVector& tokens, size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(ale::logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_2};
	}

	Result left_w = parse_boolean_expression_2_1(tokens, i);
	if (result_is_match_error(left_w) or result_is_end_of_program(left_w)) {
		return append_error(
			std::move(left_w),
			rule_e::Parse_Expression_Boolean_2,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPRESSION("2_1"),
			i
		);
	}
	if (result_is_unmatched_rule(left_w)) {
#if defined ALE_LOGGING_MESSAGES
		logger::println(
			"Higher-priority rule '{}' could not be matched.",
			rule_e::Parse_Expression_Boolean_2_1
		);
#endif
		return MatchError{
			.rules =
				{rule_e::Parse_Expression_Boolean_2_1,
				 rule_e::Parse_Expression_Boolean_2},
			.errors =
				{error_e::Unexpected_Token,
				 error_e::Expected_Expression_Boolean},
			.messages =
				{found_token(tokens[TokenType{i + 1}]),
				 EXPECTED_BOOLEAN_EXPRESSION("4", tokens[TokenType{i}])},
			.program_token_numbers = {i + 1, i}
		};
	}

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Op_Log_And;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

#if defined ALE_LOGGING_MESSAGES
		logger::println(
			"Operator '{}' found at token {}.", tokens[TokenType{i}], i
		);
#endif

		Result right_w = parse_boolean_expression_2_1(tokens, i + 1);
		if (result_is_match_error(right_w) or
			result_is_end_of_program(right_w)) {
			return append_error(
				std::move(right_w),
				rule_e::Parse_Expression_Boolean_2,
				error_e::Expected_Expression_Boolean,
				ERROR_PARSING_BOOLEAN_EXPRESSION("2_1"),
				i
			);
		}
		if (result_is_unmatched_rule(right_w)) {
#if defined ALE_LOGGING_MESSAGES
			logger::println(
				"Higher-priority rule '{}' could not be matched.",
				rule_e::Parse_Expression_Boolean_2_1
			);
#endif
			return MatchError{
				.rules =
					{rule_e::Parse_Expression_Boolean_2_1,
					 rule_e::Parse_Expression_Boolean_2},
				.errors =
					{error_e::Unexpected_Token,
					 error_e::Expected_Expression_Boolean},
				.messages =
					{found_token(tokens[TokenType{i + 1}]),
					 EXPECTED_BOOLEAN_EXPRESSION("2_1", tokens[TokenType{i}])},
				.program_token_numbers = {i + 1, i}
			};
		}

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

[[nodiscard]] Result
parse_boolean_expression_1_1(lexer::TokenVector& tokens, const size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(ale::logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_1_1};
	}

	Result res_w = parse_variable_sequence(tokens, i, token_type_e::Op_Log_Or);
	if (result_is_match_error(res_w) or result_is_end_of_program(res_w)) {
		return append_error(
			std::move(std::get<MatchError>(res_w)),
			rule_e::Parse_Expression_Boolean_1_1,
			error_e::Expected_Variable_Sequence_Operator_Or,
			"Error when parsing a variable sequence.",
			i
		);
	}
	if (result_is_matched_rule(res_w)) {
		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		std::unique_ptr<Logical> op = std::make_unique<LogicalOr>();
		op->push_node(std::move(res.node), true);
		return MatchedRule{
			.node = std::move(op),
			.next_token = res.next_token,
			.is_parenthesized = res.is_parenthesized
		};
	}

	return parse_boolean_expression_2(tokens, i);
}

[[nodiscard]] Result
parse_boolean_expression_1(lexer::TokenVector& tokens, size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(ale::logger::println, i);
#endif

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean_1};
	}

	Result left_w = parse_boolean_expression_1_1(tokens, i);
	if (result_is_match_error(left_w) or result_is_end_of_program(left_w)) {
		return append_error(
			std::move(left_w),
			rule_e::Parse_Expression_Boolean_1,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPRESSION("1_1"),
			i
		);
	}
	if (result_is_unmatched_rule(left_w)) {
#if defined ALE_LOGGING_MESSAGES
		logger::println(
			"Higher-priority rule '{}' could not be matched.",
			rule_e::Parse_Expression_Boolean_1_1
		);
#endif
		return MatchError{
			.rules =
				{rule_e::Parse_Expression_Boolean_1_1,
				 rule_e::Parse_Expression_Boolean_1},
			.errors =
				{error_e::Unexpected_Token,
				 error_e::Expected_Expression_Boolean},
			.messages =
				{found_token(tokens[TokenType{i + 1}]),
				 EXPECTED_BOOLEAN_EXPRESSION("1_1", tokens[TokenType{i}])},
			.program_token_numbers = {i + 1, i}
		};
	}

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Op_Log_Or;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

#if defined ALE_LOGGING_MESSAGES
		logger::println(
			"Operator '{}' found at token {}.", tokens[TokenType{i}], i
		);
#endif

		Result right_w = parse_boolean_expression_1_1(tokens, i + 1);
		if (result_is_match_error(right_w) or
			result_is_end_of_program(right_w)) {
			return append_error(
				std::move(right_w),
				rule_e::Parse_Expression_Boolean_1,
				error_e::Expected_Expression_Boolean,
				ERROR_PARSING_BOOLEAN_EXPRESSION("1_1"),
				i
			);
		}
		if (result_is_unmatched_rule(right_w)) {
#if defined ALE_LOGGING_MESSAGES
			logger::println(
				"Higher-priority rule '{}' could not be matched.",
				rule_e::Parse_Expression_Boolean_1_1
			);
#endif
			return MatchError{
				.rules =
					{rule_e::Parse_Expression_Boolean_1_1,
					 rule_e::Parse_Expression_Boolean_1},
				.errors =
					{error_e::Unexpected_Token,
					 error_e::Expected_Expression_Boolean},
				.messages =
					{found_token(tokens[TokenType{i + 1}]),
					 EXPECTED_BOOLEAN_EXPRESSION("1_1", tokens[TokenType{i}])},
				.program_token_numbers = {i + 1, i}
			};
		}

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

Result parse_boolean_expression(lexer::TokenVector& tokens, const size_t i)
{
#if defined ALE_LOGGING_MESSAGES
	ALE_ENTER_FUNCTION(ale::logger::println, i);
#endif

	return parse_boolean_expression_1(tokens, i);
}

} // namespace parser
} // namespace ale
