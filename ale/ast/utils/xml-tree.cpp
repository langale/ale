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

#include <ale/ast/expression-nodes/arithmetic/addition-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/subtraction-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/multiplication-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/division-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/exponentiation-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/modulus-node.hpp>
#include <ale/ast/expression-nodes/comparison/equal-node.hpp>
#include <ale/ast/expression-nodes/comparison/not-equal-node.hpp>
#include <ale/ast/expression-nodes/comparison/less-equal-node.hpp>
#include <ale/ast/expression-nodes/comparison/less-than-node.hpp>
#include <ale/ast/expression-nodes/comparison/greater-equal-node.hpp>
#include <ale/ast/expression-nodes/comparison/greater-than-node.hpp>
#include <ale/ast/expression-nodes/logical/and-node.hpp>
#include <ale/ast/expression-nodes/logical/or-node.hpp>
#include <ale/ast/structure-nodes/subscope-modifier-node.hpp>
#include <ale/ast/structure-nodes/comma-separated-group-node.hpp>
#include <ale/ast/constant-nodes/subscripted-variable-node.hpp>
#include <ale/ast/structure-nodes/program-node.hpp>

#include <ale/ast/control-flow-nodes/if-else-node.hpp>

#include <ale/ast/structure-nodes/declaration-const-node.hpp>
#include <ale/ast/structure-nodes/declaration-declare-node.hpp>
#include <ale/ast/structure-nodes/declaration-let-node.hpp>
#include <ale/ast/structure-nodes/assignation-node.hpp>
#include <ale/ast/structure-nodes/sequence-node.hpp>
#include <ale/ast/control-flow-nodes/while-loop-node.hpp>

#include <ale/ast/structure-nodes/function-node.hpp>
#include <ale/ast/expression-nodes/logical/negation-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/negative-node.hpp>
#include <ale/ast/expression-nodes/arithmetic/positive-node.hpp>

#include <ale/ast/constant-nodes/literals/decimal-node.hpp>
#include <ale/ast/constant-nodes/literals/signed-integer-node.hpp>
#include <ale/ast/constant-nodes/literals/unsigned-integer-node.hpp>
#include <ale/ast/constant-nodes/literals/string-node.hpp>
#include <ale/ast/constant-nodes/literals/false-node.hpp>
#include <ale/ast/constant-nodes/literals/true-node.hpp>
#include <ale/ast/constant-nodes/variable-node.hpp>

#include <ale/ast/utils/node-is-type.hpp>
#include <ale/ast/utils/xml-tree.hpp>
#include <ale/ast/utils/node-type-enum.hpp>
#include <ale/ast/utils/node-type-to-string.hpp>
#include <ale/ast/utils/bits-to-string.hpp>

namespace ale {
namespace ast {

template <typename type_t, typename pointer_t>
type_t *cast(const std::unique_ptr<pointer_t>& n)
{
	return static_cast<type_t *>(n.get());
}

class XMLTreePrinter {
public:

	XMLTreePrinter(
		std::ostream& os,
		const std::string_view start,
		const std::string_view sep,
		const bool use_tab,
		const bool include_attributes
	)
		: m_initial_tab_size(start.size()),
		  m_os(os),
		  m_sep(sep),
		  m_use_tab(use_tab),
		  m_include_attributes(include_attributes)
	{
		m_tabs.reserve(start.size() + 32 * sep.size());
		m_tabs += start;
	}

	void print_attributes(const ArithmeticAdditionNode&) const { }
	void print_attributes(const ArithmeticSubtractionNode&) const { }
	void print_attributes(const ArithmeticMultiplicationNode&) const { }
	void print_attributes(const ArithmeticDivisionNode&) const { }
	void print_attributes(const ArithmeticExponentiationNode&) const { }
	void print_attributes(const ArithmeticModulusNode&) const { }
	void print_attributes(const ComparisonEqualNode&) const { }
	void print_attributes(const ComparisonNotEqualNode&) const { }
	void print_attributes(const ComparisonLessEqualNode&) const { }
	void print_attributes(const ComparisonLessThanNode&) const { }
	void print_attributes(const ComparisonGreaterEqualNode&) const { }
	void print_attributes(const ComparisonGreaterThanNode&) const { }
	void print_attributes(const LogicalAndNode&) const { }
	void print_attributes(const LogicalOrNode&) const { }
	void print_attributes(const SubscopeModifierNode&) const { }
	void print_attributes(const CommaSeparatedGroupNode&) const { }
	void print_attributes(const SubscriptedVariableNode& n) const
	{
		std::print(
			m_os, "variable_name=\"{}\" indices_order=\"", n.get_variable_name()
		);
		const auto& indices = n.get_indices_order();
		if (indices.size() > 0) {
			std::print(m_os, "{}", indices.at(0));
			for (const size_t idx : indices | std::views::drop(1)) {
				std::print(m_os, ",{}", idx);
			}
		}
		std::print(m_os, "\"");
	}
	void print_attributes(const ProgramNode&) const { }
	void print_attributes(const IfElseNode&) const { }

	void print_attributes(const AssignationNode&) const { }
	void print_attributes(const DeclarationDeclareNode& n) const
	{
		std::print(m_os, "variable_type=\"{}\"", n.get_variable_type());
	}
	void print_attributes(const DeclarationConstNode& n) const
	{
		std::print(m_os, "variable_type=\"{}\"", n.get_variable_type());
	}
	void print_attributes(const DeclarationLetNode& n) const
	{
		std::print(m_os, "variable_type=\"{}\"", n.get_variable_type());
	}
	void print_attributes(const SequenceNode& n) const
	{
		const auto op_type = n.get_operator_type();

		std::print(
			m_os,
			"operator=\"{}\" depth=\"{}\"",
			op_type ? node_type_to_string(*op_type) : "??",
			n.get_depth()
		);
	}
	void print_attributes(const WhileLoopNode&) const { }

	void print_attributes(const FunctionNode& n) const
	{
		std::print(
			m_os,
			"name=\"{}\" return_type=\"{}\"",
			n.get_name(),
			n.get_return_type()
		);
	}
	void print_attributes(const NegationNode&) const { }
	void print_attributes(const NegativeNode&) const { }
	void print_attributes(const PositiveNode&) const { }

	void print_attributes(const LiteralTrueNode&) const { }
	void print_attributes(const LiteralFalseNode&) const { }
	void print_attributes(const LiteralSignedIntegerNode& n) const
	{
		std::print(
			m_os, "value=\"{}\" bits=\"{}\"", n.get_value(), n.get_num_bits()
		);
	}
	void print_attributes(const LiteralUnsignedIntegerNode& n) const
	{
		std::print(
			m_os, "value=\"{}\" bits=\"{}\"", n.get_value(), n.get_num_bits()
		);
	}
	void print_attributes(const LiteralDecimalNode& n) const
	{
		std::print(
			m_os, "value=\"{}\" bits=\"{}\"", n.get_value(), n.get_num_bits()
		);
	}
	void print_attributes(const LiteralStringNode& n) const
	{
		std::print(m_os, "value=\"{}\"", n.get_value());
	}
	void print_attributes(const VariableNode& n) const
	{
		std::print(m_os, "name=\"{}\"", n.get_variable_name());
	}

	void
	print_attributes(const std::unique_ptr<Node>& n, const node_type_e t) const
	{
		switch (t) {
			// n-ary nodes
		case node_type_e::Arithmetic_Addition:
			print_attributes(*cast<ArithmeticAdditionNode>(n));
			break;
		case node_type_e::Arithmetic_Subtraction:
			print_attributes(*cast<ArithmeticSubtractionNode>(n));
			break;
		case node_type_e::Arithmetic_Multiplication:
			print_attributes(*cast<ArithmeticMultiplicationNode>(n));
			break;
		case node_type_e::Arithmetic_Division:
			print_attributes(*cast<ArithmeticDivisionNode>(n));
			break;
		case node_type_e::Arithmetic_Exponentiation:
			print_attributes(*cast<ArithmeticExponentiationNode>(n));
			break;
		case node_type_e::Arithmetic_Modulus:
			print_attributes(*cast<ArithmeticModulusNode>(n));
			break;
		case node_type_e::Comparison_Equal:
			print_attributes(*cast<ComparisonEqualNode>(n));
			break;
		case node_type_e::Comparison_Not_Equal:
			print_attributes(*cast<ComparisonNotEqualNode>(n));
			break;
		case node_type_e::Comparison_Less_Equal:
			print_attributes(*cast<ComparisonLessEqualNode>(n));
			break;
		case node_type_e::Comparison_Less_Than:
			print_attributes(*cast<ComparisonLessThanNode>(n));
			break;
		case node_type_e::Comparison_Greater_Equal:
			print_attributes(*cast<ComparisonGreaterEqualNode>(n));
			break;
		case node_type_e::Comparison_Greater_Than:
			print_attributes(*cast<ComparisonGreaterThanNode>(n));
			break;
		case node_type_e::Logical_And:
			print_attributes(*cast<LogicalAndNode>(n));
			break;
		case node_type_e::Logical_Or:
			print_attributes(*cast<LogicalOrNode>(n));
			break;
		case node_type_e::Subscope_Modifier:
			print_attributes(*cast<SubscopeModifierNode>(n));
			break;
		case node_type_e::Comma_Separated_Group:
			print_attributes(*cast<CommaSeparatedGroupNode>(n));
			break;
		case node_type_e::Subscripted_Variable:
			print_attributes(*cast<SubscriptedVariableNode>(n));
			break;
		case node_type_e::Program:
			print_attributes(*cast<ProgramNode>(n));
			break;

			// ternary nodes

		case node_type_e::If_Else_Statement:
			print_attributes(*cast<IfElseNode>(n));
			break;

			// binary nodes

		case node_type_e::Assignation:
			print_attributes(*cast<AssignationNode>(n));
			break;
		case node_type_e::Declaration_Declare:
			print_attributes(*cast<DeclarationDeclareNode>(n));
			break;
		case node_type_e::Declaration_Const:
			print_attributes(*cast<DeclarationConstNode>(n));
			break;
		case node_type_e::Declaration_Let:
			print_attributes(*cast<DeclarationLetNode>(n));
			break;
		case node_type_e::Sequence:
			print_attributes(*cast<SequenceNode>(n));
			break;
		case node_type_e::While_Loop:
			print_attributes(*cast<WhileLoopNode>(n));
			break;

			// unary nodes

		case node_type_e::Negation:
			print_attributes(*cast<NegationNode>(n));
			break;
		case node_type_e::Negative:
			print_attributes(*cast<NegativeNode>(n));
			break;
		case node_type_e::Positive:
			print_attributes(*cast<PositiveNode>(n));
			break;

			// zero-ary nodes

		case node_type_e::Literal_True:
			print_attributes(*cast<LiteralTrueNode>(n));
			break;
		case node_type_e::Literal_False:
			print_attributes(*cast<LiteralFalseNode>(n));
			break;
		case node_type_e::Literal_Signed_Integer:
			print_attributes(*cast<LiteralSignedIntegerNode>(n));
			break;
		case node_type_e::Literal_Unsigned_Integer:
			print_attributes(*cast<LiteralUnsignedIntegerNode>(n));
			break;
		case node_type_e::Literal_Decimal:
			print_attributes(*cast<LiteralDecimalNode>(n));
			break;
		case node_type_e::Literal_String:
			print_attributes(*cast<LiteralStringNode>(n));
			break;
		case node_type_e::Variable:
			print_attributes(*cast<VariableNode>(n));
			break;

			// hybrid

		case node_type_e::Function:
			print_attributes(*cast<FunctionNode>(n));
			break;

			// others

		case node_type_e::None: break;
		}
	}

	// hybrid nodes

	void print_xml_tree(const FunctionNode& n, const size_t depth)
	{
		/// TODO: output children
		/*
		for (const auto& c : n.get_children()) {
			print_xml_tree(c, depth);
		}
		*/
		print_xml_tree(n.get_body(), depth);
	}

	// general function

	void print_xml_tree(const std::unique_ptr<Node>& n, const size_t depth)
	{
		const std::string_view current_tab = get_current_tab(depth);

		const auto t = n->get_node_type();

		if (is_node_n_ary(t)) {
			const auto& nary = *cast<NAryNode>(n);

			std::print(m_os, "{}<node type=\"{}\"", current_tab, t);
			if (m_include_attributes) {
				print_attributes(n, t);
			}
			std::println(m_os, ">");

			for (const auto& child : nary.get_children()) {
				print_xml_tree(child, depth + 1);
			}

			std::println(m_os, "{}</node>", current_tab);
			return;
		}

		if (is_node_ternary(t)) {
			const auto& ternary = *cast<TernaryNode>(n);

			std::print(m_os, "{}<node type=\"{}\"", current_tab, t);
			if (m_include_attributes) {
				print_attributes(n, t);
			}
			std::println(m_os, ">");

			print_xml_tree(ternary.get_first_child(), depth + 1);
			print_xml_tree(ternary.get_second_child(), depth + 1);
			print_xml_tree(ternary.get_third_child(), depth + 1);

			std::println(m_os, "{}</node>", current_tab);
			return;
		}

		if (is_node_binary(t)) {
			const auto& binary = *cast<BinaryNode>(n);

			std::print(m_os, "{}<node type=\"{}\"", current_tab, t);
			if (m_include_attributes) {
				print_attributes(n, t);
			}
			std::println(m_os, ">");

			print_xml_tree(binary.get_left_child(), depth + 1);
			print_xml_tree(binary.get_right_child(), depth + 1);

			std::println(m_os, "{}</node>", current_tab);
			return;
		}

		if (is_node_unary(t)) {
			const auto& unary = *cast<UnaryNode>(n);

			std::print(m_os, "{}<node type=\"{}\"", current_tab, t);
			if (m_include_attributes) {
				print_attributes(n, t);
			}
			std::println(m_os, ">");

			print_xml_tree(unary.get_child(), depth + 1);

			std::println(m_os, "{}</node>", current_tab);
			return;
		}

		if (is_node_zeroary(t)) {
			std::print(m_os, "{}<node type=\"{}\"", current_tab, t);
			if (m_include_attributes) {
				print_attributes(n, t);
			}
			std::println(m_os, "></node>");
			return;
		}

		// special cases
		if (is_node_hybrid(t)) {
			std::print(m_os, "{}<node type=\"{}\"", current_tab, t);
			if (m_include_attributes) {
				print_attributes(n, t);
			}
			std::println(m_os, ">");

			if (t == node_type_e::Function) {
				print_xml_tree(
					*static_cast<FunctionNode *>(n.get()), depth + 1
				);
			}

			std::println(m_os, "{}</node>", current_tab);
			return;
		}
	}

	[[nodiscard]] std::string_view get_current_tab(const size_t depth)
	{
		const size_t current_tab_length =
			m_initial_tab_size + depth * m_sep.size();

		if (m_use_tab and current_tab_length >= m_tabs.size()) {
			m_tabs += std::string{m_sep};
		}

		return m_use_tab ? std::string_view{m_tabs.data(), current_tab_length}
						 : "";
	}

private:

	std::string m_tabs;
	const size_t m_initial_tab_size;

	std::ostream& m_os;
	const std::string_view m_sep;
	const bool m_use_tab;
	const bool m_include_attributes;
};

void print_xml_tree(const std::unique_ptr<Node>& n, const PrintXMLTreeParams& p)
{
	XMLTreePrinter printer(
		p.os, p.start, p.sep, p.use_tab, p.include_attributes
	);
	printer.print_xml_tree(n, 0);
}

} // namespace ast
} // namespace ale
