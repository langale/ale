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
get_node_type(const token_type_e t) noexcept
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

[[nodiscard]] static constexpr bool
is_comparison_operator(const token_type_e t) noexcept
{
	return t == token_type_e::Equal or t == token_type_e::Not_Equal or
		   t == token_type_e::Greater_Equal or
		   t == token_type_e::Greater_Than or t == token_type_e::Less_Equal or
		   t == token_type_e::Less_Than;
}

[[nodiscard]] static ast::SequenceNode *
cast_to_sequence_node(std::unique_ptr<Node>& n, const node_type_e t) noexcept
{
	return t == node_type_e::Sequence
			   ? static_cast<ast::SequenceNode *>(n.get())
			   : nullptr;
}

[[nodiscard]] static ast::NAryNode *
cast_to_n_ary(std::unique_ptr<Node>& n, const node_type_e t) noexcept
{
	return ast::is_node_n_ary(t) ? static_cast<ast::NAryNode *>(n.get())
								 : nullptr;
}

[[nodiscard]] static bool is_node_unit(
	const MatchedRule& rule,
	const node_type_e type,
	const ast::SequenceNode * const node
) noexcept
{
	return rule.is_parenthesized or type != node_type_e::Sequence or
		   not ast::is_node_comparison(*node->get_operator_type());
}

static void join_comparison_and_node(
	node_type_e& root_type,
	std::unique_ptr<NAry>& root,
	const node_type_e& new_op,
	MatchedRule& right
)
{
#if defined DEBUG
	assert(ast::is_node_comparison(root_type));
	assert(ast::is_node_comparison(new_op));
#endif

	const node_type_e right_type = right.node->get_node_type();
	ALE_PRINT_LOC2(aleprln, "Type of right node: '{}'.", right_type);

	if (right_type != node_type_e::Sequence) {

		ALE_PRINT_LOC(aleprln, "Right is not a sequence.");

		if (root_type == new_op) {
			ALE_PRINT_LOC(aleprln, "Current and new operator are equal.");

			root->push_node(std::move(right.node), right.is_parenthesized);
			return;
		}

		ALE_PRINT_LOC(aleprln, "Current and new operator differ.");
		ALE_PRINT_LOC2(aleprln, "    Current: {}.", root_type);
		ALE_PRINT_LOC2(aleprln, "    New:     {}.", new_op);

#if defined DEBUG
		assert(root->get_num_children() >= 2);
#endif

		auto new_root = std::make_unique<LogicalAnd>();

		auto comp = make_comparison_node(new_op);
		comp->push_node(root->get_children().back()->clone(), false);
		comp->push_node(std::move(right.node), right.is_parenthesized);

		new_root->push_node(std::move(root), false);
		new_root->push_node(std::move(comp), false);

		root_type = node_type_e::Logical_And;
		root = std::move(new_root);
		return;
	}

	ALE_PRINT_LOC(aleprln, "Right is a sequence.");

	if (right.is_parenthesized) {
		ALE_PRINT_LOC(aleprln, "Push into root.");
		root->push_node(std::move(right.node), false);
		return;
	}

	auto seq_right = cast_to_sequence_node(right.node, right_type);
#if defined DEBUG
	assert(seq_right != nullptr);
#endif

	const auto sequence_op_type_w = seq_right->get_operator_type();
#if defined DEBUG
	assert(sequence_op_type_w.has_value());
#endif
	const node_type_e right_seq_op_type = *sequence_op_type_w;

	auto new_root = make_logical_node(node_type_e::Logical_And);

	if (ast::is_node_arithmetic(right_seq_op_type) or
		ast::is_node_logical(right_seq_op_type)) {

		if (new_op == root_type) {
			root->push_node(std::move(right.node), false);
			return;
		}

		auto comp = make_comparison_node(new_op);
		comp->push_node(root->get_children().back()->clone(), false);
		comp->push_node(std::move(right.node), false);

		new_root->push_node(std::move(root), false);
		new_root->push_node(std::move(comp), false);

		root = std::move(new_root);
		root_type = node_type_e::Logical_And;
		return;
	}

#if defined DEBUG
	assert(ast::is_node_comparison(right_seq_op_type));
#endif

	/// TODO: replace all 'seq_right->get_left_child()' with a recursive method
	/// TODO: replace all 'root->get_children().back()' with a recursive method if needed

	if (root_type == new_op) {
		ALE_PRINT_LOC(aleprln, "Root type and sequence type are equal.");

		root->push_node(seq_right->get_left_child()->clone(), false);
		new_root->push_node(std::move(root), false);
		new_root->push_node(std::move(right.node), false);
	}
	else {
		ALE_PRINT_LOC(aleprln, "Current and new operator differ.");
		ALE_PRINT_LOC2(aleprln, "    Current:  {}.", root_type);
		ALE_PRINT_LOC2(aleprln, "    New:      {}.", new_op);

		auto comp = make_comparison_node(new_op);
		comp->push_node(root->get_children().back()->clone(), false);
		comp->push_node(seq_right->get_left_child()->clone(), false);

		new_root->push_node(std::move(root), false);
		new_root->push_node(std::move(comp), false);
		new_root->push_node(std::move(right.node), false);
	}

	root_type = node_type_e::Logical_And;
	root = std::move(new_root);
}

static void join_root_and_node(
	std::unique_ptr<NAry>& root, const node_type_e& new_op, MatchedRule& right
)
{
#if defined DEBUG
	assert(root->get_node_type() == node_type_e::Logical_And);
	assert(root->get_num_children() >= 2);
#endif

	ALE_PRINT_LOC(aleprln, "Join a generic 'and' node and another node.");

	auto& last_w = root->get_children().back();
	const node_type_e last_type = last_w->get_node_type();
	const node_type_e right_type = right.node->get_node_type();

	if (last_type != node_type_e::Sequence) {
#if defined DEBUG
		assert(ast::is_node_comparison(last_type));
		assert(ast::is_node_comparison(new_op));
#endif

		auto last = cast_to_n_ary(last_w, last_type);

		if (right_type != node_type_e::Sequence) {

			if (last_type == new_op) {
				last->push_node(std::move(right.node), right.is_parenthesized);
				return;
			}

#if defined DEBUG
			assert(last->get_num_children() >= 2);
#endif

			auto comp = make_comparison_node(new_op);
			comp->push_node(last->get_children().back()->clone(), false);
			comp->push_node(std::move(right.node), right.is_parenthesized);

			root->push_node(std::move(comp), false);
			return;
		}

		if (right.is_parenthesized) {
			last->push_node(std::move(right.node), false);
			return;
		}

		auto seq_right = cast_to_sequence_node(right.node, right_type);
#if defined DEBUG
		assert(seq_right != nullptr);
#endif

		const auto sequence_op_type_w = seq_right->get_operator_type();
#if defined DEBUG
		assert(sequence_op_type_w.has_value());
#endif
		const node_type_e sequence_op_type = *sequence_op_type_w;

		if (ast::is_node_arithmetic(sequence_op_type) or
			ast::is_node_logical(sequence_op_type)) {

			last->push_node(std::move(right.node), false);
			return;
		}

#if defined DEBUG
		assert(ast::is_node_comparison(sequence_op_type));
#endif

		/// TODO: replace all 'seq_right->get_left_child()' with a recursive method
		/// TODO: replace all 'last->get_children().back()' with a recursive method if needed

		if (last_type == new_op) {
			last->push_node(seq_right->get_left_child()->clone(), false);
			root->push_node(std::move(right.node), false);
		}
		else {
			auto comp = make_comparison_node(new_op);
			comp->push_node(last->get_children().back()->clone(), false);
			comp->push_node(seq_right->get_left_child()->clone(), false);

			root->push_node(std::move(comp), false);
			root->push_node(std::move(right.node), false);
		}
		return;
	}

	auto seq = cast_to_sequence_node(last_w, last_type);
	auto seq_op_w = seq->get_operator_type();
#if defined DEBUG
	assert(seq_op_w.has_value());
#endif

	auto seq_op = *seq_op_w;
#if defined DEBUG
	assert(ast::is_node_comparison(seq_op));
#endif

	if (right_type != node_type_e::Sequence) {

		/// TODO: replace all 'seq->get_left_child()' with a recursive method

		auto comp = make_comparison_node(new_op);
		comp->push_node(seq->get_right_child()->clone(), false);
		comp->push_node(std::move(right.node), right.is_parenthesized);

		root->push_node(std::move(comp), false);
		return;
	}

	auto right_seq = cast_to_sequence_node(right.node, right_type);
#if defined DEBUG
	assert(right_seq != nullptr);
#endif

	/// TODO: replace all 'seq->get_right_child()' with a recursive method
	/// TODO: replace all 'right_seq->get_left_child()' with a recursive method

	auto comp = make_comparison_node(new_op);
	comp->push_node(seq->get_right_child()->clone(), false);
	comp->push_node(right_seq->get_left_child()->clone(), false);

	root->push_node(std::move(comp), false);
	root->push_node(std::move(right.node), false);
}

[[nodiscard]] static std::unique_ptr<NAry> make_first_root(
	const std::optional<node_type_e>& op,
	MatchedRule& left,
	MatchedRule& right,
	std::optional<node_type_e>& root_type
)
{
	const auto left_type = left.node->get_node_type();
	const auto right_type = right.node->get_node_type();
	ALE_PRINT_LOC2(
		aleprln, "Types of children '{}', '{}'.", left_type, right_type
	);

	const auto seq_left = cast_to_sequence_node(left.node, left_type);
	const auto seq_right = cast_to_sequence_node(right.node, right_type);

	const bool left_is_unit = is_node_unit(left, left_type, seq_left);
	const bool right_is_unit = is_node_unit(right, right_type, seq_right);

	ALE_PRINT_LOC2(aleprln, "Left is a unit:  {}.", left_is_unit);
	ALE_PRINT_LOC2(aleprln, "Right is a unit: {}.", right_is_unit);

	if (left_is_unit and right_is_unit) {
		ALE_PRINT_LOC(
			aleprln, "No sequences or parenthesized expressions allowed."
		);

		auto root = make_comparison_node(*op);
		root_type = op;
		root->push_node(std::move(left.node), not left.is_parenthesized);
		root->push_node(std::move(right.node), not right.is_parenthesized);
		return root;
	}

	/// TODO: the instructions 'seq_left->get_right_child()' and 'seq_right->get_left_child()'
	/// must be updated so that they retrieve the deepest right and left childs
	/// only if the associated operator is a comparison operator.

	root_type = node_type_e::Logical_And;
	auto comp = make_comparison_node(*op);

	if (left_type == node_type_e::Sequence and
		right_type != node_type_e::Sequence) {

		ALE_PRINT_LOC(aleprln, "Left is a sequence. Right is not.");
#if defined DEBUG
		assert(seq_left != nullptr);
		assert(seq_right == nullptr);
#endif

		if (left.is_parenthesized) {
			comp->push_node(std::move(left.node), false);
			comp->push_node(std::move(right.node), false);
			return comp;
		}

		auto root = make_logical_node(node_type_e::Logical_And);
		comp->push_node(seq_left->get_right_child()->clone(), false);
		comp->push_node(std::move(right.node), not right.is_parenthesized);
		root->push_node(std::move(left.node), false);
		root->push_node(std::move(comp), false);
		return root;
	}

	if (left_type != node_type_e::Sequence and
		right_type == node_type_e::Sequence) {

		ALE_PRINT_LOC(aleprln, "Right is a sequence. Left is not.");
#if defined DEBUG
		assert(seq_left == nullptr);
		assert(seq_right != nullptr);
#endif

		if (right.is_parenthesized) {
			comp->push_node(std::move(left.node), false);
			comp->push_node(seq_right->get_left_child()->clone(), false);
			return comp;
		}

		auto root = make_logical_node(node_type_e::Logical_And);
		comp->push_node(std::move(left.node), not left.is_parenthesized);
		comp->push_node(seq_right->get_left_child()->clone(), false);
		root->push_node(std::move(comp), false);
		root->push_node(std::move(right.node), false);
		return root;
	}

	ALE_PRINT_LOC(aleprln, "Both are sequences.");
#if defined DEBUG
	assert(seq_left != nullptr);
	assert(seq_right != nullptr);
#endif

	if (left.is_parenthesized and right.is_parenthesized) {
		comp->push_node(std::move(left.node), false);
		comp->push_node(std::move(right.node), false);
		return comp;
	}

	if (left.is_parenthesized) {
		auto root = make_logical_node(node_type_e::Logical_And);
		comp->push_node(std::move(left.node), false);
		comp->push_node(seq_right->get_left_child()->clone(), false);
		root->push_node(std::move(comp), false);
		root->push_node(std::move(right.node), false);
		return root;
	}

	if (right.is_parenthesized) {
		auto root = make_logical_node(node_type_e::Logical_And);
		comp->push_node(seq_left->get_right_child()->clone(), false);
		comp->push_node(std::move(right.node), false);
		root->push_node(std::move(left.node), false);
		root->push_node(std::move(comp), false);
		return root;
	}

	auto root = make_logical_node(node_type_e::Logical_And);
	comp->push_node(seq_left->get_right_child()->clone(), false);
	comp->push_node(seq_right->get_left_child()->clone(), false);
	root->push_node(std::move(left.node), false);
	root->push_node(std::move(comp), false);
	root->push_node(std::move(right.node), false);
	return root;
}

static void make_nodes(
	std::optional<node_type_e>& root_type,
	std::unique_ptr<NAry>& root,
	const node_type_e& op,
	MatchedRule& left,
	MatchedRule& right
)
{
#if defined DEBUG
	assert(right.node != nullptr);
#endif

	if (left.node != nullptr) {
#if defined DEBUG
		assert(root == nullptr);
#endif

		ALE_PRINT_LOC2(
			aleprln, "Join left and right for first operator '{}'.", op
		);
		root = make_first_root(op, left, right, root_type);
	}
	else {
#if defined DEBUG
		assert(root != nullptr);
#endif

		ALE_PRINT_LOC2(
			aleprln,
			"Next operator '{}' found. Join root and right to make a root.",
			op
		);

		if (ast::is_node_comparison(*root_type)) {
			ALE_PRINT_LOC(aleprln, "Root is a regular comparison.");
			join_comparison_and_node(*root_type, root, op, right);
		}
		else if (*root_type == node_type_e::Logical_And) {
			ALE_PRINT_LOC(aleprln, "Root is a logical and.");
			join_root_and_node(root, op, right);
		}
		else {
#if defined DEBUG
			assert(false);
#endif
		}
	}
}

/*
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
*/

[[nodiscard]] static ParseResult
parse_boolean_expression_3(lexer::TokenVector& tokens, size_t i)
{
	ALE_ENTER_PARSER_FUNCTION(aleprln, i);

	if (i == tokens.size()) {
		return make_end_of_program(rule_e::Parse_Expression_Boolean_3);
	}

	ParseResult left_w = parse_arithmetic_expression(tokens, i);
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

	std::optional<node_type_e> root_type;
	std::unique_ptr<NAry> root;
	while (i < tokens.size() and is_comparison_operator(tokens[TokenType{i}])) {
		ALE_PRINT_LOC2(
			aleprln, "Operator '{}' found at token {}.", tokens[TokenType{i}], i
		);

		const size_t op_i = i;

		ParseResult right_w = parse_arithmetic_expression(tokens, i + 1);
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

		make_nodes(root_type, root, *op, left, right);
	}

	if (root == nullptr) {
		return make_matched_rule(
			std::move(left.node), i, left.is_parenthesized
		);
	}
	return make_matched_rule(std::move(root), i, false);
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
