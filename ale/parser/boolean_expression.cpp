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
#include <ale/lexer/token_vector.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/variable_sequence.hpp>
#include <ale/ast/n_ary_nodes/logical/logical_or_node.hpp>
#include <ale/ast/n_ary_nodes/logical/logical_and_node.hpp>
#include <ale/ast/n_ary_nodes/comparison/comparison_equal_node.hpp>
#include <ale/ast/n_ary_nodes/comparison/comparison_not_equal_node.hpp>
#include <ale/ast/n_ary_nodes/comparison/comparison_greater_equal_node.hpp>
#include <ale/ast/n_ary_nodes/comparison/comparison_greater_than_node.hpp>
#include <ale/ast/n_ary_nodes/comparison/comparison_less_equal_node.hpp>
#include <ale/ast/n_ary_nodes/comparison/comparison_less_than_node.hpp>

namespace ale {
namespace parser {

#define UNEXPECTED_END_OF_INPUT(rule, message)                                 \
	if (i == tokens.size<lexer::token>()) {                                    \
		return unexpected_end_of_program_error(                                \
			rule,                                                              \
			message,                                                           \
			tokens[lexer::tokentype{i - 1}],                                   \
			tokens[lexer::linenum{i - 1}],                                     \
			i                                                                  \
		);                                                                     \
	}

[[nodiscard]] result
parse_boolean_expression_1(lexer::token_vector& tokens, size_t i) noexcept;

/* -------------------------------------------------------------------------- */

typedef ast::node node;

typedef ast::n_ary_node n_ary;

typedef ast::logical_node logical;
typedef ast::logical_or_node logical_or;
typedef ast::logical_and_node logical_and;

typedef ast::comparison_node comparison;
typedef ast::comparison_equal_node comparison_equal;
typedef ast::comparison_not_equal_node comparison_not_equal;
typedef ast::comparison_greater_equal_node comparison_greater_equal;
typedef ast::comparison_greater_than_node comparison_greater_than;
typedef ast::comparison_less_equal_node comparison_less_equal;
typedef ast::comparison_less_than_node comparison_less_than;

/* -------------------------------------------------------------------------- */

[[nodiscard]] result parse_boolean_expression_4_1(
	lexer::token_vector& tokens, const size_t i
) noexcept
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}

	const auto check_operator =
		[&]<typename T>(const lexer::token_type& tt) -> result
	{
		result local_res_ = try_parse_variable_sequence(tokens, i, tt);
		if (result_is_match_error(local_res_)) {
			return append_error(
				std::move(std::get<match_error_t>(local_res_)),
				rule_t::parse_expression_boolean,
				error_t::expected_expression_boolean,
				std::format(
					"Expected variable sequence with operator '{}'.",
					lexer::token_type_to_string(tt)
				),
				i
			);
		}
		if (result_is_matched_node(local_res_)) {
			auto local_res = std::move(std::get<matched_node_t>(local_res_));
			std::unique_ptr<comparison> op = std::make_unique<T>();
			op->push_node(std::move(local_res.node), true);
			return matched_node_t{
				.node = std::move(op),
				.next_token = local_res.next_token,
				.is_parenthesized = local_res.is_parenthesized
			};
		}
		return unmatched_rule_t{};
	};

	result res = check_operator.operator()<comparison_equal>(
		lexer::token_type::op_equal
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<match_error_t>(res)),
			rule_t::parse_expression_boolean,
			error_t::expected_expression_boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<matched_node_t>(res));
	}

	res = check_operator.operator()<comparison_not_equal>(
		lexer::token_type::op_not_equal
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<match_error_t>(res)),
			rule_t::parse_expression_boolean,
			error_t::expected_expression_boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<matched_node_t>(res));
	}

	res = check_operator.operator()<comparison_greater_equal>(
		lexer::token_type::op_greater_equal
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<match_error_t>(res)),
			rule_t::parse_expression_boolean,
			error_t::expected_expression_boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<matched_node_t>(res));
	}

	res = check_operator.operator()<comparison_greater_than>(
		lexer::token_type::op_greater_than
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<match_error_t>(res)),
			rule_t::parse_expression_boolean,
			error_t::expected_expression_boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<matched_node_t>(res));
	}

	res = check_operator.operator()<comparison_less_equal>(
		lexer::token_type::op_less_equal
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<match_error_t>(res)),
			rule_t::parse_expression_boolean,
			error_t::expected_expression_boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<matched_node_t>(res));
	}

	res = check_operator.operator()<comparison_less_than>(
		lexer::token_type::op_less_than
	);
	if (result_is_match_error(res)) {
		return append_error(
			std::move(std::get<match_error_t>(res)),
			rule_t::parse_expression_boolean,
			error_t::expected_expression_boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_matched_node(res)) {
		return std::move(std::get<matched_node_t>(res));
	}

	return parse_arithmetic_expression(tokens, i);
}

[[nodiscard]] result
parse_boolean_expression_4(lexer::token_vector& tokens, size_t i) noexcept
{
	if (i == tokens.size<lexer::token>()) {
		return unmatched_rule_t{};
	}

	result res_left_ = parse_boolean_expression_4_1(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(std::get<match_error_t>(res_left_)),
			rule_t::parse_expression_boolean,
			error_t::expected_expression_boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return unmatched_rule_t{};
	}

	auto res_left = std::move(std::get<matched_node_t>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type t)
	{
		return t == lexer::token_type::op_equal or
			   t == lexer::token_type::op_greater_equal or
			   t == lexer::token_type::op_greater_than or
			   t == lexer::token_type::op_less_equal or
			   t == lexer::token_type::op_less_than;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.size<lexer::token>() and
		   is_op(tokens[lexer::tokentype{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_boolean_expression_4_1(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(std::get<match_error_t>(res_right_)),
				rule_t::parse_expression_boolean,
				error_t::expected_expression_boolean,
				"Expected boolean expression (3).",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_boolean},
				.errors = {error_t::expected_expression_boolean},
				.messages = {"Expected boolean expression (4)."},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<matched_node_t>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<n_ary> op;
		if (tokens[lexer::tokentype{op_i}] == lexer::token_type::op_equal) {
			op = std::make_unique<comparison_equal>();
		}
		else if (tokens[lexer::tokentype{op_i}] ==
				 lexer::token_type::op_greater_equal) {
			op = std::make_unique<comparison_greater_equal>();
		}
		else if (tokens[lexer::tokentype{op_i}] ==
				 lexer::token_type::op_greater_than) {
			op = std::make_unique<comparison_greater_than>();
		}
		else if (tokens[lexer::tokentype{op_i}] ==
				 lexer::token_type::op_less_equal) {
			op = std::make_unique<comparison_less_equal>();
		}
		else if (tokens[lexer::tokentype{op_i}] ==
				 lexer::token_type::op_less_than) {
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

	return matched_node_t{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

[[nodiscard]] result
parse_boolean_expression_3(lexer::token_vector& tokens, size_t i) noexcept
{
	if (i == tokens.size<lexer::token>()) {
		return unmatched_rule_t{};
	}

	result res_left_ = parse_boolean_expression_4(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(std::get<match_error_t>(res_left_)),
			rule_t::parse_expression_boolean,
			error_t::expected_expression_boolean,
			"Expeceted boolean expression (4).",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return unmatched_rule_t{};
	}

	auto res_left = std::move(std::get<matched_node_t>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type t)
	{
		return t == lexer::token_type::op_not_equal;
	};

	std::unique_ptr<n_ary> parent;
	if (i < tokens.size<lexer::token>() and
		is_op(tokens[lexer::tokentype{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_boolean_expression_4(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(std::get<match_error_t>(res_right_)),
				rule_t::parse_expression_boolean,
				error_t::expected_expression_boolean,
				"Expected boolean expression (4).",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_boolean},
				.errors = {error_t::expected_expression_boolean},
				.messages = {"Expected boolean expression (4)."},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<matched_node_t>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<n_ary> op;
		if (tokens[lexer::tokentype{op_i}] == lexer::token_type::op_not_equal) {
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

	return matched_node_t{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

[[nodiscard]] result parse_boolean_expression_2_1(
	lexer::token_vector& tokens, const size_t i
) noexcept
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}

	result res_ =
		try_parse_variable_sequence(tokens, i, lexer::token_type::op_log_and);
	if (result_is_match_error(res_)) {
		return append_error(
			std::move(std::get<match_error_t>(res_)),
			rule_t::parse_expression_boolean,
			error_t::expected_variable_sequence_operator_and,
			"Expected variable sequence.",
			i
		);
	}
	if (result_is_matched_node(res_)) {
		matched_node_t res = std::move(std::get<matched_node_t>(res_));
		std::unique_ptr<logical> op = std::make_unique<logical_and>();
		op->push_node(std::move(res.node), true);
		return matched_node_t{
			.node = std::move(op),
			.next_token = res.next_token,
			.is_parenthesized = res.is_parenthesized
		};
	}

	return parse_boolean_expression_3(tokens, i);
}

[[nodiscard]] result
parse_boolean_expression_2(lexer::token_vector& tokens, size_t i) noexcept
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}

	result res_left_ = parse_boolean_expression_2_1(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(std::get<match_error_t>(res_left_)),
			rule_t::parse_expression_boolean,
			error_t::expected_expression_boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return unmatched_rule_t{};
	}

	auto res_left = std::move(std::get<matched_node_t>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type t)
	{
		return t == lexer::token_type::op_log_and;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.size<lexer::token>() and
		   is_op(tokens[lexer::tokentype{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_boolean_expression_2_1(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(std::get<match_error_t>(res_right_)),
				rule_t::parse_expression_boolean,
				error_t::expected_expression_boolean,
				"Expected boolean expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_boolean},
				.errors = {error_t::expected_expression_boolean},
				.messages = {"Expected boolean expression."},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<matched_node_t>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<n_ary> op;
		if (tokens[lexer::tokentype{op_i}] == lexer::token_type::op_log_and) {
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

	return matched_node_t{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

[[nodiscard]] result parse_boolean_expression_1_1(
	lexer::token_vector& tokens, const size_t i
) noexcept
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}

	result res_ =
		try_parse_variable_sequence(tokens, i, lexer::token_type::op_log_or);
	if (result_is_match_error(res_)) {
		return append_error(
			std::move(std::get<match_error_t>(res_)),
			rule_t::parse_expression_boolean,
			error_t::expected_variable_sequence_operator_or,
			"Expected variable sequence.",
			i
		);
	}
	if (result_is_matched_node(res_)) {
		matched_node_t res = std::move(std::get<matched_node_t>(res_));
		std::unique_ptr<logical> op = std::make_unique<logical_or>();
		op->push_node(std::move(res.node), true);
		return matched_node_t{
			.node = std::move(op),
			.next_token = res.next_token,
			.is_parenthesized = res.is_parenthesized
		};
	}

	return parse_boolean_expression_2(tokens, i);
}

[[nodiscard]] result
parse_boolean_expression_1(lexer::token_vector& tokens, size_t i) noexcept
{
	if (i == tokens.size<lexer::token>()) {
		return unmatched_rule_t{};
	}

	result res_left_ = parse_boolean_expression_1_1(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(std::get<match_error_t>(res_left_)),
			rule_t::parse_if_statement,
			error_t::expected_expression_boolean,
			"Expected boolean expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return unmatched_rule_t{};
	}

	auto res_left = std::move(std::get<matched_node_t>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type t)
	{
		return t == lexer::token_type::op_log_or;
	};

	std::unique_ptr<logical> parent;
	while (i < tokens.size<lexer::token>() and
		   is_op(tokens[lexer::tokentype{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_boolean_expression_1_1(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(std::get<match_error_t>(res_right_)),
				rule_t::parse_expression_boolean,
				error_t::expected_expression_boolean,
				"Expected boolean expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_boolean},
				.errors = {error_t::expected_expression_boolean},
				.messages = {"Expected boolean expression."},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<matched_node_t>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<logical> op;
		if (tokens[lexer::tokentype{op_i}] == lexer::token_type::op_log_or) {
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

	return matched_node_t{
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next_token = i,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

result
parse_boolean_expression(lexer::token_vector& tokens, const size_t i) noexcept
{
	return parse_boolean_expression_1(tokens, i);
}

} // namespace parser
} // namespace ale
