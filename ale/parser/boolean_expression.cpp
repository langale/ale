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
#include <ale/ast/utils/node_is_type.hpp>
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

[[nodiscard]] static std::unique_ptr<Comparison>
make_comparison_node(const node_type_e t)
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
	default: return nullptr;
	}
}

[[nodiscard]] static std::unique_ptr<Logical>
make_logical_node(const node_type_e t)
{
	switch (t) {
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

[[nodiscard]] static constexpr bool is_comparison_operator(const token_type_e t)
{
	return t == token_type_e::Equal or t == token_type_e::Not_Equal or
		   t == token_type_e::Greater_Equal or
		   t == token_type_e::Greater_Than or t == token_type_e::Less_Equal or
		   t == token_type_e::Less_Than;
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

			if (is_node_comparison(op_type)) {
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

	return parse_arithmetic_expression(tokens, i);
}

[[nodiscard]] static bool is_node_unit(
	const MatchedRule& rule,
	const node_type_e type,
	const ast::SequenceNode * const ptr
)
{
	return rule.is_parenthesized or type != node_type_e::Sequence or
		   not ast::is_node_comparison(*ptr->get_operator_type());
}

void make_nodes(
	const std::optional<node_type_e>& op,
	std::unique_ptr<LogicalAnd>& and_node,
	std::unique_ptr<Comparison>& comparison_node,
	MatchedRule& left,
	MatchedRule& right
)
{
	if (comparison_node != nullptr) {
		ALE_PRINT_LOC(aleprln, "Comparison node exists.");
		ALE_PRINT_LOC2(
			aleprln,
			"Comparison node type: '{}'.",
			comparison_node->get_node_type()
		);
		ALE_PRINT_LOC2(aleprln, "Current operator node type: '{}'.", *op);

		if (*op == comparison_node->get_node_type()) {
			comparison_node->push_node(
				std::move(right.node), not right.is_parenthesized
			);
		}
		else {
			ALE_PRINT_LOC2(
				aleprln,
				"Children in comparison node: {}.",
				comparison_node->get_children().size()
			);
#if defined DEBUG
			assert(comparison_node->get_children().size() > 0);
#endif

			auto new_comparison_node = make_comparison_node(*op);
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

		comparison_node = make_comparison_node(*op);

		ALE_PRINT_LOC2(
			aleprln,
			"Is comparison node null? {}.",
			(comparison_node == nullptr)
		);
#if defined DEBUG
		assert(comparison_node != nullptr);
#endif

		ALE_PRINT_LOC2(
			aleprln, "Is left node null? {}.", (left.node == nullptr)
		);

		if (left.node == nullptr) {
			left.is_parenthesized = false;

		}

		ALE_PRINT_LOC2(
			aleprln, "Is right node null? {}.", (right.node == nullptr)
		);
#if defined DEBUG
		assert(right.node != nullptr);
#endif

		const auto left_type = left.node->get_node_type();
		const auto right_type = right.node->get_node_type();
		ALE_PRINT_LOC2(
			aleprln, "Types of children '{}', '{}'.", left_type, right_type
		);

		const auto seq_left =
			(left_type == node_type_e::Sequence
				 ? static_cast<const ast::SequenceNode *>(left.node.get())
				 : nullptr);
		const auto seq_right =
			(right_type == node_type_e::Sequence
				 ? static_cast<const ast::SequenceNode *>(right.node.get())
				 : nullptr);

		const bool left_is_unit = is_node_unit(left, left_type, seq_left);
		const bool right_is_unit = is_node_unit(right, right_type, seq_right);

		if (left_is_unit and right_is_unit) {
			ALE_PRINT_LOC(
				aleprln, "No sequences or parenthesized expressions."
			);

			comparison_node->push_node(
				std::move(left.node), not left.is_parenthesized
			);
			comparison_node->push_node(
				std::move(right.node), not right.is_parenthesized
			);
		}
		else if (left_type == node_type_e::Sequence and
				 right_type != node_type_e::Sequence) {

			ALE_PRINT_LOC(aleprln, "Left is a sequence. Right is not.");
#if defined DEBUG
			assert(seq_left != nullptr);
			assert(seq_right == nullptr);
#endif

			if (and_node == nullptr) {
				and_node = std::make_unique<LogicalAnd>();
			}

			comparison_node->push_node(
				seq_left->get_right_child()->clone(), false
			);
			comparison_node->push_node(
				std::move(right.node), not right.is_parenthesized
			);

			and_node->push_node(
				std::move(left.node), not left.is_parenthesized
			);
			and_node->push_node(std::move(comparison_node), false);
		}
		else if (left_type != node_type_e::Sequence and
				 right_type == node_type_e::Sequence) {

			ALE_PRINT_LOC(aleprln, "Right is a sequence. Left is not.");
#if defined DEBUG
			assert(seq_left == nullptr);
			assert(seq_right != nullptr);
#endif

			if (and_node == nullptr) {
				and_node = std::make_unique<LogicalAnd>();
			}

			comparison_node->push_node(
				std::move(left.node), not left.is_parenthesized
			);
			comparison_node->push_node(
				seq_right->get_left_child()->clone(), false
			);

			and_node->push_node(std::move(comparison_node), false);
			and_node->push_node(
				std::move(right.node), not right.is_parenthesized
			);
		}
		else {
			ALE_PRINT_LOC(aleprln, "Both are sequences.");
#if defined DEBUG
			assert(seq_left != nullptr);
			assert(seq_right != nullptr);
#endif

			if (and_node == nullptr) {
				and_node = std::make_unique<LogicalAnd>();
			}

			comparison_node->push_node(
				seq_left->get_right_child()->clone(), false
			);
			comparison_node->push_node(
				seq_right->get_left_child()->clone(), false
			);

			and_node->push_node(
				std::move(left.node), not left.is_parenthesized
			);
			and_node->push_node(std::move(comparison_node), false);
			and_node->push_node(
				std::move(right.node), not right.is_parenthesized
			);
		}
	}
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
		ERROR_PARSING_BOOLEAN_EXPR("3_1")
	);
	ALE_RESULT_IS_UNMATCHED_RULE(
		aleprln,
		left_w,
		rule_e::Parse_Expression_Boolean_3_1,
		std::vector{rule_e::Parse_Expression_Boolean_3},
		std::vector{error_e::Expected_Expression_Boolean},
		std::vector{EXPECTED_BOOLEAN_EXPR("3_1", tokens[TokenType{i}])},
		std::vector{i}
	);

	auto left = std::move(std::get<MatchedRule>(left_w));
	i = left.next_token;

	std::unique_ptr<LogicalAnd> and_node;
	std::unique_ptr<Comparison> comparison_node;
	while (i < tokens.size() and is_comparison_operator(tokens[TokenType{i}])) {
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
			ERROR_PARSING_BOOLEAN_EXPR("3_1")
		);
		ALE_RESULT_IS_UNMATCHED_RULE(
			aleprln,
			right_w,
			rule_e::Parse_Expression_Boolean_3_1,
			std::vector{rule_e::Parse_Expression_Boolean_3},
			std::vector{error_e::Expected_Expression_Boolean},
			std::vector{EXPECTED_BOOLEAN_EXPR("3_1", tokens[TokenType{i}])},
			std::vector{i}
		);

		auto right = std::move(std::get<MatchedRule>(right_w));
		i = right.next_token;

		auto op = get_node_type(tokens[TokenType{op_i}]);
#if defined DEBUG
		assert(op.has_value());
#endif

		make_nodes(op, and_node, comparison_node, left, right);
	}

	if (and_node == nullptr and comparison_node == nullptr) {
		return make_matched_rule(
			std::move(left.node), i, left.is_parenthesized
		);
	}
	if (and_node != nullptr) {
		if (comparison_node != nullptr) {
#if defined DEBUG
			assert(comparison_node->get_num_children() >= 2);
#endif
			and_node->push_node(std::move(comparison_node), false);
		}
		return make_matched_rule(std::move(and_node), i, false);
	}
	return make_matched_rule(std::move(comparison_node), i, false);
}

[[nodiscard]] static ParseResult
parse_boolean_expression_2(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_2);
	}

	ParseResult left_w = parse_boolean_expression_3(tokens, i);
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

	std::unique_ptr<Logical> parent;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", tokens[TokenType{i}], i
		);
		ParseResult right_w = parse_boolean_expression_3(tokens, i + 1);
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

		std::unique_ptr<Logical> op = make_logical_node(*op_type);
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
parse_boolean_expression_1(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_1);
	}

	ALE_PRINT_LOC(aleprln, "Try matching a Boolean expression.");

	ParseResult left_w = parse_boolean_expression_2(tokens, i);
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

	std::unique_ptr<Logical> parent;
	while (i < tokens.size() and is_op(tokens[TokenType{i}])) {
		const size_t op_i = i;

		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", tokens[TokenType{i}], i
		);
		ParseResult right_w = parse_boolean_expression_2(tokens, i + 1);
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

		std::unique_ptr<Logical> op = make_logical_node(*op_type);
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
