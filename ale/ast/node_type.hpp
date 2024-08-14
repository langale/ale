/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/lluisalemanypuig/alelang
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

// C++ includes
#include <string_view>

namespace ale {
namespace AST {
namespace nodes {

/// All the different types of nodes.
enum class node_type {
	/// Logical And. Subtype of @ref ale::AST::nodes::n_ary_node.
	Logical_And,
	/// Logical Or. Subtype of @ref ale::AST::nodes::n_ary_node.
	Logical_Or,
	/// Arithmetic addition. Subtype of @ref ale::AST::nodes::n_ary_node.
	Arithmetic_Addition,
	/// Arithmetic substraction. Subtype of @ref ale::AST::nodes::n_ary_node.
	Arithmetic_Subtraction,
	/// Arithmetic multiplication. Subtype of @ref ale::AST::nodes::n_ary_node.
	Arithmetic_Multiplication,
	/// Arithmetic division. Subtype of @ref ale::AST::nodes::n_ary_node.
	Arithmetic_Division,
	/// Arithmetic exponentiation. Subtype of @ref ale::AST::nodes::n_ary_node.
	Arithmetic_Exponentiation,
	/// Arithmetic modulus. Subtype of @ref ale::AST::nodes::n_ary_node.
	Arithmetic_Modulus,
	/// Subscope modifier. Subtype of @ref ale::AST::nodes::n_ary_node.
	SubscopeModifier,

	/// Equal comparison. Subtype of @ref ale::AST::nodes::n_ary_node.
	Comparison_Equal,
	/// Not-equal comparison. Subtype of @ref ale::AST::nodes::n_ary_node.
	Comparison_NotEqual,
	/// Less than or equal to (<=) comparison. Subtype of @ref ale::AST::nodes::n_ary_node.
	Comparison_LessEqual,
	/// Less than (<) comparison. Subtype of @ref ale::AST::nodes::n_ary_node.
	Comparison_LessThan,
	/// Greater than or equal to (>=) comparison. Subtype of @ref ale::AST::nodes::n_ary_node.
	Comparison_GreaterEqual,
	/// Greater than (>) comparison. Subtype of @ref ale::AST::nodes::n_ary_node.
	Comparison_GreaterThan,

	/// If statement. Subtype of @ref ale::AST::nodes::ternary_ary_node.
	IfStatement,

	/// While loop. Subtype of @ref ale::AST::nodes::binary_ary_node.
	WhileLoop,
	/// Assignation node. Subtype of @ref ale::AST::nodes::binary_node.
	Assignation,
	/// Declaration node. Subtype of @ref ale::AST::nodes::binary_node.
	Declaration,

	/// Negation (unary not). Subtype of @ref ale::AST::nodes::unary_node.
	Negation,
	/// Negative (unary -). Subtype of @ref ale::AST::nodes::unary_node.
	Negative,
	/// Positive (unary +). Subtype of @ref ale::AST::nodes::unary_node.
	Positive,

	/// True node. Subtype of @ref ale::AST::nodes::zero_ary_node.
	True,
	/// False node. Subtype of @ref ale::AST::nodes::zero_ary_node.
	False,
	/// Variable name. Subtype of @ref ale::AST::nodes::zero_ary_node.
	Variable,
	/// Literal value (integer or decimal). Subtype of @ref ale::AST::nodes::zero_ary_node.
	Literal,

	/// Type to signal an invalid value.
	None
};

/// Converts a node type to a string.
[[nodiscard]] inline std::string_view node_type_to_string(node_type t) noexcept {
	switch (t) {
	case node_type::Logical_And: return "and (logical)";
	case node_type::Logical_Or: return "or (logical)";
	case node_type::Arithmetic_Addition: return "arithmetic addition";
	case node_type::Arithmetic_Subtraction: return "arithmetic subtraction";
	case node_type::Arithmetic_Multiplication: return "arithmetic multiplication";
	case node_type::Arithmetic_Division: return "arithmetic division";
	case node_type::Arithmetic_Exponentiation: return "arithmetic exponentiation";
	case node_type::Arithmetic_Modulus: return "arithmetic modulus";

	case node_type::Comparison_Equal: return "comparison equal (==)";
	case node_type::Comparison_NotEqual: return "comparison not-equal (!=)";
	case node_type::Comparison_LessEqual: return "comparison less equal (<=)";
	case node_type::Comparison_LessThan: return "comparison less than (<)";
	case node_type::Comparison_GreaterEqual: return "comparison greater equal (>=)";
	case node_type::Comparison_GreaterThan: return "comparison greater than (>)";

	case node_type::IfStatement: return "if statement";

	case node_type::WhileLoop: return "while loop";
	case node_type::Assignation: return "variable assignation (=)";
	case node_type::Declaration: return "variable declaration (=)";

	case node_type::Negation: return "negation (unary, Boolean)";
	case node_type::Negative: return "negation (unary, arithmetic)";
	case node_type::Positive: return "positive (unary, arithmetic)";

	case node_type::True: return "true (logical)";
	case node_type::False: return "false (logical)";
	case node_type::Variable: return "var";
	case node_type::Literal: return "lit";
	case node_type::SubscopeModifier: return "subscope modifier";

	case node_type::None: return "None";
	}
	return "?";
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
