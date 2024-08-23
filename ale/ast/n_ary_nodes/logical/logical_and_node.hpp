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
#include <ale/ast/n_ary_nodes/logical_node.hpp>

namespace ale {
namespace ast {

/**
 * @brief Logical and node.
 *
 * This is the usual logical conjunction operation 'and'.
 *
 * This is a specialized class for binary nodes \f$+\f$ the application of which
 * can be simplified from a (nested) binary tree of arbitrary depth to an n-ary
 * tree of height 2. That is, the expression
 *
 * \f$(((n_1 and n_2) and n_3) + \dots) and n_k = n_1 and n_2 and n_3 and \dots and n_k\f$
 *
 * can be reduced to
 *
 * \f$and (n_1, n_2, n_3, \dots, n_k)\f$
 *
 * where each \f$n_i\f$ is a node.
 */
class logical_and_node : public logical_node {
public:
	/// Constructor.
	logical_and_node() noexcept : logical_node() { }
	/// Default destructor.
	virtual ~logical_and_node() noexcept = default;

	/* GETTERS */

	[[nodiscard]] bool break_when() const noexcept {
		return false;
	}

	[[nodiscard]] node_type get_node_type() const noexcept {
		return node_type::logical_and;
	}

	[[nodiscard]] std::string_view get_operation_string() const noexcept {
		return "and";
	}

	/* OTHERS */

	void print_tree_id(stream& os) const noexcept {
		os << "And (and, &&)";
	}

protected:
	[[nodiscard]] bool compute(const bool left, const bool right) const noexcept {
		return left and right;
	}
};

} // -- namespace ast
} // -- namespace ale
