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
#include "ale/ast/utils/node_is_type.hpp"

#include <ale/logger/macros.hpp>
#include <ale/lexer/utils/token_type_enum.hpp>
#include <ale/lexer/TokenVector.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalOrNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/parser/utils/macros.hpp>
#include <ale/parser/utils/ParseResult.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/compounds.hpp>
#include <ale/parser/utils/messages.hpp>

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

#define aleprln logger::println

/* -------------------------------------------------------------------------- */

#define ERROR_PARSING_BOOLEAN_EXPR(type)                                       \
	"Error when parsing a Boolean expression (" type ")."

#define EXPECTED_BOOLEAN_EXPR(type, token)                                     \
	msg_expected_x_after_token_t("boolean expression (" type ")", token)

/* -------------------------------------------------------------------------- */

[[nodiscard]] static std::unique_ptr<NAry> make_node(const node_type_e t)
{
	switch (t) {
	case node_type_e::Comparison_Equal:
		return std::make_unique<ComparisonEqual>();
	case node_type_e::Comparison_Not_Equal:
		return std::make_unique<ComparisonNotEqual>();
	case node_type_e::Comparison_Greater_Equal:
		return std::make_unique<ComparisonGreaterEqual>();
	case node_type_e::Comparison_Greater_Than:
		return std::make_unique<ComparisonGreaterThan>();
	case node_type_e::Comparison_Less_Equal:
		return std::make_unique<ComparisonLessEqual>();
	case node_type_e::Comparison_Less_Than:
		return std::make_unique<ComparisonLessThan>();
	case node_type_e::Logical_And: return std::make_unique<LogicalAnd>();
	case node_type_e::Logical_Or:  return std::make_unique<LogicalOr>();
	default:					   return nullptr;
	}
}

[[nodiscard]] static std::optional<node_type_e>
get_node_type(const token_type_e t)
{
	switch (t) {
	case token_type_e::Equal:	  return node_type_e::Comparison_Equal;
	case token_type_e::Not_Equal: return node_type_e::Comparison_Not_Equal;
	case token_type_e::Greater_Equal:
		return node_type_e::Comparison_Greater_Equal;
	case token_type_e::Greater_Than:
		return node_type_e::Comparison_Greater_Than;
	case token_type_e::Less_Equal:	return node_type_e::Comparison_Less_Equal;
	case token_type_e::Less_Than:	return node_type_e::Comparison_Less_Than;
	case token_type_e::Logical_And: return node_type_e::Logical_And;
	case token_type_e::Logical_Or:	return node_type_e::Logical_Or;
	default:						return {};
	}
}

[[nodiscard]] static ParseResult
parse_boolean_expression_3_1(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_3_1);
	}

	ALE_PRINT_LOC(aleprln, "Try matching a sequence type.");
	ParseResult res_w = parse_sequence_types(tokens, i);
	ALE_PRINT_LOC(aleprln, "After trying to match a sequence type.");

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		res_w,
		rule_e::Parse_Expression_Boolean_3_1,
		error_e::Expected_Expression_Boolean,
		"Error when parsing a sequence."
	);

	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(aleprln, "Sequence matched.");

		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		const auto n =
			dynamic_cast<const ast::SequenceNode * const>(res.node.get());
#if defined DEBUG
		assert(n != nullptr);
#endif

		if (n->get_operator_type()) {
			const auto op_type = *n->get_operator_type();
			ALE_PRINT_LOC2(aleprln, "Operator type: {}.", op_type);

			const bool is_valid =
				op_type == node_type_e::Comparison_Equal or
				op_type == node_type_e::Comparison_Not_Equal or
				op_type == node_type_e::Comparison_Less_Equal or
				op_type == node_type_e::Comparison_Less_Than or
				op_type == node_type_e::Comparison_Greater_Equal or
				op_type == node_type_e::Comparison_Greater_Than;

			if (is_valid) {
				return MatchedRule{
					.node = std::move(res.node),
					.next_token = res.next_token,
					.is_parenthesized = res.is_parenthesized
				};
			}
		}
	}

	ALE_PRINT_LOC(
		aleprln, "Could not match a sequence. Trying arithmetic expression."
	);

	/// TODO figure out if this call to parse_arithmetic_expression is actually necessary
	return parse_arithmetic_expression(tokens, i);
}

[[nodiscard]] static ParseResult
parse_boolean_expression_3(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_3);
	}

	ParseResult left_w = parse_boolean_expression_3_1(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_3,
		error_e::Expected_Expression_Boolean,
		ERROR_PARSING_BOOLEAN_EXPR("4_1")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_3_1,
		std::vector{rule_e::Parse_Expression_Boolean_3},
		std::vector{error_e::Expected_Expression_Boolean},
		std::vector{EXPECTED_BOOLEAN_EXPR("4_1", tokens[TokenType{i}])},
		std::vector{i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Equal or t == token_type_e::Not_Equal or
			   t == token_type_e::Greater_Equal or
			   t == token_type_e::Greater_Than or
			   t == token_type_e::Less_Equal or t == token_type_e::Less_Than;
	};

	std::unique_ptr<LogicalAnd> and_node;
	std::unique_ptr<NAry> comparison_node;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", tokens[TokenType{i}], i
		);

		const size_t op_i = i;

		ParseResult right_w = parse_boolean_expression_3_1(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_3,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPR("4_1")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_3_1,
			std::vector{rule_e::Parse_Expression_Boolean_3},
			std::vector{error_e::Expected_Expression_Boolean},
			std::vector{EXPECTED_BOOLEAN_EXPR("4_1", tokens[TokenType{i}])},
			std::vector{i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		i = right.next_token;

		auto op = get_node_type(tokens[TokenType{op_i}]);
#if defined DEBUG
		assert(op.has_value());
#endif

		if (comparison_node != nullptr) {
			ALE_PRINT_LOC(aleprln, "Comparison node exists.");
			ALE_PRINT_LOC2(
				aleprln,
				"Comparison node type: '{}'.",
				comparison_node->get_node_type()
			);
			ALE_PRINT_LOC2(aleprln, "Current operator  nodetype: '{}'.", *op);

			if (*op == comparison_node->get_node_type()) {
				comparison_node->push_node(
					std::move(right.node), not right.is_parenthesized
				);
			}
			else {
				auto new_comparison_node = make_node(*op);
#if defined DEBUG
				assert(new_comparison_node != nullptr);
#endif
				new_comparison_node->push_node(
					comparison_node->get_children().back()->clone(), false
				);
				new_comparison_node->push_node(
					std::move(right.node), not right.is_parenthesized
				);

				if (and_node == nullptr) {
					and_node = std::make_unique<LogicalAnd>();
				}
				and_node->push_node(std::move(comparison_node), false);

				comparison_node = std::move(new_comparison_node);
			}
		}
		else {
			ALE_PRINT_LOC(aleprln, "No comparison node.");

			comparison_node = make_node(*op);
#if defined DEBUG
			assert(comparison_node != nullptr);
#endif

			comparison_node->push_node(
				std::move(left.node), not left.is_parenthesized
			);
			comparison_node->push_node(
				std::move(right.node), not right.is_parenthesized
			);
		}
	}

	if (and_node == nullptr and comparison_node == nullptr) {
		return make_matched_rule(
			std::move(left.node), i, left.is_parenthesized
		);
	}
	if (and_node != nullptr) {
#if defined DEBUG
		assert(comparison_node != nullptr);
#endif
		and_node->push_node(std::move(comparison_node), false);
		return make_matched_rule(std::move(and_node), i, false);
	}
	return make_matched_rule(std::move(comparison_node), i, false);
}

[[nodiscard]] static ParseResult
parse_boolean_expression_2_1(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_2_1);
	}

	ALE_PRINT_LOC(aleprln, "Try matching a sequence type.");
	ParseResult res_w = parse_sequence_types(tokens, i);
	ALE_PRINT_LOC(aleprln, "After trying to match a sequence type.");

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		res_w,
		rule_e::Parse_Expression_Boolean_2_1,
		error_e::Expected_Sequence_And,
		"Error when parsing a sequence."
	);

	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(aleprln, "Sequence matched.");

		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		const auto n =
			dynamic_cast<const ast::SequenceNode * const>(res.node.get());
#if defined DEBUG
		assert(n != nullptr);
#endif

		if (n->get_operator_type()) {
			const auto op_type = *n->get_operator_type();
			ALE_PRINT_LOC2(aleprln, "Operator type: {}.", op_type);
			if (op_type == node_type_e::Logical_And) {
				return make_matched_rule(
					std::move(res.node), res.next_token, res.is_parenthesized
				);
			}
		}
	}

	ALE_PRINT_LOC2(
		aleprln,
		"Could not match variable sequence with operator '{}'.",
		token_type_e::Logical_And
	);
	return parse_boolean_expression_3(tokens, i);
}

[[nodiscard]] static ParseResult
parse_boolean_expression_2(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_2);
	}

	ParseResult left_w = parse_boolean_expression_2_1(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_2,
		error_e::Expected_Expression_Boolean,
		ERROR_PARSING_BOOLEAN_EXPR("2_1")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_2_1,
		std::vector{rule_e::Parse_Expression_Boolean_2},
		std::vector{error_e::Expected_Expression_Boolean},
		std::vector{EXPECTED_BOOLEAN_EXPR("4", tokens[TokenType{i}])},
		std::vector{i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Logical_And;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", tokens[TokenType{i}], i
		);
		ParseResult right_w = parse_boolean_expression_2_1(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_2,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPR("2_1")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_2_1,
			std::vector{rule_e::Parse_Expression_Boolean_2},
			std::vector{error_e::Expected_Expression_Boolean},
			std::vector{EXPECTED_BOOLEAN_EXPR("2_1", tokens[TokenType{i}])},
			std::vector{i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		i = right.next_token;

		const auto op_type = get_node_type(tokens[TokenType{op_i}]);
#if defined DEBUG
		assert(op_type.has_value());
#endif

		std::unique_ptr<NAry> op = make_node(*op_type);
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

	return make_matched_rule(
		(parent == nullptr ? std::move(left.node) : std::move(parent)),
		i,
		(parent == nullptr ? left.is_parenthesized : false)
	);
}

[[nodiscard]] static ParseResult
parse_boolean_expression_1_1(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_1_1);
	}

	ALE_PRINT_LOC(aleprln, "Try matching a sequence type.");
	ParseResult res_w = parse_sequence_types(tokens, i);
	ALE_PRINT_LOC(aleprln, "After trying to match a sequence type.");

	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		res_w,
		rule_e::Parse_Expression_Boolean_1_1,
		error_e::Expected_Sequence_And,
		"Error when parsing a sequence."
	);

	if (result_is_matched_rule(res_w)) {
		ALE_PRINT_LOC(aleprln, "Sequence matched.");

		MatchedRule res = std::move(std::get<MatchedRule>(res_w));
		const auto n =
			dynamic_cast<const ast::SequenceNode * const>(res.node.get());
#if defined DEBUG
		assert(n != nullptr);
#endif

		if (n->get_operator_type()) {
			const auto op_type = *n->get_operator_type();
			ALE_PRINT_LOC2(aleprln, "Operator type: {}.", op_type);
			if (op_type == node_type_e::Logical_Or) {
				return make_matched_rule(
					std::move(res.node), res.next_token, res.is_parenthesized
				);
			}
		}
	}

	ALE_PRINT_LOC2(
		aleprln,
		"Could not match variable sequence with operator '{}'.",
		token_type_e::Logical_Or
	);
	return parse_boolean_expression_2(tokens, i);
}

[[nodiscard]] static ParseResult
parse_boolean_expression_1(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_1);
	}

	ALE_PRINT_LOC(aleprln, "Try matching a Boolean expression.");

	ParseResult left_w = parse_boolean_expression_1_1(tokens, i);
	ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_1,
		error_e::Expected_Expression_Boolean,
		ERROR_PARSING_BOOLEAN_EXPR("1_1")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		"",
		std::vector{rule_e::Parse_Expression_Boolean_1},
		std::vector{error_e::Expected_Expression_Boolean},
		std::vector{EXPECTED_BOOLEAN_EXPR("1_1", tokens[TokenType{i}])},
		std::vector{i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	const auto is_op = [](const token_type_e t)
	{
		return t == token_type_e::Logical_Or;
	};

	std::unique_ptr<NAry> parent;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", tokens[TokenType{i}], i
		);
		ParseResult right_w = parse_boolean_expression_1_1(tokens, i + 1);
		ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_1,
			error_e::Expected_Expression_Boolean,
			ERROR_PARSING_BOOLEAN_EXPR("1_1")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_1_1,
			std::vector{rule_e::Parse_Expression_Boolean_1},
			std::vector{error_e::Expected_Expression_Boolean},
			std::vector{EXPECTED_BOOLEAN_EXPR("1_1", tokens[TokenType{i}])},
			std::vector{i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		i = right.next_token;

		const auto op_type = get_node_type(tokens[TokenType{op_i}]);
#if defined DEBUG
		assert(op_type.has_value());
#endif

		std::unique_ptr<NAry> op = make_node(*op_type);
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

	return make_matched_rule(
		(parent == nullptr ? std::move(left.node) : std::move(parent)),
		i,
		(parent == nullptr ? left.is_parenthesized : false)
	);
}

ParseResult parse_boolean_expression(lexer::TokenVector& tokens, const size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);
	return parse_boolean_expression_1(tokens, i);
}

} // namespace parser
} // namespace ale
