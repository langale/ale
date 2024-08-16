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
 * @brief Not-equal comparison node.
 *
 * This is the usual equal comparison '!='. Every comparison returns a Boolean
 * value (true/false).
 *
 * This node implements the comparison of only two elements at once. The expression
 *
 * \f$n_1 \neq n_2\f$,
 *
 * where each \f$n_i\f$ is a node, is a comparison that is evaluated as per the
 * usual definition of "not equal".
 */
class comparison_not_equal_node : public comparison_node {
public:
	/// Constructor.
	comparison_not_equal_node() noexcept : comparison_node() { }
	/// Default destructor.
	virtual ~comparison_not_equal_node() noexcept = default;

	/* GETTERS */

	[[nodiscard]] node_type get_node_type() const noexcept {
		return node_type::comparison_not_equal;
	}

	[[nodiscard]] std::string_view get_operation_string() const noexcept {
		return "!=";
	}

	/* OTHERS */

	void print_tree_id(stream& os) const noexcept {
		os << "Not-equal comparison (!=)";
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
