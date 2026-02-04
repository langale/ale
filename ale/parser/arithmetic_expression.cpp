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
#include <charconv>
#include <optional>
#include <string>

#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/variables.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/arithmetic_addition_node.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/arithmetic_subtraction_node.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/arithmetic_multiplication_node.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/arithmetic_division_node.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/arithmetic_exponentiation_node.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/arithmetic_modulus_node.hpp>
#include <ale/ast/n_ary_nodes/subscripted_variable_node.hpp>
#include <ale/ast/unary_nodes/negative_node.hpp>
#include <ale/ast/unary_nodes/positive_node.hpp>
#include <ale/ast/unary_nodes/negation_node.hpp>
#include <ale/ast/zero_ary_nodes/literal_node.hpp>
#include <ale/ast/zero_ary_nodes/variable_node.hpp>
#include <ale/ast/zero_ary_nodes/true_node.hpp>
#include <ale/ast/zero_ary_nodes/false_node.hpp>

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
parse_arithmetic_expression_1(lexer::token_vector& tokens, size_t i);

/* -------------------------------------------------------------------------- */

typedef ast::n_ary_node n_ary;
typedef ast::arithmetic_addition_node addition;
typedef ast::arithmetic_subtraction_node subtraction;
typedef ast::arithmetic_multiplication_node multiplication;
typedef ast::arithmetic_division_node division;
typedef ast::arithmetic_exponentiation_node exponentiation;
typedef ast::arithmetic_modulus_node modulus;
typedef ast::subscripted_variable_node subscripted_variable;

typedef ast::unary_node unary;
typedef ast::negation_node negation;
typedef ast::negative_node negative;
typedef ast::positive_node positive;

typedef ast::zero_ary_node zero_ary;
typedef ast::literal_node literal;
typedef ast::variable_node variable;
typedef ast::true_node True;
typedef ast::false_node False;

/* -------------------------------------------------------------------------- */

template <typename T>
[[nodiscard]] inline std::optional<T> parse_value(const std::string& s)
{
	T value;
	const auto result = std::from_chars(&s[0], (&s[s.size() - 1]) + 1, value);
	if (result.ec == std::errc::invalid_argument) {
		return {};
	}
	return {value};
}

[[nodiscard]] inline std::optional<std::unique_ptr<literal>>
parse_value(const std::string& s)
{
	if (s.find('.') == std::string::npos) {
		// this is a natural number
		const auto r = parse_value<uint64_t>(s);
		if (r.has_value()) {
			return ast::make_literal_node(*r);
		}
		return {};
	}
	const auto r = parse_value<double>(s);
	if (r.has_value()) {
		return ast::make_literal_node(*r);
	}
	return {};
}

/* -------------------------------------------------------------------------- */

[[nodiscard]] result
parse_arithmetic_expression_4(lexer::token_vector& tokens, size_t i)
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::literal_number) {
		return matched_node_t{
			.node = *parse_value(tokens[lexer::token{i}]),
			.next_token = i + 1,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::True) {
		return matched_node_t{
			.node = std::make_unique<True>(),
			.next_token = i + 1,
			.is_parenthesized = false
		};
	}
	if (tokens[lexer::tokentype{i}] == lexer::token_type::False) {
		return matched_node_t{
			.node = std::make_unique<False>(),
			.next_token = i + 1,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::identifier) {
		result res_ = try_parse_subscripted_variable_or_variable(tokens, i);
		if (result_is_match_error(res_)) {
			return append_error(
				std::move(res_),
				rule_t::parse_expression_arithmetic,
				error_t::expected_variable,
				"Expected subscripted variable or a variable.",
				i
			);
		}
		if (result_is_matched_node(res_)) {
			auto res = std::move(std::get<matched_node_t>(res_));
			return matched_node_t{
				.node = std::move(res.node),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::parenthesis_left) {
		++i;
		result res_ = parse_boolean_expression(tokens, i);
		if (result_is_match_error(res_)) {
			return append_error(
				std::move(res_),
				rule_t::parse_expression_arithmetic,
				error_t::expected_expression_boolean,
				"Expected boolean expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_arithmetic},
				.errors = {error_t::expected_expression_boolean},
				.messages = {"Expected boolean expression."},
				.program_token_numbers = {i}
			};
		}

		auto res = std::move(std::get<matched_node_t>(res_));
		i = res.next_token;
		if (tokens[lexer::tokentype{i}] !=
			lexer::token_type::parenthesis_right) {
			return match_error_t{
				.rules = {rule_t::parse_expression_arithmetic},
				.errors = {error_t::expected_parenthesis_right},
				.messages = {std::format(
					"Expected parenthesis right ')'. Instead found: '{}'.",
					lexer::token_type_to_string(tokens[lexer::tokentype{i}])
				)},
				.program_token_numbers = {i}
			};
		}

		++i;
		return matched_node_t{
			.node = std::move(res.node),
			.next_token = i,
			.is_parenthesized = true
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::op_minus) {
		++i;
		result res_ = parse_arithmetic_expression_4(tokens, i);
		if (result_is_match_error(res_)) {
			return append_error(
				std::move(res_),
				rule_t::parse_expression_arithmetic,
				error_t::expected_expression_arithmetic,
				"Expected arithmetic expression after unary '-'.",
				i
			);
		}
		if (result_is_unmatched_rule(res_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_arithmetic},
				.errors = {error_t::expected_expression_arithmetic},
				.messages = {"Expected arithmetic expression after unary '-'."},
				.program_token_numbers = {i}
			};
		}

		auto res = std::move(std::get<matched_node_t>(res_));

		auto neg = std::make_unique<negative>();
		neg->set_child(std::move(res.node));
		return matched_node_t{
			.node = std::move(neg),
			.next_token = res.next_token,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::op_plus) {
		++i;
		result res_ = parse_arithmetic_expression_4(tokens, i);
		if (result_is_match_error(res_)) {
			return append_error(
				std::move(res_),
				rule_t::parse_expression_arithmetic,
				error_t::expected_expression_arithmetic,
				"Expected arithmetic expression after '+'.",
				i
			);
		}
		if (result_is_unmatched_rule(res_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_arithmetic},
				.errors = {error_t::expected_expression_arithmetic},
				.messages = {"Expected arithmetic expression after '+'."},
				.program_token_numbers = {i}
			};
		}

		auto res = std::move(std::get<matched_node_t>(res_));

		auto pos = std::make_unique<positive>();
		pos->set_child(std::move(res.node));
		return matched_node_t{
			.node = std::move(pos),
			.next_token = res.next_token,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::op_log_not) {
		++i;
		result res_ = parse_arithmetic_expression_4(tokens, i);
		if (result_is_match_error(res_)) {
			return append_error(
				std::move(res_),
				rule_t::parse_expression_arithmetic,
				error_t::expected_expression_arithmetic,
				"Expected arithmetic expression after 'not'.",
				i
			);
		}
		if (result_is_unmatched_rule(res_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_arithmetic},
				.errors = {error_t::expected_expression_arithmetic},
				.messages = {"Expected arithmetic expression after 'not'."},
				.program_token_numbers = {i}
			};
		}

		auto res = std::move(std::get<matched_node_t>(res_));

		auto op = std::make_unique<negation>();
		op->set_child(std::move(res.node));
		return matched_node_t{
			.node = std::move(op),
			.next_token = res.next_token,
			.is_parenthesized = false
		};
	}

	return unmatched_rule_t{};
}

[[nodiscard]] result
parse_arithmetic_expression_3(lexer::token_vector& tokens, size_t i)
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}

	result res_left_ = parse_arithmetic_expression_4(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_t::parse_expression_arithmetic,
			error_t::expected_expression_arithmetic,
			"Expected arithmetic expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return end_of_program_t{};
	}

	auto res_left = std::move(std::get<matched_node_t>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type t)
	{
		return t == lexer::token_type::op_circumflex or
			   t == lexer::token_type::op_percentage;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.size<lexer::token>() and
		   is_op(tokens[lexer::tokentype{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_arithmetic_expression_4(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_t::parse_expression_arithmetic,
				error_t::expected_expression_arithmetic,
				"Expected arithmetic expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_arithmetic},
				.errors = {error_t::expected_expression_arithmetic},
				.messages = {std::format(
					"Expected more arithmetic expression after token '{}'.",
					token_type_to_string(tokens[lexer::tokentype{i}])
				)},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<matched_node_t>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<n_ary> op;
		if (tokens[lexer::tokentype{op_i}] ==
			lexer::token_type::op_circumflex) {
			op = std::make_unique<exponentiation>();
		}
		else if (tokens[lexer::tokentype{op_i}] ==
				 lexer::token_type::op_percentage) {
			op = std::make_unique<modulus>();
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

	return parent == nullptr ? std::move(res_left)
							 : matched_node_t{
								   .node = std::move(parent),
								   .next_token = i,
								   .is_parenthesized = false
							   };
}

[[nodiscard]] result
parse_arithmetic_expression_2(lexer::token_vector& tokens, size_t i)
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}

	result res_left_ = parse_arithmetic_expression_3(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_t::parse_expression_arithmetic,
			error_t::expected_expression_arithmetic,
			"Expected arithmetic expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return end_of_program_t{};
	}

	auto res_left = std::move(std::get<matched_node_t>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type t)
	{
		return t == lexer::token_type::op_asterisk or
			   t == lexer::token_type::op_slash;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.size<lexer::token>() and
		   is_op(tokens[lexer::tokentype{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_arithmetic_expression_3(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_t::parse_expression_arithmetic,
				error_t::expected_expression_arithmetic,
				"Expected arithmetic expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_arithmetic},
				.errors = {error_t::expected_expression_arithmetic},
				.messages = {std::format(
					"Expected more arithmetic expression after token '{}'.",
					token_type_to_string(tokens[lexer::tokentype{i}])
				)},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<matched_node_t>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<n_ary> op;
		if (tokens[lexer::tokentype{op_i}] == lexer::token_type::op_asterisk) {
			op = std::make_unique<multiplication>();
		}
		else if (tokens[lexer::tokentype{op_i}] ==
				 lexer::token_type::op_slash) {
			op = std::make_unique<division>();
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

	return parent == nullptr ? std::move(res_left)
							 : matched_node_t{
								   .node = std::move(parent),
								   .next_token = i,
								   .is_parenthesized = false
							   };
}

[[nodiscard]] result
parse_arithmetic_expression_1(lexer::token_vector& tokens, size_t i)
{
	if (i == tokens.size<lexer::token>()) {
		return end_of_program_t{};
	}

	result res_left_ = parse_arithmetic_expression_2(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_t::parse_expression_arithmetic,
			error_t::expected_expression_arithmetic,
			"Expected arithmetic expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return end_of_program_t{};
	}

	auto res_left = std::move(std::get<matched_node_t>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type t)
	{
		return t == lexer::token_type::op_plus or
			   t == lexer::token_type::op_minus;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.size<lexer::token>() and
		   is_op(tokens[lexer::tokentype{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_arithmetic_expression_2(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_t::parse_expression_arithmetic,
				error_t::expected_expression_arithmetic,
				"Expected arithmetic expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return match_error_t{
				.rules = {rule_t::parse_expression_arithmetic},
				.errors = {error_t::expected_expression_arithmetic},
				.messages = {std::format(
					"Expected more arithmetic expression after token '{}'.",
					token_type_to_string(tokens[lexer::tokentype{i}])
				)},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<matched_node_t>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<n_ary> op;
		if (tokens[lexer::tokentype{op_i}] == lexer::token_type::op_plus) {
			op = std::make_unique<addition>();
		}
		else if (tokens[lexer::tokentype{op_i}] ==
				 lexer::token_type::op_minus) {
			op = std::make_unique<subtraction>();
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

	return parent == nullptr ? std::move(res_left)
							 : matched_node_t{
								   .node = std::move(parent),
								   .next_token = i,
								   .is_parenthesized = false
							   };
}

result parse_arithmetic_expression(lexer::token_vector& tokens, const size_t i)
{
	return parse_arithmetic_expression_1(tokens, i);
}

} // namespace parser
} // namespace ale
