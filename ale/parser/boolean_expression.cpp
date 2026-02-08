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

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size()) {                                                  \
		return unexpected_end_of_program_error(                                \
			rule,                                                              \
			message,                                                           \
			tokens[lexer::TokenType{i - 1}],                                   \
			tokens[lexer::LineNum{i - 1}],                                     \
			i                                                                  \
		);                                                                     \
	}

#define ERROR_PARSING_BOOLEAN_EXPRESSION(type)                                 \
	"Error when parsing a Boolean expression (" type ")."

#define EXPECTED_BOOLEAN_EXPRESSION(type, token)                               \
	expected_after_token("boolean expression (" type ")", token)

[[nodiscard]] Result
parse_boolean_expression_1(lexer::TokenVector& tokens, size_t i);

/* -------------------------------------------------------------------------- */

using node = ast::Node;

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

[[nodiscard]] inline error_e
expected_var_sequence_error(const lexer::token_type_e t)
{
	switch (t) {
	case lexer::token_type_e::Op_Equal:
		return error_e::Expected_Variable_Sequence_Operator_Equal;
	case lexer::token_type_e::Op_Less_Than:
		return error_e::Expected_Variable_Sequence_Operator_Less_Than;
	case lexer::token_type_e::Op_Less_Equal:
		return error_e::Expected_Variable_Sequence_Operator_Less_Equal;
	case lexer::token_type_e::Op_Greater_Than:
		return error_e::Expected_Variable_Sequence_Operator_Greater_Than;
	case lexer::token_type_e::Op_Greater_Equal:
		return error_e::Expected_Variable_Sequence_Operator_Greater_Equal;
	default: return error_e::Unknown_Error;
	}
}

[[nodiscard]] std::unique_ptr<NAry> make_node(const lexer::token_type_e t)
{
	switch (t) {
	case lexer::token_type_e::Op_Equal:
		return std::make_unique<ComparisonEqual>();
	case lexer::token_type_e::Op_Not_Equal:
		return std::make_unique<ComparisonNotEqual>();
	case lexer::token_type_e::Op_Greater_Equal:
		return std::make_unique<ComparisonGreaterEqual>();
	case lexer::token_type_e::Op_Greater_Than:
		return std::make_unique<ComparisonGreaterThan>();
	case lexer::token_type_e::Op_Less_Equal:
		return std::make_unique<ComparisonLessEqual>();
	case lexer::token_type_e::Op_Less_Than:
		return std::make_unique<ComparisonLessThan>();
	case lexer::token_type_e::Op_Log_And: return std::make_unique<LogicalAnd>();
	case lexer::token_type_e::Op_Log_Or:  return std::make_unique<LogicalOr>();
	default:							  return nullptr;
	}
}

[[nodiscard]] Result
parse_boolean_expression_4_1(lexer::TokenVector& tokens, const size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean};
	}

	const auto check_operator =
		[&]<typename T>(const lexer::token_type_e& tt) -> Result
	{
		Result local_res_ = try_parse_variable_sequence(tokens, i, tt);
		if (result_is_match_error(local_res_)) {
			return append_error(
				std::move(std::get<MatchError>(local_res_)),
				rule_e::Parse_Expression_Boolean,
				expected_var_sequence_error(tt),
				std::format(
					"Error when parsing a variable sequence with operator "
					"'{}'.",
					tt
				),
				i
			);
		}
		if (result_is_matched_rule(local_res_)) {
			auto local_res = std::move(std::get<MatchedRule>(local_res_));
			std::unique_ptr<Comparison> op = std::make_unique<T>();
			op->push_node(std::move(local_res.node), true);
			return MatchedRule{
				.node = std::move(op),
				.next_token = local_res.next_token,
				.is_parenthesized = local_res.is_parenthesized
			};
		}
		return UnmatchedRule{.rule = rule_e::Parse_Expression_Boolean};
	};

	Result res = check_operator.operator()<ComparisonEqual>(
		lexer::token_type_e::Op_Equal
	);
	if (result_is_match_error(res)) {
		return res;
	}
	if (result_is_matched_rule(res)) {
		return std::move(std::get<MatchedRule>(res));
	}

	res = check_operator.operator()<ComparisonGreaterEqual>(
		lexer::token_type_e::Op_Greater_Equal
	);
	if (result_is_match_error(res)) {
		return res;
	}
	if (result_is_matched_rule(res)) {
		return std::move(std::get<MatchedRule>(res));
	}

	res = check_operator.operator()<ComparisonGreaterThan>(
		lexer::token_type_e::Op_Greater_Than
	);
	if (result_is_match_error(res)) {
		return res;
	}
	if (result_is_matched_rule(res)) {
		return std::move(std::get<MatchedRule>(res));
	}

	res = check_operator.operator()<ComparisonLessEqual>(
		lexer::token_type_e::Op_Less_Equal
	);
	if (result_is_match_error(res)) {
		return res;
	}
	if (result_is_matched_rule(res)) {
		return std::move(std::get<MatchedRule>(res));
	}

	res = check_operator.operator()<ComparisonLessThan>(
		lexer::token_type_e::Op_Less_Than
	);
	if (result_is_match_error(res)) {
		return res;
	}
	if (result_is_matched_rule(res)) {
		return std::move(std::get<MatchedRule>(res));
	}

	return parse_arithmetic_expression(tokens, i);
}

[[nodiscard]] Result
parse_boolean_expression_4(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean};
	}

	Result res_left_ = parse_boolean_expression_4_1(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_e::Parse_Expression_Boolean,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPRESSION("4_1"),
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return UnmatchedRule{.rule = rule_e::Parse_Expression_Boolean};
	}

	auto res_left = std::move(std::get<MatchedRule>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_e t)
	{
		return t == lexer::token_type_e::Op_Equal or
			   t == lexer::token_type_e::Op_Greater_Equal or
			   t == lexer::token_type_e::Op_Greater_Than or
			   t == lexer::token_type_e::Op_Less_Equal or
			   t == lexer::token_type_e::Op_Less_Than;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		Result res_right_ = parse_boolean_expression_4_1(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_e::Parse_Expression_Boolean,
				error_e::Expected_Expression_Boolean,
				ERROR_PARSING_BOOLEAN_EXPRESSION("4_1"),
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_e::Parse_Expression_Boolean},
				.errors = {error_e::Expected_Expression_Boolean},
				.messages = {EXPECTED_BOOLEAN_EXPRESSION(
					"4_1", tokens[lexer::TokenType{op_i}]
				)},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedRule>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<NAry> op = make_node(tokens[lexer::TokenType{op_i}]);

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(res_left.node), res_left.is_parenthesized);
			op->push_node(
				std::move(res_right.node), res_right.is_parenthesized
			);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(
				std::move(res_right.node), res_right.is_parenthesized
			);
		}
		parent = std::move(op);
	}

	return MatchedRule{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

[[nodiscard]] Result
parse_boolean_expression_3(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean};
	}

	Result res_left_ = parse_boolean_expression_4(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_e::Parse_Expression_Boolean,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPRESSION("4_1"),
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return UnmatchedRule{.rule = rule_e::Parse_Expression_Boolean};
	}

	auto res_left = std::move(std::get<MatchedRule>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_e t)
	{
		return t == lexer::token_type_e::Op_Not_Equal;
	};

	std::unique_ptr<NAry> parent;
	if (i < tokens.size() and is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		Result res_right_ = parse_boolean_expression_4(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_e::Parse_Expression_Boolean,
				error_e::Expected_Expression_Boolean,
				ERROR_PARSING_BOOLEAN_EXPRESSION("4_1"),
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_e::Parse_Expression_Boolean},
				.errors = {error_e::Expected_Expression_Boolean},
				.messages =
					{
						EXPECTED_BOOLEAN_EXPRESSION(
							"4_1", tokens[lexer::TokenType{op_i}]
						),
					},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedRule>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<NAry> op = make_node(tokens[lexer::TokenType{op_i}]);

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(res_left.node), res_left.is_parenthesized);
			op->push_node(
				std::move(res_right.node), res_right.is_parenthesized
			);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(
				std::move(res_right.node), res_right.is_parenthesized
			);
		}
		parent = std::move(op);
	}

	return MatchedRule{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

[[nodiscard]] Result
parse_boolean_expression_2_1(lexer::TokenVector& tokens, const size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean};
	}

	Result res_ =
		try_parse_variable_sequence(tokens, i, lexer::token_type_e::Op_Log_And);
	if (result_is_match_error(res_)) {
		return append_error(
			std::move(std::get<MatchError>(res_)),
			rule_e::Parse_Expression_Boolean,
			error_e::Expected_Variable_Sequence_Operator_And,
			"Error when parsing a variable sequence.",
			i
		);
	}
	if (result_is_matched_rule(res_)) {
		MatchedRule res = std::move(std::get<MatchedRule>(res_));
		std::unique_ptr<Logical> op = std::make_unique<LogicalAnd>();
		op->push_node(std::move(res.node), true);
		return MatchedRule{
			.node = std::move(op),
			.next_token = res.next_token,
			.is_parenthesized = res.is_parenthesized
		};
	}

	return parse_boolean_expression_3(tokens, i);
}

[[nodiscard]] Result
parse_boolean_expression_2(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean};
	}

	Result res_left_ = parse_boolean_expression_2_1(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_e::Parse_Expression_Boolean,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPRESSION("2_1"),
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return UnmatchedRule{.rule = rule_e::Parse_Expression_Boolean};
	}

	auto res_left = std::move(std::get<MatchedRule>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_e t)
	{
		return t == lexer::token_type_e::Op_Log_And;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		Result res_right_ = parse_boolean_expression_2_1(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_e::Parse_Expression_Boolean,
				error_e::Expected_Expression_Boolean,
				ERROR_PARSING_BOOLEAN_EXPRESSION("2_1"),
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_e::Parse_Expression_Boolean},
				.errors = {error_e::Expected_Expression_Boolean},
				.messages = {EXPECTED_BOOLEAN_EXPRESSION(
					"2_1", tokens[lexer::TokenType{op_i}]
				)},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedRule>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<NAry> op = make_node(tokens[lexer::TokenType{op_i}]);

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(res_left.node), res_left.is_parenthesized);
			op->push_node(
				std::move(res_right.node), res_right.is_parenthesized
			);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(
				std::move(res_right.node), res_right.is_parenthesized
			);
		}
		parent = std::move(op);
	}

	return MatchedRule{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

[[nodiscard]] Result
parse_boolean_expression_1_1(lexer::TokenVector& tokens, const size_t i)
{
	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Boolean};
	}

	Result res_ =
		try_parse_variable_sequence(tokens, i, lexer::token_type_e::Op_Log_Or);
	if (result_is_match_error(res_)) {
		return append_error(
			std::move(std::get<MatchError>(res_)),
			rule_e::Parse_Expression_Boolean,
			error_e::Expected_Variable_Sequence_Operator_Or,
			"Error when parsing a variable sequence.",
			i
		);
	}
	if (result_is_matched_rule(res_)) {
		MatchedRule res = std::move(std::get<MatchedRule>(res_));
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
	if (i == tokens.size()) {
		return UnmatchedRule{.rule = rule_e::Parse_Expression_Boolean};
	}

	Result res_left_ = parse_boolean_expression_1_1(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_e::Parse_If_Statement,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPRESSION("1_1"),
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return UnmatchedRule{.rule = rule_e::Parse_Expression_Boolean};
	}

	auto res_left = std::move(std::get<MatchedRule>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_e t)
	{
		return t == lexer::token_type_e::Op_Log_Or;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		Result res_right_ = parse_boolean_expression_1_1(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_e::Parse_Expression_Boolean,
				error_e::Expected_Expression_Boolean,
				ERROR_PARSING_BOOLEAN_EXPRESSION("1_1"),
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_e::Parse_Expression_Boolean},
				.errors = {error_e::Expected_Expression_Boolean},
				.messages = {EXPECTED_BOOLEAN_EXPRESSION(
					"1_1", tokens[lexer::TokenType{op_i}]
				)},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedRule>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<NAry> op = make_node(tokens[lexer::TokenType{op_i}]);

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(res_left.node), res_left.is_parenthesized);
			op->push_node(
				std::move(res_right.node), res_right.is_parenthesized
			);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(
				std::move(res_right.node), res_right.is_parenthesized
			);
		}
		parent = std::move(op);
	}

	return MatchedRule{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

Result parse_boolean_expression(lexer::TokenVector& tokens, const size_t i)
{
	return parse_boolean_expression_1(tokens, i);
}

} // namespace parser
} // namespace ale
