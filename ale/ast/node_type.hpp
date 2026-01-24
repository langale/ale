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
namespace ast {

/// All the different types of nodes.
enum class node_type {
	/* n-ary nodes */

	/// Arithmetic addition. Subtype of @ref ale::ast::n_ary_node.
	arithmetic_addition,
	/// Arithmetic substraction. Subtype of @ref ale::ast::n_ary_node.
	arithmetic_subtraction,
	/// Arithmetic multiplication. Subtype of @ref ale::ast::n_ary_node.
	arithmetic_multiplication,
	/// Arithmetic division. Subtype of @ref ale::ast::n_ary_node.
	arithmetic_division,
	/// Arithmetic exponentiation. Subtype of @ref ale::ast::n_ary_node.
	arithmetic_exponentiation,
	/// Arithmetic modulus. Subtype of @ref ale::ast::n_ary_node.
	arithmetic_modulus,

	/// Equal comparison. Subtype of @ref ale::ast::n_ary_node.
	comparison_equal,
	/// Not-equal comparison. Subtype of @ref ale::ast::n_ary_node.
	comparison_not_equal,
	/// Less than or equal to (<=) comparison. Subtype of @ref ale::ast::n_ary_node.
	comparison_less_equal,
	/// Less than (<) comparison. Subtype of @ref ale::ast::n_ary_node.
	comparison_less_than,
	/// Greater than or equal to (>=) comparison. Subtype of @ref ale::ast::n_ary_node.
	comparison_greater_equal,
	/// Greater than (>) comparison. Subtype of @ref ale::ast::n_ary_node.
	comparison_greater_than,

	/// Logical And. Subtype of @ref ale::ast::n_ary_node.
	logical_and,
	/// Logical Or. Subtype of @ref ale::ast::n_ary_node.
	logical_or,

	/// Subscope modifier. Subtype of @ref ale::ast::n_ary_node.
	subscope_modifier,
	/// Variable group. Subtype of @ref ale::ast::n_ary_node.
	comma_separated_group,
	/// Subscripted variable. Subtype of @ref ale::ast::unary_node.
	subscripted_variable,

	/* ternary nodes */

	/// If-else statement. Subtype of @ref ale::ast::ternary_node.
	if_else_statement,

	/* binary nodes */

	/// Assignation node. Subtype of @ref ale::ast::binary_node.
	assignation,
	/// Declaration node. Subtype of @ref ale::ast::binary_node.
	declaration,
	/// Variable sequence node. Subtype of @ref ale::ast::binary_node.
	variable_sequence,
	/// While loop. Subtype of @ref ale::ast::binary_node.
	while_loop,

	/* unary nodes */

	/// Negation (unary not). Subtype of @ref ale::ast::unary_node.
	negation,
	/// Negative (unary -). Subtype of @ref ale::ast::unary_node.
	negative,
	/// Positive (unary +). Subtype of @ref ale::ast::unary_node.
	positive,

	/* zero-ary nodes */

	/// True node. Subtype of @ref ale::ast::zero_ary_node.
	literal_true,
	/// False node. Subtype of @ref ale::ast::zero_ary_node.
	literal_false,
	/// Variable name. Subtype of @ref ale::ast::zero_ary_node.
	variable,
	/// Literal value (integer or decimal). Subtype of @ref ale::ast::zero_ary_node.
	literal,

	/* invalid type */

	/// Type to signal an invalid value.
	None
};

/// Converts a node type to a string.
[[nodiscard]] inline std::string_view node_type_to_string(node_type t) noexcept
{
	switch (t) {
	/* n-ary nodes */
	case node_type::arithmetic_addition:	return "arithmetic addition";
	case node_type::arithmetic_subtraction: return "arithmetic subtraction";
	case node_type::arithmetic_multiplication:
		return "arithmetic multiplication";
	case node_type::arithmetic_division: return "arithmetic division";
	case node_type::arithmetic_exponentiation:
		return "arithmetic exponentiation";
	case node_type::arithmetic_modulus:	   return "arithmetic modulus";

	case node_type::comparison_equal:	   return "comparison equal (==)";
	case node_type::comparison_not_equal:  return "comparison not-equal (!=)";
	case node_type::comparison_less_equal: return "comparison less equal (<=)";
	case node_type::comparison_less_than:  return "comparison less than (<)";
	case node_type::comparison_greater_equal:
		return "comparison greater equal (>=)";
	case node_type::comparison_greater_than:
		return "comparison greater than (>)";

	case node_type::logical_and:		   return "and (logical)";
	case node_type::logical_or:			   return "or (logical)";

	case node_type::comma_separated_group: return "comma separated group";
	case node_type::subscope_modifier:	   return "subscope modifier";
	case node_type::subscripted_variable:
		return "subscripted variable";

		/* ternary nodes */

	case node_type::if_else_statement:
		return "if statement";

		/* binary nodes */

	case node_type::assignation:	   return "variable assignation (=)";
	case node_type::declaration:	   return "variable declaration (=)";
	case node_type::variable_sequence: return "variable sequence (...)";
	case node_type::while_loop:
		return "while loop";

		/* unary nodes */

	case node_type::negation: return "negation (unary, Boolean)";
	case node_type::negative: return "negation (unary, arithmetic)";
	case node_type::positive:
		return "positive (unary, arithmetic)";

		/* zero-ary nodes */

	case node_type::literal_true:  return "true (logical)";
	case node_type::literal_false: return "false (logical)";
	case node_type::variable:	   return "var";
	case node_type::literal:
		return "lit";

		/* invalid values */

	case node_type::None: return "None";
	}
	return "?";
}

} // namespace ast
} // namespace ale
