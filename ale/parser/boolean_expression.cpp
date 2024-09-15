/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/lluisalemanypuig/alelang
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

// C++ includes
#if defined DEBUG
#include <cassert>
#endif

// ale includes
#include <ale/logger.hpp>

#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>

#include <ale/parser/result.hpp>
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

[[nodiscard]] result parse_boolean_expression_1
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept;

/* -------------------------------------------------------------------------- */

typedef lexer::_token_type toktype;
typedef lexer::_token token;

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

result parse_boolean_expression_4_1
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	std::optional<result> res;

	const auto check_operator =
	[&]<typename T>(const lexer::token_type& tt) -> std::optional<result> {
		result local_res = parse_variable_sequence(tokens, i, mem, tt);
		if (local_res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, local_res.match, true);
		}
		if (local_res.match) {
			std::unique_ptr<comparison> op = std::make_unique<T>();
			op->push_node(std::move(local_res.node), true);
			return {{
				.node = std::move(op),
				.next = local_res.next,
				.match = local_res.match,
				.error = false,
				.is_parenthesized = local_res.is_parenthesized
			}};
		}
		return {};
	};

	res = check_operator.template operator()<comparison_equal>(lexer::token_type::op_equal);
	if (res.has_value()) {
		return std::move(*res);
	}

	res = check_operator.template operator()<comparison_not_equal>(lexer::token_type::op_not_equal);
	if (res.has_value()) {
		return std::move(*res);
	}

	res = check_operator.template operator()<comparison_greater_equal>(lexer::token_type::op_greater_equal);
	if (res.has_value()) {
		return std::move(*res);
	}

	res = check_operator.template operator()<comparison_greater_than>(lexer::token_type::op_greater_than);
	if (res.has_value()) {
		return std::move(*res);
	}

	res = check_operator.template operator()<comparison_less_equal>(lexer::token_type::op_less_equal);
	if (res.has_value()) {
		return std::move(*res);
	}

	res = check_operator.template operator()<comparison_less_than>(lexer::token_type::op_less_than);
	if (res.has_value()) {
		return std::move(*res);
	}

	return parse_arithmetic_expression(tokens, i, mem);
}

result parse_boolean_expression_4
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	result res_left = parse_boolean_expression_4_1(tokens, i, mem);
	if (res_left.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res_left.match, true);
	}

	if (not res_left.match) {
		return result::make_null(start_i);
	}

	i = res_left.next;

	const auto is_op = [](const lexer::token_type t) {
		return
			t == lexer::token_type::op_equal or
			t == lexer::token_type::op_greater_equal or
			t == lexer::token_type::op_greater_than or
			t == lexer::token_type::op_less_equal or
			t == lexer::token_type::op_less_than;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.size<token>() and is_op(tokens[toktype{i}])) {
		const std::size_t op_i = i;

		++i;
		result res_right = parse_boolean_expression_4_1(tokens, i, mem);
		if (res_right.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res_right.match, true);
		}

		if (not res_right.match) {
			error()
				<< ERROR_LOCATION << '\n'
				<< "    Expected more arithmetic expression at " << i
				<< "-th operator '"
				<< token_type_to_string(tokens[toktype{i}])
				<< "'.\n";
			return result::make_match_error(start_i);
		}

		i = res_right.next;

		std::unique_ptr<n_ary> op;
		if (tokens[toktype{op_i}] == lexer::token_type::op_equal) {
			op = std::make_unique<comparison_equal>();
		}
		else if (tokens[toktype{op_i}] == lexer::token_type::op_greater_equal) {
			op = std::make_unique<comparison_greater_equal>();
		}
		else if (tokens[toktype{op_i}] == lexer::token_type::op_greater_than) {
			op = std::make_unique<comparison_greater_than>();
		}
		else if (tokens[toktype{op_i}] == lexer::token_type::op_less_equal) {
			op = std::make_unique<comparison_less_equal>();
		}
		else if (tokens[toktype{op_i}] == lexer::token_type::op_less_than) {
			op = std::make_unique<comparison_less_than>();
		}

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(res_left.node), res_left.is_parenthesized);
			op->push_node(std::move(res_right.node), res_right.is_parenthesized);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(std::move(res_right.node), res_right.is_parenthesized);
		}
		parent = std::move(op);
	}

	return {
		.node = (parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = (parent == nullptr ? res_left.is_parenthesized : false)
	};
}

result parse_boolean_expression_3
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	result res_left = parse_boolean_expression_4(tokens, i, mem);
	if (res_left.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res_left.match, true);
	}

	if (not res_left.match) {
		return result::make_null(start_i);
	}

	i = res_left.next;

	const auto is_op = [](const lexer::token_type t) {
		return
			t == lexer::token_type::op_not_equal;
	};

	std::unique_ptr<n_ary> parent;
	if (i < tokens.size<token>() and is_op(tokens[toktype{i}])) {
		const std::size_t op_i = i;

		++i;
		result res_right = parse_boolean_expression_4(tokens, i, mem);
		if (res_right.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res_right.match, true);
		}

		if (not res_right.match) {
			error()
				<< ERROR_LOCATION << '\n'
				<< "    Expected more Boolean expression at " << i
				<< "-th operator '"
				<< token_type_to_string(tokens[toktype{i}])
				<< "'.\n";
			return result::make_match_error(start_i);
		}

		i = res_right.next;

		std::unique_ptr<n_ary> op;
		if (tokens[toktype{op_i}] == lexer::token_type::op_not_equal) {
			op = std::make_unique<comparison_not_equal>();
		}

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(res_left.node), res_left.is_parenthesized);
			op->push_node(std::move(res_right.node), res_right.is_parenthesized);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(std::move(res_right.node), res_right.is_parenthesized);
		}
		parent = std::move(op);
	}

	return {
		.node = (parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = (parent == nullptr ? res_left.is_parenthesized : false)
	};
}

result parse_boolean_expression_2_1
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	result res = parse_variable_sequence(tokens, i, mem, lexer::token_type::op_log_and);
	if (res.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res.match, true);
	}
	if (res.match) {
		std::unique_ptr<logical> op = std::make_unique<logical_and>();
		op->push_node(std::move(res.node), true);
		return {
			.node = std::move(op),
			.next = res.next,
			.match = res.match,
			.error = false,
			.is_parenthesized = res.is_parenthesized
		};
	}

	return parse_boolean_expression_3(tokens, i, mem);
}

result parse_boolean_expression_2
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	result res_left = parse_boolean_expression_2_1(tokens, i, mem);
	if (res_left.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res_left.match, true);
	}

	if (not res_left.match) {
		return result::make_null(start_i);
	}

	i = res_left.next;

	const auto is_op = [](const lexer::token_type t) {
		return t == lexer::token_type::op_log_and;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.size<token>() and is_op(tokens[toktype{i}])) {
		const std::size_t op_i = i;

		++i;
		result res_right = parse_boolean_expression_2_1(tokens, i, mem);
		if (res_right.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res_right.match, true);
		}

		if (not res_right.match) {
			error()
				<< ERROR_LOCATION << '\n'
				<< "    Expected more Boolean expression at " << i
				<< "-th operator '"
				<< token_type_to_string(tokens[toktype{i}])
				<< "'.\n";
			return result::make_match_error(start_i);
		}

		i = res_right.next;

		std::unique_ptr<n_ary> op;
		if (tokens[toktype{op_i}] == lexer::token_type::op_log_and) {
			op = std::make_unique<logical_and>();
		}

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(res_left.node), res_left.is_parenthesized);
			op->push_node(std::move(res_right.node), res_right.is_parenthesized);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(std::move(res_right.node), res_right.is_parenthesized);
		}
		parent = std::move(op);
	}

	return {
		.node = (parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = (parent == nullptr ? res_left.is_parenthesized : false)
	};
}

result parse_boolean_expression_1_1
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	result res = parse_variable_sequence(tokens, i, mem, lexer::token_type::op_log_or);
	if (res.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res.match, true);
	}
	if (res.match) {
		std::unique_ptr<logical> op = std::make_unique<logical_or>();
		op->push_node(std::move(res.node), true);
		return {
			.node = std::move(op),
			.next = res.next,
			.match = res.match,
			.error = false,
			.is_parenthesized = res.is_parenthesized
		};
	}

	return parse_boolean_expression_2(tokens, i, mem);
}

result parse_boolean_expression_1
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	result res_left = parse_boolean_expression_1_1(tokens, i, mem);
	if (res_left.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res_left.match, true);
	}
	if (not res_left.match) {
		return result::make_null(start_i);
	}

	i = res_left.next;

	const auto is_op = [](const lexer::token_type t) {
		return t == lexer::token_type::op_log_or;
	};

	std::unique_ptr<logical> parent;
	while (i < tokens.size<token>() and is_op(tokens[toktype{i}])) {
		const std::size_t op_i = i;

		++i;
		result res_right = parse_boolean_expression_1_1(tokens, i, mem);
		if (res_right.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res_right.match, true);
		}

		if (not res_right.match) {
			error()
				<< ERROR_LOCATION << '\n'
				<< "    Expected more Boolean expression at " << i
				<< "-th operator '"
				<< token_type_to_string(tokens[toktype{i}])
				<< "'.\n";
			return result::make_match_error(start_i);
		}

		i = res_right.next;

		std::unique_ptr<logical> op;
		if (tokens[toktype{op_i}] == lexer::token_type::op_log_or) {
			op = std::make_unique<logical_or>();
		}

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(res_left.node), res_left.is_parenthesized);
			op->push_node(std::move(res_right.node), res_right.is_parenthesized);
		}
		else {
			op->push_node(std::move(parent), false);
			op->push_node(std::move(res_right.node), res_right.is_parenthesized);
		}
		parent = std::move(op);
	}

	return {
		.node = (parent == nullptr ? std::move(res_left.node) : std::move(parent)),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = (parent == nullptr ? res_left.is_parenthesized : false)
	};
}

result parse_boolean_expression
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	return parse_boolean_expression_1(tokens, i, mem);
}

} // -- namespace parser
} // -- namespace ale
