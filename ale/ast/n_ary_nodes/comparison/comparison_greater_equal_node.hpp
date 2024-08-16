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
#include <ale/ast/n_ary_nodes/comparison_node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/**
 * @brief Greater than or equal to comparison node.
 *
 * This is the usual equal comparison '>='. Every comparison returns a Boolean
 * value (true/false).
 *
 * This node implements the comparison of multiple elements at once. The expression
 *
 * \f$n_1 \ge n_2 \ge n_3 \ge \dots \ge n_k\f$,
 *
 * where each \f$n_i\f$ is a node, is a comparison that is evaluated in consecutive
 * elements \f$n_i \ge n_{i+1}\f$ for all \f$1 \le i \le k-1\f$.
 *
 * Notice, however, that
 *
 * \f$n_1 \ge n_2 \ge n_3 \ge \dots \ge n_k \neq (n_1 \ge n_2) \ge n_3 \ge \dots \ge n_k\f$,
 *
 * where \f$(n_1 \ge n_2)\f$ in the RHS is evaluated as a true/false value which
 * will make the comparison in the RHS be evaluated as
 *
 * \f$ Boolean \ge n_3 \ge \dots \ge n_k\f$.
 */
class comparison_greater_equal_node : public comparison_node {
public:
	/// Constructor.
	comparison_greater_equal_node() noexcept : comparison_node() { }
	/// Default destructor.
	virtual ~comparison_greater_equal_node() noexcept = default;

	/* GETTERS */

	[[nodiscard]] node_type get_node_type() const noexcept {
		return node_type::comparison_greater_equal;
	}

	[[nodiscard]] std::string_view get_operation_string() const noexcept {
		return ">=";
	}

	/* OTHERS */

	void print_tree_id(stream& os) const noexcept {
		os << "Greater equal comparison (>=)";
	}

protected:
	[[nodiscard]]
	std::optional<bool> compare
	(const std::any& left, const std::any& right)
	const noexcept;
};

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
