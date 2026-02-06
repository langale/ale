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
#include <ale/lexer/TokenVector.hpp>
#include <ale/parser/utils/result.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/variables.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticDivisionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticModulusNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/unary_nodes/PositiveNode.hpp>
#include <ale/ast/unary_nodes/NegationNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/zero_ary_nodes/TrueNode.hpp>
#include <ale/ast/zero_ary_nodes/FalseNode.hpp>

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
parse_arithmetic_expression_1(lexer::TokenVector& tokens, size_t i);

/* -------------------------------------------------------------------------- */

using NAry = ast::NAryNode;
using Addition = ast::ArithmeticAdditionNode;
using Subtraction = ast::ArithmeticSubtractionNode;
using Multiplication = ast::ArithmeticMultiplicationNode;
using Division = ast::ArithmeticDivisionNode;
using Exponentiation = ast::ArithmeticExponentiationNode;
using Modulus = ast::ArithmeticModulusNode;
using SubscriptedVariable = ast::SubscriptedVariableNode;

using Unary = ast::UnaryNode;
using Negation = ast::NegationNode;
using Negative = ast::NegativeNode;
using Positive = ast::PositiveNode;

using ZeroAry = ast::ZeroAryNode;
using Literal = ast::LiteralNode;
using Variable = ast::VariableNode;
using True = ast::TrueNode;
using False = ast::FalseNode;

/* -------------------------------------------------------------------------- */

template <typename T>
[[nodiscard]] inline std::optional<T> parse_value(const std::string& s)
{
	T value;
	const auto parse_result = std::from_chars(&s[0], (&s[s.size() - 1]) + 1, value);
	if (parse_result.ec == std::errc::invalid_argument) {
		return {};
	}
	return {value};
}

[[nodiscard]] inline std::optional<std::unique_ptr<Literal>>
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
parse_arithmetic_expression_4(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::Literal_Number) {
		return MatchedRule{
			.node = *parse_value(tokens[lexer::Token{i}]),
			.next_token = i + 1,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::True) {
		return MatchedRule{
			.node = std::make_unique<True>(),
			.next_token = i + 1,
			.is_parenthesized = false
		};
	}
	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::False) {
		return MatchedRule{
			.node = std::make_unique<False>(),
			.next_token = i + 1,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::Identifier) {
		result res_ = try_parse_subscripted_variable_or_variable(tokens, i);
		if (result_is_match_error(res_)) {
			return append_error(
				std::move(res_),
				rule_t::Parse_Expression_Arithmetic,
				error_t::Expected_Variable,
				"Expected subscripted variable or a variable.",
				i
			);
		}
		if (result_is_matched_node(res_)) {
			auto res = std::move(std::get<MatchedRule>(res_));
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}
	}

	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::Parenthesis_Left) {
		++i;
		result res_ = parse_boolean_expression(tokens, i);
		if (result_is_match_error(res_)) {
			return append_error(
				std::move(res_),
				rule_t::Parse_Expression_Arithmetic,
				error_t::Expected_Expression_Boolean,
				"Expected boolean expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Arithmetic},
				.errors = {error_t::Expected_Expression_Boolean},
				.messages = {"Expected boolean expression."},
				.program_token_numbers = {i}
			};
		}

		auto res = std::move(std::get<MatchedRule>(res_));
		i = res.next_token;
		if (tokens[lexer::TokenType{i}] !=
			lexer::token_type_t::Parenthesis_Right) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Arithmetic},
				.errors = {error_t::Expected_Parenthesis_Right},
				.messages = {std::format(
					"Expected parenthesis right ')'. Instead found: '{}'.",
					lexer::token_type_to_string(tokens[lexer::TokenType{i}])
				)},
				.program_token_numbers = {i}
			};
		}

		++i;
		return MatchedRule{
			.node = std::move(res.node),
			.next_token = i,
			.is_parenthesized = true
		};
	}

	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::Op_Minus) {
		++i;
		result res_ = parse_arithmetic_expression_4(tokens, i);
		if (result_is_match_error(res_)) {
			return append_error(
				std::move(res_),
				rule_t::Parse_Expression_Arithmetic,
				error_t::Expected_Expression_Arithmetic,
				"Expected arithmetic expression after unary '-'.",
				i
			);
		}
		if (result_is_unmatched_rule(res_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Arithmetic},
				.errors = {error_t::Expected_Expression_Arithmetic},
				.messages = {"Expected arithmetic expression after unary '-'."},
				.program_token_numbers = {i}
			};
		}

		auto res = std::move(std::get<MatchedRule>(res_));

		auto neg = std::make_unique<Negative>();
		neg->set_child(std::move(res.node));
		return MatchedRule{
			.node = std::move(neg),
			.next_token = res.next_token,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::Op_Plus) {
		++i;
		result res_ = parse_arithmetic_expression_4(tokens, i);
		if (result_is_match_error(res_)) {
			return append_error(
				std::move(res_),
				rule_t::Parse_Expression_Arithmetic,
				error_t::Expected_Expression_Arithmetic,
				"Expected arithmetic expression after '+'.",
				i
			);
		}
		if (result_is_unmatched_rule(res_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Arithmetic},
				.errors = {error_t::Expected_Expression_Arithmetic},
				.messages = {"Expected arithmetic expression after '+'."},
				.program_token_numbers = {i}
			};
		}

		auto res = std::move(std::get<MatchedRule>(res_));

		auto pos = std::make_unique<Positive>();
		pos->set_child(std::move(res.node));
		return MatchedRule{
			.node = std::move(pos),
			.next_token = res.next_token,
			.is_parenthesized = false
		};
	}

	if (tokens[lexer::TokenType{i}] == lexer::token_type_t::Op_Log_Not) {
		++i;
		result res_ = parse_arithmetic_expression_4(tokens, i);
		if (result_is_match_error(res_)) {
			return append_error(
				std::move(res_),
				rule_t::Parse_Expression_Arithmetic,
				error_t::Expected_Expression_Arithmetic,
				"Expected arithmetic expression after 'not'.",
				i
			);
		}
		if (result_is_unmatched_rule(res_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Arithmetic},
				.errors = {error_t::Expected_Expression_Arithmetic},
				.messages = {"Expected arithmetic expression after 'not'."},
				.program_token_numbers = {i}
			};
		}

		auto res = std::move(std::get<MatchedRule>(res_));

		auto op = std::make_unique<Negation>();
		op->set_child(std::move(res.node));
		return MatchedRule{
			.node = std::move(op),
			.next_token = res.next_token,
			.is_parenthesized = false
		};
	}

	return UnmatchedRule{};
}

[[nodiscard]] result
parse_arithmetic_expression_3(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	result res_left_ = parse_arithmetic_expression_4(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_t::Parse_Expression_Arithmetic,
			error_t::Expected_Expression_Arithmetic,
			"Expected arithmetic expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return EndOfProgram{};
	}

	auto res_left = std::move(std::get<MatchedRule>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_t t)
	{
		return t == lexer::token_type_t::Op_Circumflex or
			   t == lexer::token_type_t::Op_Percentage;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size<lexer::Token>() and
		   is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_arithmetic_expression_4(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_t::Parse_Expression_Arithmetic,
				error_t::Expected_Expression_Arithmetic,
				"Expected arithmetic expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Arithmetic},
				.errors = {error_t::Expected_Expression_Arithmetic},
				.messages = {std::format(
					"Expected more arithmetic expression after token '{}'.",
					token_type_to_string(tokens[lexer::TokenType{i}])
				)},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedRule>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<NAry> op;
		if (tokens[lexer::TokenType{op_i}] ==
			lexer::token_type_t::Op_Circumflex) {
			op = std::make_unique<Exponentiation>();
		}
		else if (tokens[lexer::TokenType{op_i}] ==
				 lexer::token_type_t::Op_Percentage) {
			op = std::make_unique<Modulus>();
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
							 : MatchedRule{
								   .node = std::move(parent),
								   .next_token = i,
								   .is_parenthesized = false
							   };
}

[[nodiscard]] result
parse_arithmetic_expression_2(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	result res_left_ = parse_arithmetic_expression_3(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_t::Parse_Expression_Arithmetic,
			error_t::Expected_Expression_Arithmetic,
			"Expected arithmetic expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return EndOfProgram{};
	}

	auto res_left = std::move(std::get<MatchedRule>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_t t)
	{
		return t == lexer::token_type_t::Op_Asterisk or
			   t == lexer::token_type_t::Op_Slash;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size<lexer::Token>() and
		   is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_arithmetic_expression_3(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_t::Parse_Expression_Arithmetic,
				error_t::Expected_Expression_Arithmetic,
				"Expected arithmetic expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Arithmetic},
				.errors = {error_t::Expected_Expression_Arithmetic},
				.messages = {std::format(
					"Expected more arithmetic expression after token '{}'.",
					token_type_to_string(tokens[lexer::TokenType{i}])
				)},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedRule>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<NAry> op;
		if (tokens[lexer::TokenType{op_i}] ==
			lexer::token_type_t::Op_Asterisk) {
			op = std::make_unique<Multiplication>();
		}
		else if (tokens[lexer::TokenType{op_i}] ==
				 lexer::token_type_t::Op_Slash) {
			op = std::make_unique<Division>();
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
							 : MatchedRule{
								   .node = std::move(parent),
								   .next_token = i,
								   .is_parenthesized = false
							   };
}

[[nodiscard]] result
parse_arithmetic_expression_1(lexer::TokenVector& tokens, size_t i)
{
	if (i == tokens.size<lexer::Token>()) {
		return EndOfProgram{};
	}

	result res_left_ = parse_arithmetic_expression_2(tokens, i);
	if (result_is_match_error(res_left_)) {
		return append_error(
			std::move(res_left_),
			rule_t::Parse_Expression_Arithmetic,
			error_t::Expected_Expression_Arithmetic,
			"Expected arithmetic expression.",
			i
		);
	}
	if (result_is_unmatched_rule(res_left_)) {
		return EndOfProgram{};
	}

	auto res_left = std::move(std::get<MatchedRule>(res_left_));
	i = res_left.next_token;

	const auto is_op = [](const lexer::token_type_t t)
	{
		return t == lexer::token_type_t::Op_Plus or
			   t == lexer::token_type_t::Op_Minus;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size<lexer::Token>() and
		   is_op(tokens[lexer::TokenType{i}])) {
		const size_t op_i = i;

		++i;
		result res_right_ = parse_arithmetic_expression_2(tokens, i);
		if (result_is_match_error(res_right_)) {
			return append_error(
				std::move(res_right_),
				rule_t::Parse_Expression_Arithmetic,
				error_t::Expected_Expression_Arithmetic,
				"Expected arithmetic expression.",
				i
			);
		}
		if (result_is_unmatched_rule(res_right_)) {
			return MatchError{
				.rules = {rule_t::Parse_Expression_Arithmetic},
				.errors = {error_t::Expected_Expression_Arithmetic},
				.messages = {std::format(
					"Expected more arithmetic expression after token '{}'.",
					token_type_to_string(tokens[lexer::TokenType{i}])
				)},
				.program_token_numbers = {i}
			};
		}

		auto res_right = std::move(std::get<MatchedRule>(res_right_));
		i = res_right.next_token;

		std::unique_ptr<NAry> op;
		if (tokens[lexer::TokenType{op_i}] == lexer::token_type_t::Op_Plus) {
			op = std::make_unique<Addition>();
		}
		else if (tokens[lexer::TokenType{op_i}] ==
				 lexer::token_type_t::Op_Minus) {
			op = std::make_unique<Subtraction>();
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
							 : MatchedRule{
								   .node = std::move(parent),
								   .next_token = i,
								   .is_parenthesized = false
							   };
}

result parse_arithmetic_expression(lexer::TokenVector& tokens, const size_t i)
{
	return parse_arithmetic_expression_1(tokens, i);
}

} // namespace parser
} // namespace ale
