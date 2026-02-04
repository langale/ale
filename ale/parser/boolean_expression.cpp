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

#include <ale/lexer/token_type.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/variable_sequence.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalOrNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>

namespace ale {
namespace parser {

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size<lexer::Token>()) {                                    \
		return unexpected_end_of_program_error(                                \
			rule,                                                              \
			message,                                                           \
			tokens[lexer::TokenType{i - 1}],                                   \
			tokens[lexer::LineNum{i - 1}],                                     \
			i                                                                  \
		);                                                                     \
	}

[[nodiscard]] result
parse_boolean_expression_1(lexer::TokenVector& tokens, size_t i);

/* -------------------------------------------------------------------------- */

typedef ast::Node node;

typedef ast::NAryNode n_ary;

typedef ast::LogicalNode logical;
typedef ast::LogicalOrNode logical_or;
typedef ast::LogicalAndNode logical_and;

typedef ast::ComparisonNode comparison;
typedef ast::ComparisonEqualNode comparison_equal;
typedef ast::ComparisonNotEqualNode comparison_not_equal;
typedef ast::ComparisonGreaterEqualNode comparison_greater_equal;
typedef ast::ComparisonGreaterThanNode comparison_greater_than;
typedef ast::ComparisonLessEqualNode comparison_less_equal;
typedef ast::ComparisonLessThanNode comparison_less_than;

/* -------------------------------------------------------------------------- */

[[nodiscard]] result
parse_boolean_expression_4_1(lexer::TokenVector& tokens, const size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	const auto check_operator =
		[&]<typename T>(const lexer::token_type_t& tt) -> result
	{
		result local_res_ = try_parse_variable_sequence(tokens, i, tt);
		if (result_is_match_error(local_res_)) {
			return append_error(
				std::move(std::get<MatchError>(local_res_)),
				rule_t::Parse_Expression_Boolean,
				error_t::Expected_Expression_Boolean,
				std::format(
					"Expected variable sequence with operator '{}'.",
					lexer::token_type_to_string(tt)
				),
				i
			);
		}
		if (result_is_matched_node(local_res_)) {
			auto local_res = std::move(std::get<MatchedNode>(local_res_));
			std::unique_ptr<comparison> op = std::make_unique<T>();
			op->push_node(std::move(local_res.node), true);
			return MatchedNode{
				.node = std::move(op),
				.next_token = local_res.next_token,
				.is_parenthesized = local_res.is_parenthesized
			};
		}
		return UnmatchedRule{};
	};

	result res = check_operator.operator()<comparison_equal>(
		lexer::token_type_t::Op_Equal
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<MatchError>(res)),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<MatchedNode>(res));
	}

	res = check_operator.operator()<comparison_not_equal>(
		lexer::token_type_t::Op_Not_Equal
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<MatchError>(res)),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<MatchedNode>(res));
	}

	res = check_operator.operator()<comparison_greater_equal>(
		lexer::token_type_t::Op_Greater_Equal
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<MatchError>(res)),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<MatchedNode>(res));
	}

	res = check_operator.operator()<comparison_greater_than>(
		lexer::token_type_t::Op_Greater_Than
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<MatchError>(res)),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<MatchedNode>(res));
	}

	res = check_operator.operator()<comparison_less_equal>(
		lexer::token_type_t::Op_Less_Equal
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<MatchError>(res)),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<MatchedNode>(res));
	}

	res = check_operator.operator()<comparison_less_than>(
		lexer::token_type_t::Op_Less_Than
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<MatchError>(res)),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<MatchedNode>(res));
	}

	return parse_arithmetic_expression(tokens, i);
}

[[nodiscard]] result
parse_boolean_expression_4(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return UnmatchedRule{};
	}

	result res_left_ = parse_boolean_expression_4_1(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return UnmatchedRule{};
	}

	auto res_left = std::move(std::get<MatchedNode>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_t t)
	{
		return t == lexer::token_type_t::Op_Equal or
			   t == lexer::token_type_t::Op_Greater_Equal or
			   t == lexer::token_type_t::Op_Greater_Than or
			   t == lexer::token_type_t::Op_Less_Equal or
			   t == lexer::token_type_t::Op_Less_Than;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.size<lexer::Token>() and
		   is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_boolean_expression_4_1(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_t::Parse_Expression_Boolean,
				error_t::Expected_Expression_Boolean,
				"Expected boolean expression (3).",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Boolean},
				.errors = {error_t::Expected_Expression_Boolean},
				.messages = {"Expected boolean expression (4)."},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedNode>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<n_ary> op;
		if (tokens[lexer::TokenType{op_i}] == lexer::token_type_t::Op_Equal) {
			op = std::make_unique<comparison_equal>();
		}
		else if (tokens[lexer::TokenType{op_i}] ==
				 lexer::token_type_t::Op_Greater_Equal) {
			op = std::make_unique<comparison_greater_equal>();
		}
		else if (tokens[lexer::TokenType{op_i}] ==
				 lexer::token_type_t::Op_Greater_Than) {
			op = std::make_unique<comparison_greater_than>();
		}
		else if (tokens[lexer::TokenType{op_i}] ==
				 lexer::token_type_t::Op_Less_Equal) {
			op = std::make_unique<comparison_less_equal>();
		}
		else if (tokens[lexer::TokenType{op_i}] ==
				 lexer::token_type_t::Op_Less_Than) {
			op = std::make_unique<comparison_less_than>();
		}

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

	return MatchedNode{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

[[nodiscard]] result
parse_boolean_expression_3(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return UnmatchedRule{};
	}

	result res_left_ = parse_boolean_expression_4(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Expression_Boolean,
			"Expeceted boolean expression (4).",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return UnmatchedRule{};
	}

	auto res_left = std::move(std::get<MatchedNode>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_t t)
	{
		return t == lexer::token_type_t::Op_Not_Equal;
	};

	std::unique_ptr<n_ary> parent;
	if (i < tokens.size<lexer::Token>() and
		is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_boolean_expression_4(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_t::Parse_Expression_Boolean,
				error_t::Expected_Expression_Boolean,
				"Expected boolean expression (4).",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Boolean},
				.errors = {error_t::Expected_Expression_Boolean},
				.messages = {"Expected boolean expression (4)."},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedNode>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<n_ary> op;
		if (tokens[lexer::TokenType{op_i}] == lexer::token_type_t::Op_Not_Equal) {
			op = std::make_unique<comparison_not_equal>();
		}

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

	return MatchedNode{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

[[nodiscard]] result
parse_boolean_expression_2_1(lexer::TokenVector& tokens, const size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	result res_ =
		try_parse_variable_sequence(tokens, i, lexer::token_type_t::Op_Log_And);
	if (result_is_match_error(res_)) {
		return append_error(
			std::move(std::get<MatchError>(res_)),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Variable_Sequence_Operator_And,
			"Expected variable sequence.",
			i
		);
	}
	if (result_is_matched_node(res_)) {
		MatchedNode res = std::move(std::get<MatchedNode>(res_));
		std::unique_ptr<logical> op = std::make_unique<logical_and>();
		op->push_node(std::move(res.node), true);
		return MatchedNode{
			.node = std::move(op),
			.next_token = res.next_token,
			.is_parenthesized = res.is_parenthesized
		};
	}

	return parse_boolean_expression_3(tokens, i);
}

[[nodiscard]] result
parse_boolean_expression_2(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	result res_left_ = parse_boolean_expression_2_1(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return UnmatchedRule{};
	}

	auto res_left = std::move(std::get<MatchedNode>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_t t)
	{
		return t == lexer::token_type_t::Op_Log_And;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.size<lexer::Token>() and
		   is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_boolean_expression_2_1(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_t::Parse_Expression_Boolean,
				error_t::Expected_Expression_Boolean,
				"Expected boolean expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Boolean},
				.errors = {error_t::Expected_Expression_Boolean},
				.messages = {"Expected boolean expression."},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedNode>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<n_ary> op;
		if (tokens[lexer::TokenType{op_i}] == lexer::token_type_t::Op_Log_And) {
			op = std::make_unique<logical_and>();
		}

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

	return MatchedNode{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

[[nodiscard]] result
parse_boolean_expression_1_1(lexer::TokenVector& tokens, const size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	result res_ =
		try_parse_variable_sequence(tokens, i, lexer::token_type_t::Op_Log_Or);
	if (result_is_match_error(res_)) {
		return append_error(
			std::move(std::get<MatchError>(res_)),
			rule_t::Parse_Expression_Boolean,
			error_t::Expected_Variable_Sequence_Operator_Or,
			"Expected variable sequence.",
			i
		);
	}
	if (result_is_matched_node(res_)) {
		MatchedNode res = std::move(std::get<MatchedNode>(res_));
		std::unique_ptr<logical> op = std::make_unique<logical_or>();
		op->push_node(std::move(res.node), true);
		return MatchedNode{
			.node = std::move(op),
			.next_token = res.next_token,
			.is_parenthesized = res.is_parenthesized
		};
	}

	return parse_boolean_expression_2(tokens, i);
}

[[nodiscard]] result
parse_boolean_expression_1(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return UnmatchedRule{};
	}

	result res_left_ = parse_boolean_expression_1_1(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_t::Parse_If_Statement,
			error_t::Expected_Expression_Boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return UnmatchedRule{};
	}

	auto res_left = std::move(std::get<MatchedNode>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_t t)
	{
		return t == lexer::token_type_t::Op_Log_Or;
	};

	std::unique_ptr<logical> parent;
	while (i < tokens.size<lexer::Token>() and
		   is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_boolean_expression_1_1(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_t::Parse_Expression_Boolean,
				error_t::Expected_Expression_Boolean,
				"Expected boolean expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Boolean},
				.errors = {error_t::Expected_Expression_Boolean},
				.messages = {"Expected boolean expression."},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedNode>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<logical> op;
		if (tokens[lexer::TokenType{op_i}] == lexer::token_type_t::Op_Log_Or) {
			op = std::make_unique<logical_or>();
		}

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

	return MatchedNode{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

result parse_boolean_expression(lexer::TokenVector& tokens, const size_t i)
{
	return parse_boolean_expression_1(tokens, i);
}

} // namespace parser
} // namespace ale
