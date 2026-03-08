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

#include <ale/logger/macros.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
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
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/zero_ary_nodes/TrueNode.hpp>
#include <ale/ast/zero_ary_nodes/FalseNode.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/utils/messages.hpp>
#include <ale/parser/utils/unexpected_token.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/sequence.hpp>
#include <ale/parser/compounds.hpp>

namespace ale {
namespace parser {

[[nodiscard]] ParseResult
parse_arithmetic_expression_1(lexer::TokenVector& tokens, size_t i);

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e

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
using LiteralUnsignedInteger = ast::LiteralUnsignedIntegerNode;
using LiteralSignedInteger = ast::LiteralSignedIntegerNode;
using LiteralDecimal = ast::LiteralDecimalNode;
using Variable = ast::VariableNode;
using True = ast::TrueNode;
using False = ast::FalseNode;

/* -------------------------------------------------------------------------- */

#define ERROR_PARSING_ARITHMETIC_EXPR(type)                                    \
	"Error when parsing an arithmetic expression (" type ")."

#define EXPECTED_ARITHMETIC_EXPR "Error when parsing an arithmetic expression."

#define EXPECTED_ARITHMETIC_EXPR_T(type, token)                                \
	msg_expected_x_after_token_t("arithmetic expression (" type ")", token)

#define EXPECTED_BOOLEAN_EXPR(token)                                           \
	msg_expected_x_after_token_t("boolean expression", token)

/* -------------------------------------------------------------------------- */

template <typename type_t>
[[nodiscard]] static std::optional<type_t> parse_value(const std::string& s)
{
	type_t value;
	const auto parse_result =
		std::from_chars(s.data(), s.data() + s.size(), value);

	if (parse_result.ec == std::errc::invalid_argument) {
		return {};
	}
	return {value};
}

[[nodiscard]] static ast::node_type_e value_type(const std::string& s)
{
	if (s.find('.') == std::string::npos) {
		if (s.find('-') == std::string::npos) {
			return ast::node_type_e::Literal_Unsigned_Integer;
		}
		return ast::node_type_e::Literal_Signed_Integer;
	}
	return ast::node_type_e::Literal_Decimal;
}

[[nodiscard]] static std::unique_ptr<LiteralUnsignedInteger>
parse_value_unsigned_integer(const std::string& s)
{
#if defined DEBUG
	assert(s.find('.') == std::string::npos);
	assert(s.find('-') == std::string::npos);
#endif
	if (const auto r = parse_value<uint64_t>(s); r.has_value()) {
		auto n = std::make_unique<LiteralUnsignedInteger>();
		n->set_value(*r);
		n->set_num_bits(ast::bits_e::b64);
		return n;
	}
	return nullptr;
}

[[nodiscard]] static std::unique_ptr<LiteralSignedInteger>
parse_value_signed_integer(const std::string& s)
{
#if defined DEBUG
	assert(s.find('.') == std::string::npos);
	assert(s.find('-') != std::string::npos);
#endif
	if (const auto r = parse_value<int64_t>(s); r.has_value()) {
		auto n = std::make_unique<LiteralSignedInteger>();
		n->set_value(*r);
		n->set_num_bits(ast::bits_e::b64);
		return n;
	}
	return nullptr;
}

[[nodiscard]] static std::unique_ptr<LiteralDecimal>
parse_value_decimal(const std::string& s)
{
#if defined DEBUG
	assert(s.find('.') != std::string::npos);
#endif
	if (const auto r = parse_value<double>(s); r.has_value()) {
		auto n = std::make_unique<LiteralDecimal>();
		n->set_value(*r);
		n->set_num_bits(ast::bits_e::b64);
		return n;
	}
	return nullptr;
}

/* -------------------------------------------------------------------------- */

[[nodiscard]] ParseResult
parse_arithmetic_expression_5(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Arithmetic_5};
	}

	ALE_PRINT_LOC2(
		logger::println, "Found '{}' at token {}.", tokens[TokenType{i}], i
	);

	if (tokens[TokenType{i}] == token_type_e::Literal_Number) {
		ALE_PRINT_LOC2(
			logger::println, "Found literal number: {}", tokens[Token{i}]
		);

		const auto type = value_type(tokens[Token{i}]);
		if (type == ast::node_type_e::Literal_Unsigned_Integer) {
			auto val = parse_value_unsigned_integer(tokens[Token{i}]);
#if defined DEBUG
			assert(val != nullptr);
#endif
			return MatchedRule{
				.node = std::move(val),
				.next_token = i + 1,
				.is_parenthesized = false
			};
		}
		if (type == ast::node_type_e::Literal_Signed_Integer) {
			auto val = parse_value_signed_integer(tokens[Token{i}]);
#if defined DEBUG
			assert(val != nullptr);
#endif
			return MatchedRule{
				.node = std::move(val),
				.next_token = i + 1,
				.is_parenthesized = false
			};
		}

		auto val = parse_value_decimal(tokens[Token{i}]);
#if defined DEBUG
		assert(val != nullptr);
#endif
		return MatchedRule{
			.node = std::move(val),
			.next_token = i + 1,
			.is_parenthesized = false
		};
	}

	if (tokens[TokenType{i}] == token_type_e::Literal_True) {
		return MatchedRule{
			.node = std::make_unique<True>(),
			.next_token = i + 1,
			.is_parenthesized = false
		};
	}

	if (tokens[TokenType{i}] == token_type_e::Literal_False) {
		return MatchedRule{
			.node = std::make_unique<False>(),
			.next_token = i + 1,
			.is_parenthesized = false
		};
	}

	if (tokens[TokenType{i}] == token_type_e::Identifier) {
		ALE_PRINT_LOC(
			logger::println,
			"Found an identifier. Try matching a variable list element."
		);

		ParseResult res_w = parse_variable_list_element(tokens, i);

		ALE_PRINT_LOC(
			logger::println, "After trying to matching a variable list element."
		);

		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			res_w,
			rule_e::Parse_Expression_Arithmetic_5,
			error_e::Expected_Sequence_Type,
			"Error when parsing a sequence."
		);

		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			return MatchedRule{
				.node = std::move(res.node),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}
	}

	if (tokens[TokenType{i}] == token_type_e::Parenthesis_Left) {

		ALE_PRINT_LOC(logger::println, "Try matching a Boolean expression.");
		ParseResult res_w = parse_boolean_expression(tokens, i + 1);
		ALE_PRINT_LOC(
			logger::println, "After trying to match a Boolean expression."
		);

		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			res_w,
			rule_e::Parse_Expression_Arithmetic_5,
			error_e::Expected_Expression_Boolean,
			"Error when parsing a Boolean expression."
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			logger::println,
			res_w,
			rule_e::Parse_Expression_Boolean,
			MatchError{
				.rules = {rule_e::Parse_Expression_Arithmetic_5},
				.errors = {error_e::Expected_Expression_Boolean},
				.messages = {"Expected Boolean expression."},
				.program_token_numbers = {i}
			}
		);

		auto res = std::move(std::get<MatchedRule>(res_w));
		i = res.next_token;

		ALE_UNEXPECTED_END_OF_INPUT(
			logger::println,
			rule_e::Parse_Expression_Arithmetic_4,
			"Expected more arithmetic expression (4)."
		);

		ALE_PRINT_LOC2(logger::println, "Next token number to inspect: {}.", i);
		ALE_PRINT_LOC2(
			logger::println, "Next token to inspect: {}.", tokens[TokenType{i}]
		);

		ALE_ENFORCE_TOKEN(
			logger::println,
			token_type_e::Parenthesis_Right,
			rule_e::Parse_Expression_Arithmetic_4
		);

		return MatchedRule{
			.node = std::move(res.node),
			.next_token = i + 1,
			.is_parenthesized = true
		};
	}

	if (tokens[TokenType{i}] == token_type_e::Square_Bracket_Left) {
		ALE_PRINT_LOC(logger::println, "Try matching a nested sequence.");
		ParseResult res_w = parse_sequence_nested(tokens, i);
		ALE_PRINT_LOC(
			logger::println, "After trying to match a nested sequence."
		);

		if (result_is_match_error(res_w)) {
			const auto& res = std::get<MatchError>(res_w);
			if (res.errors.front() != error_e::Unexpected_End_Of_Program) {
				ALE_RESULT_IS_MATCH_ERROR(
					logger::println,
					res_w,
					rule_e::Parse_Expression_Arithmetic_5,
					error_e::Expected_Sequence_Nested,
					"Error when parsing a nested sequence."
				);
			}
		}

		if (result_is_matched_rule(res_w)) {
			ALE_PRINT_LOC(logger::println, "A nested sequence matched.");
			return res_w;
		}
	}

	ALE_PRINT_LOC2(
		logger::println,
		"Current rule '{}', at token {}, could not be matched.",
		rule_e::Parse_Expression_Arithmetic_5,
		i
	);

	return UnmatchedRule{.rule = rule_e::Parse_Expression_Arithmetic_5};
}

[[nodiscard]] ParseResult
parse_arithmetic_expression_4(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Arithmetic_4};
	}

	ALE_PRINT_LOC2(
		logger::println, "Found '{}' at token {}.", tokens[TokenType{i}], i
	);

	if (tokens[TokenType{i}] == token_type_e::Dash) {
		ALE_PRINT_LOC(logger::println, "Found unary minus token.");

		ParseResult res_w = parse_arithmetic_expression_5(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			res_w,
			rule_e::Parse_Expression_Arithmetic_4,
			error_e::Expected_Expression_Arithmetic,
			EXPECTED_ARITHMETIC_EXPR
		);
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			auto neg = std::make_unique<Negative>();
			neg->set_child(std::move(res.node));
			return MatchedRule{
				.node = std::move(neg),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}

		res_w = parse_arithmetic_expression_4(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			res_w,
			rule_e::Parse_Expression_Arithmetic_4,
			error_e::Expected_Expression_Arithmetic,
			EXPECTED_ARITHMETIC_EXPR
		);
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			auto neg = std::make_unique<Negative>();
			neg->set_child(std::move(res.node));
			return MatchedRule{
				.node = std::move(neg),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}

		return MatchError{
			.rules =
				{rule_e::Parse_Expression_Arithmetic_4,
				 rule_e::Parse_Expression_Arithmetic_4},
			.errors =
				{unexpected_token_error(tokens[TokenType{i + 1}]),
				 error_e::Expected_Expression_Arithmetic},
			.messages =
				{msg_found_unexpected_token_t(tokens[TokenType{i + 1}]),
				 EXPECTED_BOOLEAN_EXPR(token_type_e::Plus)},
			.program_token_numbers = {i + 1, i}
		};
	}

	if (tokens[TokenType{i}] == token_type_e::Plus) {
		ALE_PRINT_LOC(logger::println, "Found unary plus token.");

		ParseResult res_w = parse_arithmetic_expression_5(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			res_w,
			rule_e::Parse_Expression_Arithmetic_4,
			error_e::Expected_Expression_Arithmetic,
			EXPECTED_ARITHMETIC_EXPR
		);
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			auto neg = std::make_unique<Positive>();
			neg->set_child(std::move(res.node));
			return MatchedRule{
				.node = std::move(neg),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}

		res_w = parse_arithmetic_expression_4(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			res_w,
			rule_e::Parse_Expression_Arithmetic_4,
			error_e::Expected_Expression_Arithmetic,
			EXPECTED_ARITHMETIC_EXPR
		);
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			auto neg = std::make_unique<Positive>();
			neg->set_child(std::move(res.node));
			return MatchedRule{
				.node = std::move(neg),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}

		return MatchError{
			.rules =
				{rule_e::Parse_Expression_Arithmetic_4,
				 rule_e::Parse_Expression_Arithmetic_4},
			.errors =
				{unexpected_token_error(tokens[TokenType{i + 1}]),
				 error_e::Expected_Expression_Arithmetic},
			.messages =
				{msg_found_unexpected_token_t(tokens[TokenType{i + 1}]),
				 EXPECTED_BOOLEAN_EXPR(token_type_e::Plus)},
			.program_token_numbers = {i + 1, i}
		};
	}

	if (tokens[TokenType{i}] == token_type_e::Not) {
		ALE_PRINT_LOC(logger::println, "Found unary not token.");

		ParseResult res_w = parse_arithmetic_expression_5(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			res_w,
			rule_e::Parse_Expression_Arithmetic_4,
			error_e::Expected_Expression_Arithmetic,
			EXPECTED_ARITHMETIC_EXPR
		);
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			auto neg = std::make_unique<Negation>();
			neg->set_child(std::move(res.node));
			return MatchedRule{
				.node = std::move(neg),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}

		res_w = parse_arithmetic_expression_4(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			res_w,
			rule_e::Parse_Expression_Arithmetic_4,
			error_e::Expected_Expression_Arithmetic,
			EXPECTED_ARITHMETIC_EXPR
		);
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			auto neg = std::make_unique<Negation>();
			neg->set_child(std::move(res.node));
			return MatchedRule{
				.node = std::move(neg),
				.next_token = res.next_token,
				.is_parenthesized = false
			};
		}

		return MatchError{
			.rules =
				{rule_e::Parse_Expression_Arithmetic_4,
				 rule_e::Parse_Expression_Arithmetic_4},
			.errors =
				{unexpected_token_error(tokens[TokenType{i + 1}]),
				 error_e::Expected_Expression_Arithmetic},
			.messages =
				{msg_found_unexpected_token_t(tokens[TokenType{i + 1}]),
				 EXPECTED_BOOLEAN_EXPR(token_type_e::Plus)},
			.program_token_numbers = {i + 1, i}
		};
	}

	return parse_arithmetic_expression_5(tokens, i);
}

[[nodiscard]] ParseResult
parse_arithmetic_expression_3(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		ALE_PRINT_LOC(logger::println, "Reached end of program.");
		return EndOfProgram{.rule = rule_e::Parse_Expression_Arithmetic_3};
	}

	ParseResult left_w = parse_arithmetic_expression_4(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Arithmetic_3,
		error_e::Expected_Expression_Arithmetic,
		ERROR_PARSING_ARITHMETIC_EXPR("4")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Arithmetic_4,
		MatchError{
			.rules =
				{rule_e::Parse_Expression_Arithmetic_4,
				 rule_e::Parse_Expression_Arithmetic_3},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Expression_Arithmetic},
			.messages =
				{msg_found_unexpected_token_t(tokens[TokenType{i}]),
				 EXPECTED_ARITHMETIC_EXPR_T("4", tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Caret or t == token_type_e::Percentage;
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

		ParseResult right_w = parse_arithmetic_expression_4(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Arithmetic_3,
			error_e::Expected_Expression_Arithmetic,
			ERROR_PARSING_ARITHMETIC_EXPR("4")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Arithmetic_4,
			MatchError{
				.rules =
					{rule_e::Parse_Expression_Arithmetic_4,
					 rule_e::Parse_Expression_Arithmetic_3},
				.errors =
					{unexpected_token_error(tokens[TokenType{i + 1}]),
					 error_e::Expected_Expression_Arithmetic},
				.messages =
					{msg_found_unexpected_token_t(tokens[TokenType{i + 1}]),
					 EXPECTED_ARITHMETIC_EXPR_T("4", tokens[TokenType{i}])},
				.program_token_numbers = {i + 1, i}
			}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		i = right.next_token;

		std::unique_ptr<NAry> op;
		if (tokens[TokenType{op_i}] == token_type_e::Caret) {
			op = std::make_unique<Exponentiation>();
		}
		else if (tokens[TokenType{op_i}] == token_type_e::Percentage) {
			op = std::make_unique<Modulus>();
		}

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

	return parent == nullptr ? std::move(left)
							 : MatchedRule{
								   .node = std::move(parent),
								   .next_token = i,
								   .is_parenthesized = false
							   };
}

[[nodiscard]] ParseResult
parse_arithmetic_expression_2(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Arithmetic_2};
	}

	ParseResult left_w = parse_arithmetic_expression_3(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Arithmetic_2,
		error_e::Expected_Expression_Arithmetic,
		ERROR_PARSING_ARITHMETIC_EXPR("3")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Arithmetic_3,
		MatchError{
			.rules =
				{rule_e::Parse_Expression_Arithmetic_3,
				 rule_e::Parse_Expression_Arithmetic_2},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Expression_Arithmetic},
			.messages =
				{msg_found_unexpected_token_t(tokens[TokenType{i}]),
				 EXPECTED_ARITHMETIC_EXPR_T("3", tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Asterisk or t == token_type_e::Slash;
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

		ParseResult right_w = parse_arithmetic_expression_3(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Arithmetic_2,
			error_e::Expected_Expression_Arithmetic,
			ERROR_PARSING_ARITHMETIC_EXPR("3")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Arithmetic_3,
			MatchError{
				.rules =
					{rule_e::Parse_Expression_Arithmetic_3,
					 rule_e::Parse_Expression_Arithmetic_2},
				.errors =
					{unexpected_token_error(tokens[TokenType{i + 1}]),
					 error_e::Expected_Expression_Arithmetic},
				.messages =
					{msg_found_unexpected_token_t(tokens[TokenType{i + 1}]),
					 EXPECTED_ARITHMETIC_EXPR_T("3", tokens[TokenType{i}])},
				.program_token_numbers = {i + 1, i}
			}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		i = right.next_token;

		std::unique_ptr<NAry> op;
		if (tokens[TokenType{op_i}] == token_type_e::Asterisk) {
			op = std::make_unique<Multiplication>();
		}
		else if (tokens[TokenType{op_i}] == token_type_e::Slash) {
			op = std::make_unique<Division>();
		}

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

	return parent == nullptr ? std::move(left)
							 : MatchedRule{
								   .node = std::move(parent),
								   .next_token = i,
								   .is_parenthesized = false
							   };
}

[[nodiscard]] ParseResult
parse_arithmetic_expression_1(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);

	if (i == tokens.size()) {
		return EndOfProgram{.rule = rule_e::Parse_Expression_Arithmetic_1};
	}

	ALE_PRINT_LOC(logger::println, "Try matching an arithmetic expression 2");
	ParseResult left_w = parse_arithmetic_expression_2(tokens, i);
	ALE_PRINT_LOC(
		logger::println, "After trying to match an arithmetic expression 2"
	);

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Arithmetic_1,
		error_e::Expected_Expression_Arithmetic,
		ERROR_PARSING_ARITHMETIC_EXPR("2")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		logger::println,
		left_w,
		rule_e::Parse_Expression_Arithmetic_2,
		MatchError{
			.rules =
				{rule_e::Parse_Expression_Arithmetic_2,
				 rule_e::Parse_Expression_Arithmetic_1},
			.errors =
				{unexpected_token_error(tokens[TokenType{i}]),
				 error_e::Expected_Expression_Arithmetic},
			.messages =
				{msg_found_unexpected_token_t(tokens[TokenType{i}]),
				 EXPECTED_ARITHMETIC_EXPR_T("2", tokens[TokenType{i}])},
			.program_token_numbers = {i, i}
		}
	);

	ALE_PRINT_LOC(
		logger::println, "Successfully matched an arithmetic expression 2"
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Plus or t == token_type_e::Dash;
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

		ParseResult right_w = parse_arithmetic_expression_2(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Arithmetic_1,
			error_e::Expected_Expression_Arithmetic,
			ERROR_PARSING_ARITHMETIC_EXPR("2")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			logger::println,
			right_w,
			rule_e::Parse_Expression_Arithmetic_2,
			MatchError{
				.rules =
					{rule_e::Parse_Expression_Arithmetic_2,
					 rule_e::Parse_Expression_Arithmetic_1},
				.errors =
					{unexpected_token_error(tokens[TokenType{i + 1}]),
					 error_e::Expected_Expression_Arithmetic},
				.messages =
					{msg_found_unexpected_token_t(tokens[TokenType{i + 1}]),
					 EXPECTED_ARITHMETIC_EXPR_T("2", tokens[TokenType{i}])},
				.program_token_numbers = {i + 1, i}
			}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		i = right.next_token;

		std::unique_ptr<NAry> op;
		if (tokens[TokenType{op_i}] == token_type_e::Plus) {
			op = std::make_unique<Addition>();
		}
		else if (tokens[TokenType{op_i}] == token_type_e::Dash) {
			op = std::make_unique<Subtraction>();
		}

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

	return parent == nullptr ? std::move(left)
							 : MatchedRule{
								   .node = std::move(parent),
								   .next_token = i,
								   .is_parenthesized = false
							   };
}

ParseResult
parse_arithmetic_expression(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(logger::println, i);
	return parse_arithmetic_expression_1(tokens, i);
}

} // namespace parser
} // namespace ale
