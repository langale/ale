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

#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticAdditionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticSubtractionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticMultiplicationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticDivisionNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticExponentiationNode.hpp>
#include <ale/ast/n_ary_nodes/arithmetic/ArithmeticModulusNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonLessEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterThanNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonGreaterEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonEqualNode.hpp>
#include <ale/ast/n_ary_nodes/comparison/ComparisonNotEqualNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalAndNode.hpp>
#include <ale/ast/n_ary_nodes/logical/LogicalOrNode.hpp>
#include <ale/ast/n_ary_nodes/CommaSeparatedGroupNode.hpp>
#include <ale/ast/n_ary_nodes/ProgramNode.hpp>
#include <ale/ast/n_ary_nodes/SubscopeModifierNode.hpp>
#include <ale/ast/n_ary_nodes/SubscriptedVariableNode.hpp>

#include <ale/ast/ternary_nodes/IfElseNode.hpp>

#include <ale/ast/binary_nodes/declaration_nodes/DeclarationConstNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationDeclareNode.hpp>
#include <ale/ast/binary_nodes/declaration_nodes/DeclarationLetNode.hpp>
#include <ale/ast/binary_nodes/AssignationNode.hpp>
#include <ale/ast/binary_nodes/SequenceNode.hpp>
#include <ale/ast/binary_nodes/WhileLoopNode.hpp>

#include <ale/ast/hybrid_nodes/FunctionNode.hpp>
#include <ale/ast/unary_nodes/NegationNode.hpp>
#include <ale/ast/unary_nodes/NegativeNode.hpp>
#include <ale/ast/unary_nodes/PositiveNode.hpp>

#include <ale/ast/zero_ary_nodes/literal_nodes/LiteralStringNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralFalseNode.hpp>
#include <ale/ast/zero_ary_nodes/LiteralTrueNode.hpp>
#include <ale/ast/zero_ary_nodes/VariableNode.hpp>

namespace ale {
namespace ast {

std::unique_ptr<Node> make_node_from_type(const node_type_e t)
{
	switch (t) {
		// n-ary nodes

	case node_type_e::Arithmetic_Addition:
		return std::make_unique<ArithmeticAdditionNode>();
	case node_type_e::Arithmetic_Subtraction:
		return std::make_unique<ArithmeticSubtractionNode>();
	case node_type_e::Arithmetic_Multiplication:
		return std::make_unique<ArithmeticMultiplicationNode>();
	case node_type_e::Arithmetic_Division:
		return std::make_unique<ArithmeticDivisionNode>();
	case node_type_e::Arithmetic_Exponentiation:
		return std::make_unique<ArithmeticExponentiationNode>();
	case node_type_e::Arithmetic_Modulus:
		return std::make_unique<ArithmeticModulusNode>();
	case node_type_e::Comparison_Equal:
		return std::make_unique<ComparisonEqualNode>();
	case node_type_e::Comparison_Not_Equal:
		return std::make_unique<ComparisonNotEqualNode>();
	case node_type_e::Comparison_Less_Equal:
		return std::make_unique<ComparisonLessEqualNode>();
	case node_type_e::Comparison_Less_Than:
		return std::make_unique<ComparisonLessThanNode>();
	case node_type_e::Comparison_Greater_Equal:
		return std::make_unique<ComparisonGreaterEqualNode>();
	case node_type_e::Comparison_Greater_Than:
		return std::make_unique<ComparisonGreaterThanNode>();
	case node_type_e::Logical_And: return std::make_unique<LogicalAndNode>();
	case node_type_e::Logical_Or:  return std::make_unique<LogicalOrNode>();
	case node_type_e::Subscope_Modifier:
		return std::make_unique<SubscopeModifierNode>();
	case node_type_e::Comma_Separated_Group:
		return std::make_unique<CommaSeparatedGroupNode>();
	case node_type_e::Subscripted_Variable:
		return std::make_unique<SubscriptedVariableNode>();
	case node_type_e::Program:
		return std::make_unique<ProgramNode>();

		// Ternary nodes

	case node_type_e::If_Else_Statement:
		return std::make_unique<IfElseNode>();

		// Binary nodes

	case node_type_e::Assignation: return std::make_unique<AssignationNode>();
	case node_type_e::Declaration_Declare:
		return std::make_unique<DeclarationDeclareNode>();
	case node_type_e::Declaration_Const:
		return std::make_unique<DeclarationConstNode>();
	case node_type_e::Declaration_Let:
		return std::make_unique<DeclarationLetNode>();
	case node_type_e::Sequence: return std::make_unique<SequenceNode>();
	case node_type_e::While_Loop:
		return std::make_unique<WhileLoopNode>();

		// Unary nodes

	case node_type_e::Function: return std::make_unique<FunctionNode>();
	case node_type_e::Negation: return std::make_unique<NegationNode>();
	case node_type_e::Negative: return std::make_unique<NegativeNode>();
	case node_type_e::Positive:
		return std::make_unique<PositiveNode>();

		// Zero-ary nodes

	case node_type_e::Literal_True: return std::make_unique<LiteralTrueNode>();
	case node_type_e::Literal_False:
		return std::make_unique<LiteralFalseNode>();
	case node_type_e::Literal_Signed_Integer:
		return std::make_unique<LiteralSignedIntegerNode>();
	case node_type_e::Literal_Unsigned_Integer:
		return std::make_unique<LiteralUnsignedIntegerNode>();
	case node_type_e::Literal_Decimal:
		return std::make_unique<LiteralDecimalNode>();
	case node_type_e::Literal_String:
		return std::make_unique<LiteralStringNode>();
	case node_type_e::Variable:
		return std::make_unique<VariableNode>();

		// Invalid types

	case node_type_e::None: return nullptr;
	}
	return nullptr;
}

} // namespace ast
} // namespace ale
