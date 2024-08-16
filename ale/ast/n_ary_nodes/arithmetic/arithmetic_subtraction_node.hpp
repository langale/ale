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

// ale includes
#include <ale/ast/n_ary_nodes/arithmetic_node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/**
 * @brief Arithmetic subtraction node.
 *
 * This is the usual subtraction operation '-'.
 *
 * This is a specialized class for binary nodes \f$-\f$ the application of which
 * can be simplified from a (nested) binary tree of arbitrary depth to an n-ary
 * tree of height 2. That is, the expression
 *
 * \f$(((n_1 - n_2) - n_3) - \dots) - n_k = n_1 - n_2 - n_3 - \dots - n_k\f$
 *
 * can be reduced to
 *
 * \f$-(n_1, n_2, n_3, \dots, n_k)\f$
 *
 * where each \f$n_i\f$ is a node.
 *
 * Notice that \f$a - b - c - (d - e - f) \neq a - b - c - d - e - f\f$.
 */
class arithmetic_subtraction_node : public arithmetic_node {
public:
	/// Constructor.
	arithmetic_subtraction_node() noexcept : arithmetic_node() { }
	/// Default destructor.
	virtual ~arithmetic_subtraction_node() noexcept = default;

	/* GETTERS */

	[[nodiscard]] node_type get_node_type() const noexcept {
		return node_type::arithmetic_subtraction;
	}

	[[nodiscard]] std::string_view get_operation_string() const noexcept {
		return "-";
	}

	/* OTHERS */

	void print_tree_id(stream& os) const noexcept {
		os << "Subtraction (-)";
	}

protected:
	[[nodiscard]]
	std::optional<std::any> compute
	(const std::any& left, const std::any& right)
	const noexcept;
};

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
