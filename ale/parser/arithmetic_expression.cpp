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

#include <ale/logger.hpp>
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

#define UNEXPECTED_END_OF_INPUT(msg)                                           \
	if (i == tokens.size<lexer::token>()) {                                    \
		error() << ERROR_LOCATION << '\n';                                     \
		error() << "    " << msg << '\n';                                      \
		return result::make_match_error(start_i);                              \
	}

[[nodiscard]] result
parse_arithmetic_expression_1(lexer::token_vector& tokens, size_t i) noexcept;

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
[[nodiscard]] inline std::optional<T> parse_value(const std::string& s) noexcept
{
	T value;
	const auto result = std::from_chars(&s[0], (&s[s.size() - 1]) + 1, value);
	if (result.ec == std::errc::invalid_argument) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Invalid integer value '" << s << "'.\n";
		return {};
	}
	return {value};
}

[[nodiscard]] inline std::unique_ptr<literal>
parse_value(const std::string& s) noexcept
{
	if (s.find('.') == std::string::npos) {
		// this is a natural number
		auto r = parse_value<uint64_t>(s);
		return r.has_value() ? ast::make_literal_node(*r)
							 : ast::make_literal_node({});
	}
	const auto r = parse_value<double>(s);
	return r.has_value() ? ast::make_literal_node(*r)
						 : ast::make_literal_node({});
}

/* -------------------------------------------------------------------------- */

[[nodiscard]] result
parse_arithmetic_expression_4(lexer::token_vector& tokens, size_t i) noexcept
{
	const size_t start_i = i;
	if (i == tokens.size<lexer::token>()) {
		return result::make_null(start_i);
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::literal_number) {
		return {
			.node = parse_value(tokens[lexer::token{i}]),
			.next = i + 1,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::True) {
		return {
			.node = std::make_unique<True>(),
			.next = i + 1,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}
	if (tokens[lexer::tokentype{i}] == lexer::token_type::False) {
		return {
			.node = std::make_unique<False>(),
			.next = i + 1,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::identifier) {
		result res = try_parse_subscripted_variable_or_variable(tokens, i);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_match_error(start_i);
		}
		if (res.match) {
			return {
				.node = std::move(res.node),
				.next = res.next,
				.match = true,
				.error = false,
				.is_parenthesized = false
			};
		}
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::parenthesis_left) {
		++i;
		result res = parse_boolean_expression(tokens, i);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res.match, true);
		}

		if (not res.match) {
			return result::make_null(start_i);
		}

		i = res.next;
		if (tokens[lexer::tokentype{i}] !=
			lexer::token_type::parenthesis_right) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Unmatched left parenthesis.\n";
			return result::make_match_error(start_i);
		}

		++i;
		return {
			.node = std::move(res.node),
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = true
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::op_minus) {
		++i;
		result res = parse_arithmetic_expression_4(tokens, i);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res.match, true);
		}

		if (not res.match) {
			return result::make_null(start_i);
		}

		i = res.next;

		auto neg = std::make_unique<negative>();
		neg->set_child(std::move(res.node));
		return {
			.node = std::move(neg),
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::op_plus) {
		++i;
		result res = parse_arithmetic_expression_4(tokens, i);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res.match, true);
		}

		if (not res.match) {
			return result::make_null(start_i);
		}

		i = res.next;

		auto pos = std::make_unique<positive>();
		pos->set_child(std::move(res.node));
		return {
			.node = std::move(pos),
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::tokentype{i}] == lexer::token_type::op_log_not) {
		++i;
		result res = parse_arithmetic_expression_4(tokens, i);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res.match, true);
		}

		if (not res.match) {
			return result::make_null(start_i);
		}

		auto op = std::make_unique<negation>();
		op->set_child(std::move(res.node));
		return {
			.node = std::move(op),
			.next = res.next,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	return result::make_null(start_i);
}

[[nodiscard]] result
parse_arithmetic_expression_3(lexer::token_vector& tokens, size_t i) noexcept
{
	const size_t start_i = i;
	if (i == tokens.size<lexer::token>()) {
		return result::make_null(start_i);
	}

	result res_left = parse_arithmetic_expression_4(tokens, i);
	if (res_left.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res_left.match, true);
	}

	if (not res_left.match) {
		return result::make_null(start_i);
	}

	i = res_left.next;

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
		result res_right = parse_arithmetic_expression_4(tokens, i);
		if (res_right.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res_right.match, true);
		}

		if (not res_right.match) {
			error() << ERROR_LOCATION << '\n'
					<< "    Expected more arithmetic expression at " << i
					<< "-th operator '"
					<< token_type_to_string(tokens[lexer::tokentype{i}])
					<< "'.\n";
			return result::make_match_error(start_i);
		}

		i = res_right.next;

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
							 : result{
								   .node = std::move(parent),
								   .next = i,
								   .match = true,
								   .error = false,
								   .is_parenthesized = false
							   };
}

[[nodiscard]] result
parse_arithmetic_expression_2(lexer::token_vector& tokens, size_t i) noexcept
{
	const size_t start_i = i;
	if (i == tokens.size<lexer::token>()) {
		return result::make_null(start_i);
	}

	result res_left = parse_arithmetic_expression_3(tokens, i);
	if (res_left.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res_left.match, true);
	}

	if (not res_left.match) {
		return result::make_null(start_i);
	}

	i = res_left.next;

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
		result res_right = parse_arithmetic_expression_3(tokens, i);
		if (res_right.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res_right.match, true);
		}

		if (not res_right.match) {
			error() << ERROR_LOCATION << '\n'
					<< "    Expected more arithmetic expression at " << i
					<< "-th operator '"
					<< token_type_to_string(tokens[lexer::tokentype{i}])
					<< "'.\n";
			return result::make_match_error(start_i);
		}

		i = res_right.next;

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
							 : result{
								   .node = std::move(parent),
								   .next = i,
								   .match = true,
								   .error = false,
								   .is_parenthesized = false
							   };
}

[[nodiscard]] result
parse_arithmetic_expression_1(lexer::token_vector& tokens, size_t i) noexcept
{
	const size_t start_i = i;
	if (i == tokens.size<lexer::token>()) {
		return result::make_null(start_i);
	}

	result res_left = parse_arithmetic_expression_2(tokens, i);
	if (res_left.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res_left.match, true);
	}

	if (not res_left.match) {
		return result::make_null(start_i);
	}

	i = res_left.next;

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
		result res_right = parse_arithmetic_expression_2(tokens, i);
		if (res_right.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res_right.match, true);
		}

		if (not res_right.match) {
			error() << ERROR_LOCATION << '\n'
					<< "    Expected more arithmetic expression at " << i
					<< "-th operator '"
					<< token_type_to_string(tokens[lexer::tokentype{i}])
					<< "'.\n";
			return result::make_match_error(start_i);
		}

		i = res_right.next;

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

	return {
		.node =
			(parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized =
			(parent == nullptr ? res_left.is_parenthesized : false)
	};
}

result parse_arithmetic_expression(
	lexer::token_vector& tokens, const size_t i
) noexcept
{
	return parse_arithmetic_expression_1(tokens, i);
}

} // namespace parser
} // namespace ale
