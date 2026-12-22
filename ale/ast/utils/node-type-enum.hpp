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

#pragma once

#include <cstdint>

namespace ale {
namespace ast {

/// All the different types of nodes.
enum class node_type_e : std::uint8_t {
	/* n-ary nodes */

	/// Arithmetic addition node @ref ale::ast::ArithmeticAdditionNode.
	Arithmetic_Addition,
	/// Arithmetic substraction node @ref ale::ast::ArithmeticSubtractionNode.
	Arithmetic_Subtraction,
	/// Arithmetic multiplication node @ref ale::ast::ArithmeticMultiplicationNode.
	Arithmetic_Multiplication,
	/// Arithmetic division node @ref ale::ast::ArithmeticDivisionNode.
	Arithmetic_Division,
	/// Arithmetic exponentiation node @ref ale::ast::ArithmeticExponentiationNode.
	Arithmetic_Exponentiation,
	/// Arithmetic modulus node @ref ale::ast::ArithmeticModulusNode.
	Arithmetic_Modulus,

	/// Equal comparison node @ref ale::ast::ComparisonEqualNode.
	Comparison_Equal,
	/// Not-equal comparison node @ref ale::ast::ComparisonNotEqualNode.
	Comparison_Not_Equal,
	/// Less than or equal to (<=) comparison node @ref ale::ast::ComparisonLessEqualNode.
	Comparison_Less_Equal,
	/// Less than (<) comparison node @ref ale::ast::ComparisonLessThanNode.
	Comparison_Less_Than,
	/// Greater than or equal to (>=) comparison node @ref ale::ast::ComparisonGreaterEqualNode.
	Comparison_Greater_Equal,
	/// Greater than (>) comparison node @ref ale::ast::ComparisonGreaterThanNode.
	Comparison_Greater_Than,

	/// Logical And node @ref ale::ast::LogicalAndNode.
	Logical_And,
	/// Logical Or node @ref ale::ast::LogicalOrNode.
	Logical_Or,

	/// Subscope modifier node @ref ale::ast::SubscopeModifierNode.
	Subscope_Modifier,
	/// Variable group node @ref ale::ast::CommaSeparatedGroupNode.
	Comma_Separated_Group,
	/// Subscripted variable node @ref ale::ast::SubscriptedVariableNode.
	Subscripted_Variable,

	/// Program node @ref ale::ast::Program.
	Program,

	/* ternary nodes */

	/// If-else statement node @ref ale::ast::TernaryNode.
	If_Else_Statement,

	/* binary nodes */

	/// Assignation node @ref ale::ast::AssignationNode.
	Assignation,
	/// Declaration node @ref ale::ast::DeclarationNode.
	Declaration_Declare,
	/// Declaration node @ref ale::ast::DeclarationNode.
	Declaration_Const,
	/// Declaration node @ref ale::ast::DeclarationNode.
	Declaration_Let,
	/// Sequence node @ref ale::ast::SequenceNode.
	Sequence,
	/// While loop node @ref ale::ast::WhileLoopNode.
	While_Loop,

	/* unary nodes */

	/// Function (fn) node @ref ale::ast::FunctionNode.
	Function,
	/// Negation (unary not) node @ref ale::ast::NegationNode.
	Negation,
	/// Negative (unary -) node @ref ale::ast::NegativeNode.
	Negative,
	/// Positive (unary +) node @ref ale::ast::PositiveNode.
	Positive,

	/* zero-ary nodes */

	/// True node @ref ale::ast::TrueNode.
	Literal_True,
	/// False node @ref ale::ast::FalseNode.
	Literal_False,
	/// Literal signed integer node @ref ale::ast::LiteralSignedIntegerNode.
	Literal_Signed_Integer,
	/// Literal unsigned integer node @ref ale::ast::LiteralUnsignedIntegerNode.
	Literal_Unsigned_Integer,
	/// Literal decimal node @ref ale::ast::LiteralDecimalNode.
	Literal_Decimal,
	/// Literal decimal node @ref ale::ast::LiteralStringNode.
	Literal_String,
	/// Variable node @ref ale::ast::VariableNode.
	Variable,

	/* invalid type */

	/// Type to signal an invalid value.
	None
};

} // namespace ast
} // namespace ale
