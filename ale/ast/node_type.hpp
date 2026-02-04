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

#include <string_view>
#include <cstdint>

namespace ale {
namespace ast {

/// All the different types of nodes.
enum class node_type_t : std::uint8_t {
	/* n-ary nodes */

	/// Arithmetic addition. Subtype of @ref ale::ast::ArithmeticAdditionNode.
	Arithmetic_Addition,
	/// Arithmetic substraction. Subtype of @ref ale::ast::ArithmeticSubtractionNode.
	Arithmetic_Subtraction,
	/// Arithmetic multiplication. Subtype of @ref ale::ast::ArithmeticMultiplicationNode.
	Arithmetic_Multiplication,
	/// Arithmetic division. Subtype of @ref ale::ast::ArithmeticDivisionNode.
	Arithmetic_Division,
	/// Arithmetic exponentiation. Subtype of @ref ale::ast::ArithmeticExponentiationNode.
	Arithmetic_Exponentiation,
	/// Arithmetic modulus. Subtype of @ref ale::ast::ArithmeticModulusNode.
	Arithmetic_Modulus,

	/// Equal comparison. Subtype of @ref ale::ast::ComparisonEqualNode.
	Comparison_Equal,
	/// Not-equal comparison. Subtype of @ref ale::ast::ComparisonNotEqualNode.
	Comparison_Not_Equal,
	/// Less than or equal to (<=) comparison. Subtype of @ref ale::ast::ComparisonLessEqualNode.
	Comparison_Less_Equal,
	/// Less than (<) comparison. Subtype of @ref ale::ast::ComparisonLessThanNode.
	Comparison_Less_Than,
	/// Greater than or equal to (>=) comparison. Subtype of @ref ale::ast::ComparisonGreaterEqualNode.
	Comparison_Greater_Equal,
	/// Greater than (>) comparison. Subtype of @ref ale::ast::ComparisonGreaterThanNode.
	Comparison_Greater_Than,

	/// Logical And. Subtype of @ref ale::ast::LogicalAndNode.
	Logical_And,
	/// Logical Or. Subtype of @ref ale::ast::LogicalOrNode.
	Logical_Or,

	/// Subscope modifier. Subtype of @ref ale::ast::SubscopeModifierNode.
	Subscope_Modifier,
	/// Variable group. Subtype of @ref ale::ast::CommaSeparatedGroupNode.
	Comma_Separated_Group,
	/// Subscripted variable. Subtype of @ref ale::ast::SubscriptedVariableNode.
	Subscripted_Variable,

	/* ternary nodes */

	/// If-else statement. Subtype of @ref ale::ast::TernaryNode.
	If_Else_Statement,

	/* binary nodes */

	/// Assignation node @ref ale::ast::AssignationNode.
	Assignation,
	/// Declaration node @ref ale::ast::DeclarationNode.
	Declaration,
	/// Variable sequence node @ref ale::ast::VariableSequenceNode.
	Variable_Sequence,
	/// While loop node @ref ale::ast::WhileLoopNode.
	While_Loop,

	/* unary nodes */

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
	/// Variable node @ref ale::ast::VariableNode.
	Variable,
	/// Literal value (integer or decimal) node @ref ale::ast::LiteralNode.
	Literal,

	/* invalid type */

	/// Type to signal an invalid value.
	None
};

/// Converts a node type to a string.
[[nodiscard]] inline std::string_view
node_type_to_string(node_type_t t) noexcept
{
	switch (t) {
	/* n-ary nodes */
	case node_type_t::Arithmetic_Addition:	  return "arithmetic addition";
	case node_type_t::Arithmetic_Subtraction: return "arithmetic subtraction";
	case node_type_t::Arithmetic_Multiplication:
		return "arithmetic multiplication";
	case node_type_t::Arithmetic_Division: return "arithmetic division";
	case node_type_t::Arithmetic_Exponentiation:
		return "arithmetic exponentiation";
	case node_type_t::Arithmetic_Modulus:	return "arithmetic modulus";

	case node_type_t::Comparison_Equal:		return "comparison equal (==)";
	case node_type_t::Comparison_Not_Equal: return "comparison not-equal (!=)";
	case node_type_t::Comparison_Less_Equal:
		return "comparison less equal (<=)";
	case node_type_t::Comparison_Less_Than: return "comparison less than (<)";
	case node_type_t::Comparison_Greater_Equal:
		return "comparison greater equal (>=)";
	case node_type_t::Comparison_Greater_Than:
		return "comparison greater than (>)";

	case node_type_t::Logical_And:			 return "and (logical)";
	case node_type_t::Logical_Or:			 return "or (logical)";

	case node_type_t::Comma_Separated_Group: return "comma separated group";
	case node_type_t::Subscope_Modifier:	 return "subscope modifier";
	case node_type_t::Subscripted_Variable:
		return "subscripted variable";

		/* ternary nodes */

	case node_type_t::If_Else_Statement:
		return "if statement";

		/* binary nodes */

	case node_type_t::Assignation:		 return "variable assignation (=)";
	case node_type_t::Declaration:		 return "variable declaration (=)";
	case node_type_t::Variable_Sequence: return "variable sequence (...)";
	case node_type_t::While_Loop:
		return "while loop";

		/* unary nodes */

	case node_type_t::Negation: return "negation (unary, Boolean)";
	case node_type_t::Negative: return "negation (unary, arithmetic)";
	case node_type_t::Positive:
		return "positive (unary, arithmetic)";

		/* zero-ary nodes */

	case node_type_t::Literal_True:	 return "true (logical)";
	case node_type_t::Literal_False: return "false (logical)";
	case node_type_t::Variable:		 return "variable";
	case node_type_t::Literal:
		return "literal";

		/* invalid values */

	case node_type_t::None:
	default:				return "None";
	}
	return "?";
}

} // namespace ast
} // namespace ale
