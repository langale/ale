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

#include <ranges>
#include <vector>
#include <string>
#include <print>

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticDivisionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticModulusNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalOrNode.hpp>
#include <ale/ast/n_ary_nodes/SubscopeModifierNode.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>
#include <ale/ast/n_ary_nodes/ProgramNode.hpp>

#include <ale/ast/ternary_nodes/IfElseNode.hpp>

#include <ale/ast/binary_nodes/declaration_nodes/DeclarationConstNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationDeclareNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationLetNode.hpp>
#include <ale/ast/binary_nodes/AssignationNode.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/binary_nodes/WhileLoopNode.hpp>

#include <ale/ast/unary_nodes/NegationNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/unary_nodes/PositiveNode.hpp>

#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/LiteralStringNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralFalseNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralTrueNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>

#include <ale/ast/utils/node_is_type.hpp>
#include <ale/ast/utils/xml_tree.hpp>
#include <ale/ast/utils/node_type_enum.hpp>
#include <ale/ast/utils/node_type_to_string.hpp>
#include <ale/ast/utils/bits_to_string.hpp>

namespace ale {
namespace ast {

struct PARAMS {
	std::ostream& os;
	std::string_view sep;
	bool use_tab = true;
	bool include_attributes = true;

	std::vector<std::string>& tabs;
	size_t depth = 0;
};

void print_attributes(const ArithmeticAdditionNode&, const PARAMS&) { }
void print_attributes(const ArithmeticSubtractionNode&, const PARAMS&) { }
void print_attributes(const ArithmeticMultiplicationNode&, const PARAMS&) { }
void print_attributes(const ArithmeticDivisionNode&, const PARAMS&) { }
void print_attributes(const ArithmeticExponentiationNode&, const PARAMS&) { }
void print_attributes(const ArithmeticModulusNode&, const PARAMS&) { }
void print_attributes(const ComparisonEqualNode&, const PARAMS&) { }
void print_attributes(const ComparisonNotEqualNode&, const PARAMS&) { }
void print_attributes(const ComparisonLessEqualNode&, const PARAMS&) { }
void print_attributes(const ComparisonLessThanNode&, const PARAMS&) { }
void print_attributes(const ComparisonGreaterEqualNode&, const PARAMS&) { }
void print_attributes(const ComparisonGreaterThanNode&, const PARAMS&) { }
void print_attributes(const LogicalAndNode&, const PARAMS&) { }
void print_attributes(const LogicalOrNode&, const PARAMS&) { }
void print_attributes(const SubscopeModifierNode&, const PARAMS&) { }
void print_attributes(const CommaSeparatedGroupNode&, const PARAMS&) { }
void print_attributes(const SubscriptedVariableNode& n, const PARAMS& p)
{
	std::print(
		p.os, "variable_name=\"{}\" indices_order=\"", n.get_variable_name()
	);
	const auto& indices = n.get_indices_order();
	if (indices.size() > 0) {
		std::print(p.os, "{}", indices.at(0));
		for (const size_t idx : indices | std::views::drop(1)) {
			std::print(p.os, ",{}", idx);
		}
	}
	std::print(p.os, "\"");
}
void print_attributes(const ProgramNode&, const PARAMS&) { }
void print_attributes(const IfElseNode&, const PARAMS&) { }

void print_attributes(const AssignationNode&, const PARAMS&) { }
void print_attributes(const DeclarationDeclareNode& n, const PARAMS& p)
{
	std::print(p.os, "variable_type=\"{}\"", n.get_variable_type());
}
void print_attributes(const DeclarationConstNode& n, const PARAMS& p)
{
	std::print(p.os, "variable_type=\"{}\"", n.get_variable_type());
}
void print_attributes(const DeclarationLetNode& n, const PARAMS& p)
{
	std::print(p.os, "variable_type=\"{}\"", n.get_variable_type());
}
void print_attributes(const SequenceNode& n, const PARAMS& p)
{
	const auto op_type = n.get_operator_type();

	std::print(
		p.os,
		"operator=\"{}\" depth=\"{}\"",
		op_type ? node_type_to_string(*op_type) : "??",
		n.get_depth()
	);
}
void print_attributes(const WhileLoopNode&, const PARAMS&) { }

void print_attributes(const NegationNode&, const PARAMS&) { }
void print_attributes(const NegativeNode&, const PARAMS&) { }
void print_attributes(const PositiveNode&, const PARAMS&) { }

void print_attributes(const LiteralTrueNode&, const PARAMS&) { }
void print_attributes(const LiteralFalseNode&, const PARAMS&) { }
void print_attributes(const LiteralSignedIntegerNode& n, const PARAMS& p)
{
	std::print(
		p.os, "value=\"{}\" bits=\"{}\"", n.get_value(), n.get_num_bits()
	);
}
void print_attributes(const LiteralUnsignedIntegerNode& n, const PARAMS& p)
{
	std::print(
		p.os, "value=\"{}\" bits=\"{}\"", n.get_value(), n.get_num_bits()
	);
}
void print_attributes(const LiteralDecimalNode& n, const PARAMS& p)
{
	std::print(
		p.os, "value=\"{}\" bits=\"{}\"", n.get_value(), n.get_num_bits()
	);
}
void print_attributes(const LiteralStringNode& n, const PARAMS& p)
{
	std::print(p.os, "value=\"{}\"", n.get_value());
}
void print_attributes(const VariableNode& n, const PARAMS& p)
{
	std::print(p.os, "name=\"{}\"", n.get_variable_name());
}

template <typename type_t, typename pointer_t>
type_t *cast(const std::unique_ptr<pointer_t>& n)
{
	return static_cast<type_t *>(n.get());
}

void print_attributes(
	const std::unique_ptr<Node>& n, const node_type_e t, const PARAMS& p
)
{
	switch (t) {
		// n-ary nodes
	case node_type_e::Arithmetic_Addition:
		print_attributes(*cast<ArithmeticAdditionNode>(n), p);
		break;
	case node_type_e::Arithmetic_Subtraction:
		print_attributes(*cast<ArithmeticSubtractionNode>(n), p);
		break;
	case node_type_e::Arithmetic_Multiplication:
		print_attributes(*cast<ArithmeticMultiplicationNode>(n), p);
		break;
	case node_type_e::Arithmetic_Division:
		print_attributes(*cast<ArithmeticDivisionNode>(n), p);
		break;
	case node_type_e::Arithmetic_Exponentiation:
		print_attributes(*cast<ArithmeticExponentiationNode>(n), p);
		break;
	case node_type_e::Arithmetic_Modulus:
		print_attributes(*cast<ArithmeticModulusNode>(n), p);
		break;
	case node_type_e::Comparison_Equal:
		print_attributes(*cast<ComparisonEqualNode>(n), p);
		break;
	case node_type_e::Comparison_Not_Equal:
		print_attributes(*cast<ComparisonNotEqualNode>(n), p);
		break;
	case node_type_e::Comparison_Less_Equal:
		print_attributes(*cast<ComparisonLessEqualNode>(n), p);
		break;
	case node_type_e::Comparison_Less_Than:
		print_attributes(*cast<ComparisonLessThanNode>(n), p);
		break;
	case node_type_e::Comparison_Greater_Equal:
		print_attributes(*cast<ComparisonGreaterEqualNode>(n), p);
		break;
	case node_type_e::Comparison_Greater_Than:
		print_attributes(*cast<ComparisonGreaterThanNode>(n), p);
		break;
	case node_type_e::Logical_And:
		print_attributes(*cast<LogicalAndNode>(n), p);
		break;
	case node_type_e::Logical_Or:
		print_attributes(*cast<LogicalOrNode>(n), p);
		break;
	case node_type_e::Subscope_Modifier:
		print_attributes(*cast<SubscopeModifierNode>(n), p);
		break;
	case node_type_e::Comma_Separated_Group:
		print_attributes(*cast<CommaSeparatedGroupNode>(n), p);
		break;
	case node_type_e::Subscripted_Variable:
		print_attributes(*cast<SubscriptedVariableNode>(n), p);
		break;
	case node_type_e::Program:
		print_attributes(*cast<ProgramNode>(n), p);
		break;

		// ternary nodes

	case node_type_e::If_Else_Statement:
		print_attributes(*cast<IfElseNode>(n), p);
		break;

		// binary nodes

	case node_type_e::Assignation:
		print_attributes(*cast<AssignationNode>(n), p);
		break;
	case node_type_e::Declaration_Declare:
		print_attributes(*cast<DeclarationDeclareNode>(n), p);
		break;
	case node_type_e::Declaration_Const:
		print_attributes(*cast<DeclarationConstNode>(n), p);
		break;
	case node_type_e::Declaration_Let:
		print_attributes(*cast<DeclarationLetNode>(n), p);
		break;
	case node_type_e::Sequence:
		print_attributes(*cast<SequenceNode>(n), p);
		break;
	case node_type_e::While_Loop:
		print_attributes(*cast<WhileLoopNode>(n), p);
		break;

		// unary nodes

	case node_type_e::Negation:
		print_attributes(*cast<NegationNode>(n), p);
		break;
	case node_type_e::Negative:
		print_attributes(*cast<NegativeNode>(n), p);
		break;
	case node_type_e::Positive:
		print_attributes(*cast<PositiveNode>(n), p);
		break;

		// zero-ary nodes

	case node_type_e::Literal_True:
		print_attributes(*cast<LiteralTrueNode>(n), p);
		break;
	case node_type_e::Literal_False:
		print_attributes(*cast<LiteralFalseNode>(n), p);
		break;
	case node_type_e::Literal_Signed_Integer:
		print_attributes(*cast<LiteralSignedIntegerNode>(n), p);
		break;
	case node_type_e::Literal_Unsigned_Integer:
		print_attributes(*cast<LiteralUnsignedIntegerNode>(n), p);
		break;
	case node_type_e::Literal_Decimal:
		print_attributes(*cast<LiteralDecimalNode>(n), p);
		break;
	case node_type_e::Literal_String:
		print_attributes(*cast<LiteralStringNode>(n), p);
		break;
	case node_type_e::Variable:
		print_attributes(*cast<VariableNode>(n), p);
		break;

		// others

	case node_type_e::None: break;
	}
}

void print_xml_tree_(const std::unique_ptr<Node>& n, PARAMS p)
{
	if (p.use_tab and p.depth >= p.tabs.size()) {
		p.tabs.emplace_back(p.tabs.back() + std::string{p.sep});
	}

	const PARAMS next_params{
		.os = p.os,
		.sep = p.sep,
		.use_tab = p.use_tab,
		.include_attributes = p.include_attributes,
		.tabs = p.tabs,
		.depth = p.depth + 1
	};

	const auto t = n->get_node_type();
	const std::string& current_tab = p.use_tab ? p.tabs[p.depth] : "";

	if (is_node_n_ary(t)) {
		const auto& nary = *cast<NAryNode>(n);

		std::print(p.os, "{}<node type=\"{}\"", current_tab, t);
		if (p.include_attributes) {
			print_attributes(n, t, p);
		}
		std::println(p.os, ">");

		for (const auto& child : nary.get_children()) {
			print_xml_tree_(child, next_params);
		}

		std::println(p.os, "{}</node>", current_tab);
		return;
	}

	if (is_node_ternary(t)) {
		const auto& ternary = *cast<TernaryNode>(n);

		std::print(p.os, "{}<node type=\"{}\"", current_tab, t);
		if (p.include_attributes) {
			print_attributes(n, t, p);
		}
		std::println(p.os, ">");

		print_xml_tree_(ternary.get_first_child(), next_params);
		print_xml_tree_(ternary.get_second_child(), next_params);
		print_xml_tree_(ternary.get_third_child(), next_params);

		std::println(p.os, "{}</node>", current_tab);
		return;
	}

	if (is_node_binary(t)) {
		const auto& binary = *cast<BinaryNode>(n);

		std::print(p.os, "{}<node type=\"{}\"", current_tab, t);
		if (p.include_attributes) {
			print_attributes(n, t, p);
		}
		std::println(p.os, ">");

		print_xml_tree_(binary.get_left_child(), next_params);
		print_xml_tree_(binary.get_right_child(), next_params);

		std::println(p.os, "{}</node>", current_tab);
		return;
	}

	if (is_node_unary(t)) {
		const auto& unary = *cast<UnaryNode>(n);

		std::print(p.os, "{}<node type=\"{}\"", current_tab, t);
		if (p.include_attributes) {
			print_attributes(n, t, p);
		}
		std::println(p.os, ">");

		print_xml_tree_(unary.get_child(), next_params);

		std::println(p.os, "{}</node>", current_tab);
		return;
	}

	if (is_node_zeroary(t)) {
		std::print(p.os, "{}<node type=\"{}\"", current_tab, t);
		if (p.include_attributes) {
			print_attributes(n, t, p);
		}
		std::println(p.os, "></node>");
		return;
	}
}

void print_xml_tree(const std::unique_ptr<Node>& n, PrintXMLTreeParams p)
{
	std::vector<std::string> tabs;
	tabs.reserve(20);
	tabs.emplace_back(p.start);
	PARAMS ps{
		.os = p.os,
		.sep = p.sep,
		.use_tab = p.use_tab,
		.include_attributes = p.include_attributes,
		.tabs = tabs,
		.depth = 0
	};
	print_xml_tree_(n, ps);
}

} // namespace ast
} // namespace ale
