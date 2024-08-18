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
#include <charconv>
#include <optional>

// ale includes
#include <ale/detail/macros.hpp>

#include <ale/logger.hpp>

#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>
#include <ale/parser/result.hpp>
#include <ale/parser/boolean_expression.hpp>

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

#define UNEXPECTED_END_OF_INPUT(msg)				\
	if (i == tokens.get_num_tokens()) {				\
		error() << ERROR_LOCATION << '\n';			\
		error() << "    " << msg << '\n';			\
		return result::make_match_error(start_i);	\
	}

[[nodiscard]] result parse_arithmetic_expression_1
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept;

/* -------------------------------------------------------------------------- */

typedef AST::nodes::n_ary_node n_ary;
typedef AST::nodes::arithmetic_addition_node addition;
typedef AST::nodes::arithmetic_subtraction_node subtraction;
typedef AST::nodes::arithmetic_multiplication_node multiplication;
typedef AST::nodes::arithmetic_division_node division;
typedef AST::nodes::arithmetic_exponentiation_node exponentiation;
typedef AST::nodes::arithmetic_modulus_node modulus;
typedef AST::nodes::subscripted_variable_node subscripted_variable;

typedef AST::nodes::unary_node unary;
typedef AST::nodes::negation_node negation;
typedef AST::nodes::negative_node negative;
typedef AST::nodes::positive_node positive;

typedef AST::nodes::zero_ary_node zero_ary;
typedef AST::nodes::literal_node literal;
typedef AST::nodes::variable_node variable;
typedef AST::nodes::true_node True;
typedef AST::nodes::false_node False;

/* -------------------------------------------------------------------------- */

template <typename T>
inline std::optional<T> parse_value(const std::string& s) noexcept {
	T value;
	const auto result = std::from_chars(&s[0], (&s[s.size() - 1]) + 1, value);
	if (result.ec == std::errc::invalid_argument) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Invalid integer value '" << s << "'.\n";
		return {};
	}
	return {value};
}

inline std::unique_ptr<literal> parse_value(const std::string& s) noexcept {
	if (s.find('.') == std::string::npos) {
		// this is a natural number
		auto r = parse_value<uint64_t>(s);
		return
			r.has_value() ?
				AST::nodes::make_literal_node(std::move(*r)) :
				AST::nodes::make_literal_node({});
	}
	const auto r = parse_value<double>(s);
	return
		r.has_value() ?
			AST::nodes::make_literal_node(std::move(*r)) :
			AST::nodes::make_literal_node({});
}

/* -------------------------------------------------------------------------- */

result parse_subscripted_variable
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }
	const std::size_t start_i = i;

#if defined DEBUG
	assert(tokens.get_token_type(i) == lexer::token_type::identifier);
#endif

	std::string& var_id = tokens.get_token(i);

	++i;
	if (i == tokens.get_num_tokens()) {
		// Program ends here. This is not a subscripted variable
		return result::make_null(start_i);
	}

	if (tokens.get_token_type(i) != lexer::token_type::underscore) {
		// this is not a *subscripted* variable
		return result::make_null(start_i);
	}

	std::unique_ptr<subscripted_variable> var = std::make_unique<subscripted_variable>();
	var->set_variable_name(std::move(var_id));
	var->link_memory(mem);

	while (i < tokens.get_num_tokens() and tokens.get_token_type(i) == lexer::token_type::underscore) {
		++i;
		UNEXPECTED_END_OF_INPUT("Unexpected end of program after underscore '_'.\n");

		if (tokens.get_token_type(i) != lexer::token_type::curly_bracket_left) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Expected left curly bracket '{'.\n";
			return result::make_match_error(start_i);
		}

		++i;
		UNEXPECTED_END_OF_INPUT("Unexpected end of program after '{'.\n");

		result expr = parse_arithmetic_expression_1(tokens, i, mem);
		if (expr.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_match_error(start_i);
		}
		if (not expr.match) {
			error() << ERROR_LOCATION << '\n';
			error() << "    No arithmetic expression could be matched.\n";
			return result::make_match_error(start_i);
		}
		i = expr.next;
		UNEXPECTED_END_OF_INPUT("Unexpected end of program after arithmetic expression.\n");

		var->push_node(std::move(expr.node), true);

		if (tokens.get_token_type(i) != lexer::token_type::curly_bracket_right) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Unmatched left curly bracket '{'.\n";
			error() << "    Found '" << lexer::token_type_to_string(tokens.get_token_type(i)) << "'.\n";
			return result::make_match_error(start_i);
		}

		++i;
	}

	return {
		.node = std::move(var),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

result parse_variable
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }

#if defined DEBUG
	assert(tokens.get_token_type(i) == lexer::token_type::identifier);
#endif

	std::unique_ptr<variable> var;
	var = AST::nodes::make_variable_node(std::move(tokens.get_token(i)));
	var->link_memory(mem);

	return {
		.node = std::move(var),
		.next = i + 1,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

result parse_subscripted_variable__or__variable
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }
	const std::size_t start_i = i;

#if defined DEBUG
	assert(tokens.get_token_type(i) == lexer::token_type::identifier);
#endif

	// Try parsing a subscripted variable first. If that fails, we have
	// a single variable

	result subscript = parse_subscripted_variable(tokens, i, mem);
	if (subscript.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, subscript.match, true);
	}
	if (subscript.match) {
		return {
			.node = std::move(subscript.node),
			.next = subscript.next,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	return parse_variable(tokens, i, mem);
}

result parse_arithmetic_expression_4
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }
	const std::size_t start_i = i;

	if (tokens.get_token_type(i) == lexer::token_type::literal_number) {
		return {
			.node = parse_value(tokens.get_token(i)),
			.next = i + 1,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	if (tokens.get_token_type(i) == lexer::token_type::True) {
		return {
			.node = std::make_unique<True>(),
			.next = i + 1,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}
	if (tokens.get_token_type(i) == lexer::token_type::False) {
		return {
			.node = std::make_unique<False>(),
			.next = i + 1,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	if (tokens.get_token_type(i) == lexer::token_type::identifier) {
		result res = parse_subscripted_variable__or__variable(tokens, i, mem);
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

	if (tokens.get_token_type(i) == lexer::token_type::parenthesis_left) {
		++i;
		result res = parse_boolean_expression(tokens, i, mem);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res.match, true);
		}

		if (not res.match) { return result::make_null(start_i); }

		i = res.next;
		if (tokens.get_token_type(i) != lexer::token_type::parenthesis_right) {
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

	if (tokens.get_token_type(i) == lexer::token_type::op_minus) {
		++i;
		result res = parse_arithmetic_expression_4(tokens, i, mem);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res.match, true);
		}

		if (not res.match) { return result::make_null(start_i); }

		i = res.next;

		std::unique_ptr<negative> neg = std::make_unique<negative>();
		neg->set_child(std::move(res.node));
		return {
			.node = std::move(neg),
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	if (tokens.get_token_type(i) == lexer::token_type::op_plus) {
		++i;
		result res = parse_arithmetic_expression_4(tokens, i, mem);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res.match, true);
		}

		if (not res.match) { return result::make_null(start_i); }

		i = res.next;

		std::unique_ptr<positive> pos = std::make_unique<positive>();
		pos->set_child(std::move(res.node));
		return {
			.node = std::move(pos),
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	if (tokens.get_token_type(i) == lexer::token_type::op_log_not) {
		++i;
		result res = parse_arithmetic_expression_4(tokens, i, mem);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, res.match, true);
		}

		if (not res.match) { return result::make_null(start_i); }

		std::unique_ptr<negation> op = std::make_unique<negation>();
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

result parse_arithmetic_expression_3
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }
	const std::size_t start_i = i;

	result res_left = parse_arithmetic_expression_4(tokens, i, mem);
	if (res_left.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res_left.match, true);
	}

	if (not res_left.match) { return result::make_null(start_i); }

	i = res_left.next;

	const auto is_op = [](const lexer::token_type t) {
		return t == lexer::token_type::op_circumflex or
			   t == lexer::token_type::op_percentage;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.get_num_tokens() and is_op(tokens.get_token_type(i))) {
		const std::size_t op_i = i;

		++i;
		result res_right = parse_arithmetic_expression_4(tokens, i, mem);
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
				<< token_type_to_string(tokens.get_token_type(i))
				<< "'.\n";
			return result::make_match_error(start_i);
		}

		i = res_right.next;

		std::unique_ptr<n_ary> op;
		if (tokens.get_token_type(op_i) == lexer::token_type::op_circumflex) {
			op = std::make_unique<exponentiation>();
		}
		else if (tokens.get_token_type(op_i) == lexer::token_type::op_percentage) {
			op = std::make_unique<modulus>();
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

	return parent == nullptr ?
		std::move(res_left) :
		result{
			.node = std::move(parent),
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
}

result parse_arithmetic_expression_2
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }
	const std::size_t start_i = i;

	result res_left = parse_arithmetic_expression_3(tokens, i, mem);
	if (res_left.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res_left.match, true);
	}

	if (not res_left.match) { return result::make_null(start_i); }

	i = res_left.next;

	const auto is_op = [](const lexer::token_type t) {
		return t == lexer::token_type::op_asterisk or
			   t == lexer::token_type::op_slash;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.get_num_tokens() and is_op(tokens.get_token_type(i))) {
		const std::size_t op_i = i;

		++i;
		result res_right = parse_arithmetic_expression_3(tokens, i, mem);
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
				<< token_type_to_string(tokens.get_token_type(i))
				<< "'.\n";
			return result::make_match_error(start_i);
		}

		i = res_right.next;

		std::unique_ptr<n_ary> op;
		if (tokens.get_token_type(op_i) == lexer::token_type::op_asterisk) {
			op = std::make_unique<multiplication>();
		}
		else if (tokens.get_token_type(op_i) == lexer::token_type::op_slash) {
			op = std::make_unique<division>();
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

	return parent == nullptr ?
		std::move(res_left) :
		result{
			.node = std::move(parent),
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
}

result parse_arithmetic_expression_1
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }
	const std::size_t start_i = i;

	result res_left = parse_arithmetic_expression_2(tokens, i, mem);
	if (res_left.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res_left.match, true);
	}

	if (not res_left.match) { return result::make_null(start_i); }

	i = res_left.next;

	const auto is_op = [](const lexer::token_type t) {
		return t == lexer::token_type::op_plus or
			   t == lexer::token_type::op_minus;
	};

	std::unique_ptr<n_ary> parent;
	while (i < tokens.get_num_tokens() and is_op(tokens.get_token_type(i))) {
		const std::size_t op_i = i;

		++i;
		result res_right = parse_arithmetic_expression_2(tokens, i, mem);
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
				<< token_type_to_string(tokens.get_token_type(i))
				<< "'.\n";
			return result::make_match_error(start_i);
		}

		i = res_right.next;

		std::unique_ptr<n_ary> op;
		if (tokens.get_token_type(op_i) == lexer::token_type::op_plus) {
			op = std::make_unique<addition>();
		}
		else if (tokens.get_token_type(op_i) == lexer::token_type::op_minus) {
			op = std::make_unique<subtraction>();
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

result parse_arithmetic_expression
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	return parse_arithmetic_expression_1(tokens, i, mem);
}

} // -- namespace parser
} // -- namespace ale
