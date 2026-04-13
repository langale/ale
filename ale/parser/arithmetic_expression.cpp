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

#include <ale/parser/Parser.hpp>

#if defined DEBUG
#include <cassert>
#endif
#include <string>
using namespace std::string_literals;

#include <optional>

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
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/unary_nodes/PositiveNode.hpp>
#include <ale/ast/unary_nodes/NegationNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>
#include <ale/ast/zero_ary_nodes/TrueNode.hpp>
#include <ale/ast/zero_ary_nodes/FalseNode.hpp>
#include <ale/ast/utils/string_to_numeric_node.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/utils/messages.hpp>
#include <ale/parser/utils/unexpected_token.hpp>
#include <ale/parser/utils/macros.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

using TokenType = lexer::TokenType;
using Token = lexer::Token;
using LineNum = lexer::LineNum;
#define token_type_e lexer::token_type_e
#define node_type_e ast::node_type_e

/* -------------------------------------------------------------------------- */

using Node = ast::Node;

using NAry = ast::NAryNode;
using Addition = ast::ArithmeticAdditionNode;
using Subtraction = ast::ArithmeticSubtractionNode;
using Multiplication = ast::ArithmeticMultiplicationNode;
using Division = ast::ArithmeticDivisionNode;
using Exponentiation = ast::ArithmeticExponentiationNode;
using Modulus = ast::ArithmeticModulusNode;
using SubscriptedVariable = ast::SubscriptedVariableNode;

using Sequence = ast::SequenceNode;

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

#define aleprln logger::println

/* -------------------------------------------------------------------------- */

#define ERROR_PARSING_ARITHMETIC_EXPR(type)                                    \
	"Error when parsing an arithmetic expression (" type ")"

#define EXPECTED_ARITHMETIC_EXPR(type, token)                                  \
	msg_expected_x_after_token_t("arithmetic expression (" type ")", token)

#define EXPECTED_BOOLEAN_EXPR(type, token)                                     \
	msg_expected_x_after_token_t("boolean expression (" type ")", token)

#define ERROR_PARSING_BOOLEAN_EXPR(type)                                       \
	"Error when parsing a Boolean expression (" type ")"

/* -------------------------------------------------------------------------- */

[[nodiscard]] static node_type_e value_type(const std::string& s)
{
	if (s.find('.') == std::string::npos) {
		if (s.find('-') == std::string::npos) {
			return node_type_e::Literal_Unsigned_Integer;
		}
		return node_type_e::Literal_Signed_Integer;
	}
	return node_type_e::Literal_Decimal;
}

[[nodiscard]] static constexpr bool
is_comparison_operator(const token_type_e t) noexcept
{
	return t == token_type_e::Equal2 or t == token_type_e::Not_Equal or
		   t == token_type_e::Greater_Than_Equal or
		   t == token_type_e::Greater_Than or
		   t == token_type_e::Less_Than_Equal or t == token_type_e::Less_Than;
}

[[nodiscard]] static std::optional<node_type_e>
get_node_type(const token_type_e t) noexcept
{
	switch (t) {
	case token_type_e::Equal2:	  return node_type_e::Comparison_Equal;
	case token_type_e::Not_Equal: return node_type_e::Comparison_Not_Equal;
	case token_type_e::Greater_Than_Equal:
		return node_type_e::Comparison_Greater_Equal;
	case token_type_e::Greater_Than:
		return node_type_e::Comparison_Greater_Than;
	case token_type_e::Less_Than_Equal:
		return node_type_e::Comparison_Less_Equal;
	case token_type_e::Less_Than:  return node_type_e::Comparison_Less_Than;
	case token_type_e::Ampersand2: return node_type_e::Logical_And;
	case token_type_e::Pipe2:	   return node_type_e::Logical_Or;
	default:					   return {};
	}
}

template <typename callable_t>
[[nodiscard]] static bool is_sequence_operator(
	const lexer::TokenVector& tokens, const size_t i, const callable_t& func
)
{
	if (i + 2 >= tokens.size()) {
		return false;
	}

	const auto operator1 = tokens[TokenType{i}];
	if (not func(operator1)) {
		return false;
	}
	const auto dots = tokens[TokenType{i + 1}];
	if (dots != token_type_e::Dot3) {
		return false;
	}
	const auto operator2 = tokens[TokenType{i + 2}];
	if (not func(operator2)) {
		return false;
	}
	return operator1 == operator2;
}

/* -------------------------------------------------------------------------- */

ParseResult Parser::parse_arithmetic_expression_7(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Arithmetic_7);
	}

	ALE_PRINT_LOC2(
		aleprln, "Found '{}' at token {}.", m_tokens[TokenType{p.i}], p.i
	);

	if (m_tokens[TokenType{p.i}] == token_type_e::Dash) {
		ALE_PRINT_LOC(aleprln, "Found unary minus token.");

		ParseResult res_w = parse_arithmetic_expression_7(next_params(p.i + 1));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			res_w,
			rule_e::Parse_Expression_Arithmetic_7,
			error_e::Expected_Expression_Arithmetic,
			EXPECTED_ARITHMETIC_EXPR("8", token_type_e::Dash)
		);
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			auto neg = std::make_unique<Negative>();
			neg->set_child(std::move(res.node));
			return make_matched_rule(std::move(neg), res.next_token, false);
		}

		return make_match_error(
			std::vector{
				rule_e::Parse_Expression_Arithmetic_7,
				rule_e::Parse_Expression_Arithmetic_7
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 1}]),
				error_e::Expected_Expression_Arithmetic
			},
			std::vector{
				msg_found_unexpected_token_t(m_tokens[TokenType{p.i + 1}]),
				EXPECTED_ARITHMETIC_EXPR("7", token_type_e::Dash)
			},
			std::vector{p.i + 1, p.i}
		);
	}

	if (m_tokens[TokenType{p.i}] == token_type_e::Plus) {
		ALE_PRINT_LOC(aleprln, "Found unary plus token.");

		ParseResult res_w = parse_arithmetic_expression_7(next_params(p.i + 1));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			res_w,
			rule_e::Parse_Expression_Arithmetic_7,
			error_e::Expected_Expression_Arithmetic,
			EXPECTED_ARITHMETIC_EXPR("7", token_type_e::Plus)
		);
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			auto neg = std::make_unique<Positive>();
			neg->set_child(std::move(res.node));
			return make_matched_rule(std::move(neg), res.next_token, false);
		}

		return make_match_error(
			std::vector{
				rule_e::Parse_Expression_Arithmetic_7,
				rule_e::Parse_Expression_Arithmetic_7
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 1}]),
				error_e::Expected_Expression_Arithmetic
			},
			std::vector{
				msg_found_unexpected_token_t(m_tokens[TokenType{p.i + 1}]),
				EXPECTED_ARITHMETIC_EXPR("7", token_type_e::Plus)
			},
			std::vector{p.i + 1, p.i}
		);
	}

	if (m_tokens[TokenType{p.i}] == token_type_e::Exclamation_Mark) {
		ALE_PRINT_LOC(aleprln, "Found unary not token.");

		ParseResult res_w = parse_arithmetic_expression_7(next_params(p.i + 1));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			res_w,
			rule_e::Parse_Expression_Arithmetic_7,
			error_e::Expected_Expression_Arithmetic,
			EXPECTED_ARITHMETIC_EXPR("7", token_type_e::Exclamation_Mark)
		);
		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			auto neg = std::make_unique<Negation>();
			neg->set_child(std::move(res.node));
			return make_matched_rule(std::move(neg), res.next_token, false);
		}

		return make_match_error(
			std::vector{
				rule_e::Parse_Expression_Arithmetic_7,
				rule_e::Parse_Expression_Arithmetic_7
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 1}]),
				error_e::Expected_Expression_Arithmetic
			},
			std::vector{
				msg_found_unexpected_token_t(m_tokens[TokenType{p.i + 1}]),
				EXPECTED_ARITHMETIC_EXPR("8", token_type_e::Plus)
			},
			std::vector{p.i + 1, p.i}
		);
	}

	ALE_PRINT_LOC2(
		aleprln, "Found '{}' at token {}.", m_tokens[TokenType{p.i}], p.i
	);

	if (m_tokens[TokenType{p.i}] == token_type_e::Number) {
		ALE_PRINT_LOC2(
			aleprln, "Found literal number: {}", m_tokens[Token{p.i}]
		);

		const auto type = value_type(m_tokens[Token{p.i}]);
		if (type == node_type_e::Literal_Unsigned_Integer) {
			auto val = ast::unsigned_integer_node_from_string(
				m_tokens[Token{p.i}], ast::bits_e::B64
			);
#if defined DEBUG
			assert(val != nullptr);
#endif

			return make_matched_rule(std::move(val), p.i + 1, false);
		}
		if (type == node_type_e::Literal_Signed_Integer) {
			auto val = ast::signed_integer_node_from_string(
				m_tokens[Token{p.i}], ast::bits_e::B64
			);
#if defined DEBUG
			assert(val != nullptr);
#endif

			return make_matched_rule(std::move(val), p.i + 1, false);
		}

		auto val = ast::decimal_node_from_string(
			m_tokens[Token{p.i}], ast::bits_e::B64
		);
#if defined DEBUG
		assert(val != nullptr);
#endif

		return make_matched_rule(std::move(val), p.i + 1, false);
	}

	if (m_tokens[TokenType{p.i}] == token_type_e::True) {

		return make_matched_rule(std::make_unique<True>(), p.i + 1, false);
	}

	if (m_tokens[TokenType{p.i}] == token_type_e::False) {

		return make_matched_rule(std::make_unique<False>(), p.i + 1, false);
	}

	if (m_tokens[TokenType{p.i}] == token_type_e::Identifier) {
		ALE_PRINT_LOC(
			aleprln,
			"Found an identifier. Try matching a variable list element."
		);

		ParseResult res_w = parse_variable_list_element(p);

		ALE_PRINT_LOC(
			aleprln, "After trying to matching a variable list element."
		);

		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			res_w,
			rule_e::Parse_Expression_Arithmetic_7,
			error_e::Expected_Sequence_Type,
			"Error when parsing a sequence"
		);

		if (result_is_matched_rule(res_w)) {
			auto res = std::move(std::get<MatchedRule>(res_w));
			return make_matched_rule(
				std::move(res.node), res.next_token, false
			);
		}
	}

	if (m_tokens[TokenType{p.i}] == token_type_e::Parenthesis_Left) {

		ParseResult res_w = parse_boolean_expression(next_params(p.i + 1));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			res_w,
			rule_e::Parse_Expression_Arithmetic_7,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPR("0")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			res_w,
			rule_e::Parse_Expression_Boolean,
			std::vector{rule_e::Parse_Expression_Arithmetic_7},
			std::vector{error_e::Expected_Expression_Boolean},
			std::vector{EXPECTED_BOOLEAN_EXPR("0", m_tokens[TokenType{p.i}])},
			std::vector{p.i}
		);

		auto res = std::move(std::get<MatchedRule>(res_w));
		p.i = res.next_token;

		ALE_UNEXPECTED_END_OF_INPUT(
			aleprln,
			rule_e::Parse_Expression_Arithmetic_7,
			EXPECTED_BOOLEAN_EXPR("0", m_tokens[TokenType{p.i}])
		);

		ALE_ENFORCE_TOKEN(
			aleprln,
			token_type_e::Parenthesis_Right,
			rule_e::Parse_Expression_Arithmetic_4
		);

		return make_matched_rule(std::move(res.node), p.i + 1, true);
	}

	ALE_PRINT_LOC2(
		aleprln,
		"Current rule '{}', at token {}, could not be matched.",
		rule_e::Parse_Expression_Arithmetic_7,
		p.i
	);

	return make_unmatched_rule(rule_e::Parse_Expression_Arithmetic_7);
}

// sequences

ParseResult Parser::parse_boolean_expression_6(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_6);
	}

	ParseResult left_w = parse_arithmetic_expression_7(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_6,
		error_e::Expected_Expression_Arithmetic,
		ERROR_PARSING_ARITHMETIC_EXPR("7")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic,
		std::vector{
			rule_e::Parse_Expression_Arithmetic_7,
			rule_e::Parse_Expression_Boolean_6
		},
		std::vector{
			unexpected_token_error(m_tokens[TokenType{p.i}]),
			error_e::Expected_Expression_Boolean
		},
		std::vector{
			EXPECTED_ARITHMETIC_EXPR("7", m_tokens[TokenType{p.i}]),
			EXPECTED_BOOLEAN_EXPR("6", m_tokens[TokenType{p.i}])
		},
		std::vector{p.i, p.i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	p.i = left.next_token;

	std::unique_ptr<Node> parent;
	if (p.i < m_tokens.size() and
		is_sequence_operator(m_tokens, p.i, is_comparison_operator)) {

		const auto operator_token = m_tokens[TokenType{p.i}];

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", operator_token, p.i
		);
		ALE_PRINT_LOC2(
			aleprln,
			"Operator '{}' found at token {}.",
			m_tokens[TokenType{p.i + 1}],
			p.i + 1
		);
		ALE_PRINT_LOC2(
			aleprln,
			"Operator '{}' found at token {}.",
			m_tokens[TokenType{p.i + 2}],
			p.i + 2
		);

		ParseResult right_w =
			parse_arithmetic_expression_7(next_params(p.i + 3));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			left_w,
			rule_e::Parse_Expression_Boolean_6,
			error_e::Expected_Expression_Arithmetic,
			ERROR_PARSING_ARITHMETIC_EXPR("7")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			left_w,
			rule_e::Parse_Expression_Arithmetic,
			std::vector{
				rule_e::Parse_Expression_Arithmetic_7,
				rule_e::Parse_Expression_Boolean_6
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 3}]),
				error_e::Expected_Expression_Boolean
			},
			std::vector{
				EXPECTED_ARITHMETIC_EXPR("7", m_tokens[TokenType{p.i + 3}]),
				EXPECTED_BOOLEAN_EXPR("6", m_tokens[TokenType{p.i}])
			},
			std::vector{p.i + 3, p.i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		p.i = right.next_token;

		const auto node_type = get_node_type(operator_token);
#if defined DEBUG
		assert(node_type.has_value());
#endif

		auto op = std::make_unique<Sequence>();
		op->set_operator_type(*node_type);

		op->set_left_child(std::move(left.node));
		op->set_right_child(std::move(right.node));
		parent = std::move(op);
	}

	return make_matched_rule(
		(parent == nullptr ? std::move(left.node) : std::move(parent)),
		p.i,
		(parent == nullptr ? left.is_parenthesized : false)
	);
}

ParseResult Parser::parse_boolean_expression_5(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_5);
	}

	ParseResult left_w = parse_boolean_expression_6(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_5,
		error_e::Expected_Expression_Boolean,
		ERROR_PARSING_BOOLEAN_EXPR("6")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_6,
		std::vector{
			rule_e::Parse_Expression_Boolean_6,
			rule_e::Parse_Expression_Boolean_5
		},
		std::vector{
			unexpected_token_error(m_tokens[TokenType{p.i}]),
			error_e::Expected_Expression_Boolean
		},
		std::vector{
			EXPECTED_BOOLEAN_EXPR("6", m_tokens[TokenType{p.i}]),
			EXPECTED_BOOLEAN_EXPR("5", m_tokens[TokenType{p.i}])
		},
		std::vector{p.i, p.i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	p.i = left.next_token;

	static constexpr auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Ampersand2;
	};

	std::unique_ptr<Node> parent;
	if (p.i < m_tokens.size() and is_sequence_operator(m_tokens, p.i, is_op)) {

		ALE_PRINT_LOC2(
			aleprln,
			"Operator '{}' found at token {}.",
			m_tokens[TokenType{p.i}],
			p.i
		);
		ALE_PRINT_LOC2(
			aleprln,
			"Operator '{}' found at token {}.",
			m_tokens[TokenType{p.i + 1}],
			p.i + 1
		);
		ALE_PRINT_LOC2(
			aleprln,
			"Operator '{}' found at token {}.",
			m_tokens[TokenType{p.i + 2}],
			p.i + 2
		);

		ParseResult right_w = parse_boolean_expression_6(next_params(p.i + 3));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_5,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPR("6")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_6,
			std::vector{
				rule_e::Parse_Expression_Boolean_6,
				rule_e::Parse_Expression_Boolean_5
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i}]),
				error_e::Expected_Expression_Boolean
			},
			std::vector{
				EXPECTED_BOOLEAN_EXPR("6", m_tokens[TokenType{p.i + 3}]),
				EXPECTED_BOOLEAN_EXPR("5", m_tokens[TokenType{p.i}])
			},
			std::vector{p.i + 3, p.i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		p.i = right.next_token;

		auto op = std::make_unique<Sequence>();
		op->set_operator_type(node_type_e::Logical_And);

		op->set_left_child(std::move(left.node));
		op->set_right_child(std::move(right.node));
		parent = std::move(op);
	}

	return make_matched_rule(
		(parent == nullptr ? std::move(left.node) : std::move(parent)),
		p.i,
		(parent == nullptr ? left.is_parenthesized : false)
	);
}

ParseResult Parser::parse_boolean_expression_4(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_4);
	}

	ParseResult left_w = parse_boolean_expression_5(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_4,
		error_e::Expected_Expression_Boolean,
		ERROR_PARSING_BOOLEAN_EXPR("5")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_5,
		std::vector{
			rule_e::Parse_Expression_Boolean_5,
			rule_e::Parse_Expression_Boolean_4
		},
		std::vector{
			unexpected_token_error(m_tokens[TokenType{p.i}]),
			error_e::Expected_Expression_Boolean
		},
		std::vector{
			EXPECTED_BOOLEAN_EXPR("5", m_tokens[TokenType{p.i}]),
			EXPECTED_BOOLEAN_EXPR("4", m_tokens[TokenType{p.i}])
		},
		std::vector{p.i, p.i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	p.i = left.next_token;

	static constexpr auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Pipe2;
	};

	std::unique_ptr<Node> parent;
	if (p.i < m_tokens.size() and is_sequence_operator(m_tokens, p.i, is_op)) {

		ALE_PRINT_LOC2(
			aleprln,
			"Operator '{}' found at token {}.",
			m_tokens[TokenType{p.i}],
			p.i
		);
		ALE_PRINT_LOC2(
			aleprln,
			"Operator '{}' found at token {}.",
			m_tokens[TokenType{p.i + 1}],
			p.i + 1
		);
		ALE_PRINT_LOC2(
			aleprln,
			"Operator '{}' found at token {}.",
			m_tokens[TokenType{p.i + 2}],
			p.i + 2
		);

		ParseResult right_w = parse_boolean_expression_5(next_params(p.i + 3));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_4,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPR("5")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_5,
			std::vector{
				rule_e::Parse_Expression_Boolean_5,
				rule_e::Parse_Expression_Boolean_4
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 3}]),
				error_e::Expected_Expression_Boolean
			},
			std::vector{
				EXPECTED_BOOLEAN_EXPR("5", m_tokens[TokenType{p.i + 3}]),
				EXPECTED_BOOLEAN_EXPR("4", m_tokens[TokenType{p.i}])
			},
			std::vector{p.i + 3, p.i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		p.i = right.next_token;

		auto op = std::make_unique<Sequence>();
		op->set_operator_type(node_type_e::Logical_Or);

		op->set_left_child(std::move(left.node));
		op->set_right_child(std::move(right.node));
		parent = std::move(op);
	}

	return make_matched_rule(
		(parent == nullptr ? std::move(left.node) : std::move(parent)),
		p.i,
		(parent == nullptr ? left.is_parenthesized : false)
	);
}

ParseResult Parser::parse_arithmetic_expression_6(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Arithmetic_6);
	}

	ParseResult left_w = parse_boolean_expression_4(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_6,
		error_e::Expected_Expression_Boolean,
		EXPECTED_BOOLEAN_EXPR("4", m_tokens[TokenType{p.i}])
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_4,
		std::vector{
			rule_e::Parse_Expression_Boolean_4,
			rule_e::Parse_Expression_Arithmetic_6
		},
		std::vector{
			unexpected_token_error(m_tokens[TokenType{p.i}]),
			error_e::Expected_Expression_Boolean
		},
		std::vector{
			msg_found_unexpected_token_t(m_tokens[TokenType{p.i}]),
			EXPECTED_BOOLEAN_EXPR("4", m_tokens[TokenType{p.i}])
		},
		std::vector{p.i, p.i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	p.i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Caret or t == token_type_e::Percentage;
	};

	std::unique_ptr<Node> parent;
	if (p.i < m_tokens.size() and is_sequence_operator(m_tokens, p.i, is_op)) {
		const auto operator_token = m_tokens[TokenType{p.i}];

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", operator_token, p.i
		);

		ParseResult right_w = parse_boolean_expression_4(next_params(p.i + 3));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			left_w,
			rule_e::Parse_Expression_Arithmetic_6,
			error_e::Expected_Expression_Boolean,
			EXPECTED_BOOLEAN_EXPR("4", m_tokens[TokenType{p.i + 3}])
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			left_w,
			rule_e::Parse_Expression_Boolean_4,
			std::vector{
				rule_e::Parse_Expression_Boolean_4,
				rule_e::Parse_Expression_Arithmetic_6
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 3}]),
				error_e::Expected_Expression_Boolean
			},
			std::vector{
				msg_found_unexpected_token_t(m_tokens[TokenType{p.i + 3}]),
				EXPECTED_BOOLEAN_EXPR("4", m_tokens[TokenType{p.i}])
			},
			std::vector{p.i + 3, p.i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		p.i = right.next_token;

		auto op = std::make_unique<Sequence>();
		if (operator_token == token_type_e::Caret) {
			op->set_operator_type(node_type_e::Arithmetic_Exponentiation);
		}
		else if (operator_token == token_type_e::Percentage) {
			op->set_operator_type(node_type_e::Arithmetic_Modulus);
		}

		op->set_left_child(std::move(left.node));
		op->set_right_child(std::move(right.node));
		parent = std::move(op);
	}

	return parent == nullptr ? std::move(left)
							 : make_matched_rule(std::move(parent), p.i, false);
}

ParseResult Parser::parse_arithmetic_expression_5(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Arithmetic_5);
	}

	ParseResult left_w = parse_arithmetic_expression_6(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_5,
		error_e::Expected_Expression_Arithmetic,
		ERROR_PARSING_ARITHMETIC_EXPR("6")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_6,
		std::vector{
			rule_e::Parse_Expression_Arithmetic_6,
			rule_e::Parse_Expression_Arithmetic_5
		},
		std::vector{
			unexpected_token_error(m_tokens[TokenType{p.i}]),
			error_e::Expected_Expression_Arithmetic
		},
		std::vector{
			msg_found_unexpected_token_t(m_tokens[TokenType{p.i}]),
			EXPECTED_ARITHMETIC_EXPR("5", m_tokens[TokenType{p.i}])
		},
		std::vector{p.i, p.i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	p.i = left.next_token;

	static constexpr auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Asterisk or t == token_type_e::Slash;
	};

	std::unique_ptr<Node> parent;
	if (p.i < m_tokens.size() and is_sequence_operator(m_tokens, p.i, is_op)) {
		const auto operator_token = m_tokens[TokenType{p.i}];

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", operator_token, p.i
		);

		ParseResult right_w =
			parse_arithmetic_expression_6(next_params(p.i + 3));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Arithmetic_5,
			error_e::Expected_Expression_Arithmetic,
			ERROR_PARSING_ARITHMETIC_EXPR("2")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Arithmetic_6,
			std::vector{
				rule_e::Parse_Expression_Arithmetic_6,
				rule_e::Parse_Expression_Arithmetic_5
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 3}]),
				error_e::Expected_Expression_Arithmetic
			},
			std::vector{
				msg_found_unexpected_token_t(m_tokens[TokenType{p.i + 3}]),
				EXPECTED_ARITHMETIC_EXPR("5", m_tokens[TokenType{p.i}])
			},
			std::vector{p.i + 1, p.i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		p.i = right.next_token;

		auto op = std::make_unique<Sequence>();
		if (operator_token == token_type_e::Asterisk) {
			op->set_operator_type(node_type_e::Arithmetic_Multiplication);
		}
		else if (operator_token == token_type_e::Slash) {
			op->set_operator_type(node_type_e::Arithmetic_Division);
		}

		op->set_left_child(std::move(left.node));
		op->set_right_child(std::move(right.node));
		parent = std::move(op);
	}

	return parent == nullptr ? std::move(left)
							 : make_matched_rule(std::move(parent), p.i, false);
}

ParseResult Parser::parse_arithmetic_expression_4(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Arithmetic_4);
	}

	ParseResult left_w = parse_arithmetic_expression_5(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_4,
		error_e::Expected_Expression_Arithmetic,
		ERROR_PARSING_ARITHMETIC_EXPR("5")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_5,
		std::vector{
			rule_e::Parse_Expression_Arithmetic_5,
			rule_e::Parse_Expression_Arithmetic_4
		},
		std::vector{
			unexpected_token_error(m_tokens[TokenType{p.i}]),
			error_e::Expected_Expression_Arithmetic
		},
		std::vector{
			msg_found_unexpected_token_t(m_tokens[TokenType{p.i}]),
			EXPECTED_ARITHMETIC_EXPR("5", m_tokens[TokenType{p.i}])
		},
		std::vector{p.i, p.i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	p.i = left.next_token;

	static constexpr auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Plus or t == token_type_e::Dash;
	};

	std::unique_ptr<Node> parent;
	if (p.i < m_tokens.size() and is_sequence_operator(m_tokens, p.i, is_op)) {
		const auto operator_token = m_tokens[TokenType{p.i}];

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", operator_token, p.i
		);

		ParseResult right_w =
			parse_arithmetic_expression_5(next_params(p.i + 3));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Arithmetic_4,
			error_e::Expected_Expression_Arithmetic,
			ERROR_PARSING_ARITHMETIC_EXPR("2")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Arithmetic_5,
			std::vector{
				rule_e::Parse_Expression_Arithmetic_5,
				rule_e::Parse_Expression_Arithmetic_4
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 3}]),
				error_e::Expected_Expression_Arithmetic
			},
			std::vector{
				msg_found_unexpected_token_t(m_tokens[TokenType{p.i + 3}]),
				EXPECTED_ARITHMETIC_EXPR("5", m_tokens[TokenType{p.i}])
			},
			std::vector{p.i + 1, p.i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		p.i = right.next_token;

		auto op = std::make_unique<Sequence>();
		if (operator_token == token_type_e::Plus) {
			op->set_operator_type(node_type_e::Arithmetic_Addition);
		}
		else if (operator_token == token_type_e::Dash) {
			op->set_operator_type(node_type_e::Arithmetic_Subtraction);
		}

		op->set_left_child(std::move(left.node));
		op->set_right_child(std::move(right.node));
		parent = std::move(op);
	}

	return parent == nullptr ? std::move(left)
							 : make_matched_rule(std::move(parent), p.i, false);
}

// non-sequences

ParseResult Parser::parse_arithmetic_expression_3(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		ALE_PRINT_LOC(aleprln, "Reached end of program.");
		return make_end_of_program(rule_e::Parse_Expression_Arithmetic_3);
	}

	ParseResult left_w = parse_arithmetic_expression_4(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_3,
		error_e::Expected_Expression_Arithmetic,
		ERROR_PARSING_ARITHMETIC_EXPR("4")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_4,
		std::vector{
			rule_e::Parse_Expression_Arithmetic_4,
			rule_e::Parse_Expression_Arithmetic_3
		},
		std::vector{
			unexpected_token_error(m_tokens[TokenType{p.i}]),
			error_e::Expected_Expression_Arithmetic
		},
		std::vector{
			msg_found_unexpected_token_t(m_tokens[TokenType{p.i}]),
			EXPECTED_ARITHMETIC_EXPR("4", m_tokens[TokenType{p.i}])
		},
		std::vector{p.i, p.i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	p.i = left.next_token;

	static constexpr auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Caret or t == token_type_e::Percentage;
	};

	std::unique_ptr<Node> parent;
	while (p.i < m_tokens.size() and is_op(m_tokens[TokenType{p.i}])) {
		const auto operator_token = m_tokens[TokenType{p.i}];

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", operator_token, p.i
		);

		ParseResult right_w =
			parse_arithmetic_expression_4(next_params(p.i + 1));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Arithmetic_3,
			error_e::Expected_Expression_Arithmetic,
			ERROR_PARSING_ARITHMETIC_EXPR("4")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Arithmetic_4,
			std::vector{
				rule_e::Parse_Expression_Arithmetic_4,
				rule_e::Parse_Expression_Arithmetic_3
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 1}]),
				error_e::Expected_Expression_Arithmetic
			},
			std::vector{
				msg_found_unexpected_token_t(m_tokens[TokenType{p.i + 1}]),
				EXPECTED_ARITHMETIC_EXPR("4", m_tokens[TokenType{p.i}])
			},
			std::vector{p.i + 1, p.i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		p.i = right.next_token;

		std::unique_ptr<NAry> op;
		if (operator_token == token_type_e::Caret) {
			op = std::make_unique<Exponentiation>();
		}
		else if (operator_token == token_type_e::Percentage) {
			op = std::make_unique<Modulus>();
		}

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(left.node), not left.is_parenthesized);
			op->push_node(std::move(right.node), not right.is_parenthesized);
		}
		else {
			op->push_node(std::move(parent), true);
			op->push_node(std::move(right.node), not right.is_parenthesized);
		}
		parent = std::move(op);
	}

	return parent == nullptr ? std::move(left)
							 : make_matched_rule(std::move(parent), p.i, false);
}

ParseResult Parser::parse_arithmetic_expression_2(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Arithmetic_2);
	}

	ParseResult left_w = parse_arithmetic_expression_3(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_2,
		error_e::Expected_Expression_Arithmetic,
		ERROR_PARSING_ARITHMETIC_EXPR("3")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_3,
		std::vector{
			rule_e::Parse_Expression_Arithmetic_3,
			rule_e::Parse_Expression_Arithmetic_2
		},
		std::vector{
			unexpected_token_error(m_tokens[TokenType{p.i}]),
			error_e::Expected_Expression_Arithmetic
		},
		std::vector{
			msg_found_unexpected_token_t(m_tokens[TokenType{p.i}]),
			EXPECTED_ARITHMETIC_EXPR("3", m_tokens[TokenType{p.i}])
		},
		std::vector{p.i, p.i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	p.i = left.next_token;

	static constexpr auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Asterisk or t == token_type_e::Slash;
	};

	std::unique_ptr<Node> parent;
	while (p.i < m_tokens.size() and is_op(m_tokens[TokenType{p.i}])) {
		const auto operator_token = m_tokens[TokenType{p.i}];

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", operator_token, p.i
		);

		ParseResult right_w =
			parse_arithmetic_expression_3(next_params(p.i + 1));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Arithmetic_2,
			error_e::Expected_Expression_Arithmetic,
			ERROR_PARSING_ARITHMETIC_EXPR("3")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Arithmetic_3,
			std::vector{
				rule_e::Parse_Expression_Arithmetic_3,
				rule_e::Parse_Expression_Arithmetic_2
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 1}]),
				error_e::Expected_Expression_Arithmetic
			},
			std::vector{
				msg_found_unexpected_token_t(m_tokens[TokenType{p.i + 1}]),
				EXPECTED_ARITHMETIC_EXPR("3", m_tokens[TokenType{p.i}])
			},
			std::vector{p.i + 1, p.i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		p.i = right.next_token;

		std::unique_ptr<NAry> op;
		if (operator_token == token_type_e::Asterisk) {
			op = std::make_unique<Multiplication>();
		}
		else if (operator_token == token_type_e::Slash) {
			op = std::make_unique<Division>();
		}

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(left.node), not left.is_parenthesized);
			op->push_node(std::move(right.node), not right.is_parenthesized);
		}
		else {
			op->push_node(std::move(parent), true);
			op->push_node(std::move(right.node), not right.is_parenthesized);
		}
		parent = std::move(op);
	}

	return parent == nullptr ? std::move(left)
							 : make_matched_rule(std::move(parent), p.i, false);
}

ParseResult Parser::parse_arithmetic_expression_1(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);

	if (p.i == m_tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Arithmetic_1);
	}

	ParseResult left_w = parse_arithmetic_expression_2(p);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_1,
		error_e::Expected_Expression_Arithmetic,
		ERROR_PARSING_ARITHMETIC_EXPR("2")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Arithmetic_2,
		std::vector{
			rule_e::Parse_Expression_Arithmetic_2,
			rule_e::Parse_Expression_Arithmetic_1
		},
		std::vector{
			unexpected_token_error(m_tokens[TokenType{p.i}]),
			error_e::Expected_Expression_Arithmetic
		},
		std::vector{
			msg_found_unexpected_token_t(m_tokens[TokenType{p.i}]),
			EXPECTED_ARITHMETIC_EXPR("2", m_tokens[TokenType{p.i}])
		},
		std::vector{p.i, p.i}
	);

	ALE_PRINT_LOC(aleprln, "Successfully matched an arithmetic expression 2");

	auto left = std::move(std::get<MatchedRule>(left_w));
	p.i = left.next_token;

	static constexpr auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Plus or t == token_type_e::Dash;
	};

	std::unique_ptr<Node> parent;
	while (p.i < m_tokens.size() and is_op(m_tokens[TokenType{p.i}])) {
		const auto operator_token = m_tokens[TokenType{p.i}];

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", operator_token, p.i
		);

		ParseResult right_w =
			parse_arithmetic_expression_2(next_params(p.i + 1));
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Arithmetic_1,
			error_e::Expected_Expression_Arithmetic,
			ERROR_PARSING_ARITHMETIC_EXPR("2")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Arithmetic_2,
			std::vector{
				rule_e::Parse_Expression_Arithmetic_2,
				rule_e::Parse_Expression_Arithmetic_1
			},
			std::vector{
				unexpected_token_error(m_tokens[TokenType{p.i + 1}]),
				error_e::Expected_Expression_Arithmetic
			},
			std::vector{
				msg_found_unexpected_token_t(m_tokens[TokenType{p.i + 1}]),
				EXPECTED_ARITHMETIC_EXPR("2", m_tokens[TokenType{p.i}])
			},
			std::vector{p.i + 1, p.i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		p.i = right.next_token;

		std::unique_ptr<NAry> op;
		if (operator_token == token_type_e::Plus) {
			op = std::make_unique<Addition>();
		}
		else if (operator_token == token_type_e::Dash) {
			op = std::make_unique<Subtraction>();
		}

#if defined DEBUG
		assert(op != nullptr);
#endif

		if (parent == nullptr) {
			op->push_node(std::move(left.node), not left.is_parenthesized);
			op->push_node(std::move(right.node), not right.is_parenthesized);
		}
		else {
			op->push_node(std::move(parent), true);
			op->push_node(std::move(right.node), not right.is_parenthesized);
		}
		parent = std::move(op);
	}

	return parent == nullptr ? std::move(left)
							 : make_matched_rule(std::move(parent), p.i, false);
}

ParseResult Parser::parse_arithmetic_expression(ParseParams p)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, p.i);
	return parse_arithmetic_expression_1(p);
}

} // namespace parser
} // namespace ale
