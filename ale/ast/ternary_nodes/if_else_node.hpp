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
#include <ale/ast/ternary_node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/**
 * @brief If-else statement.
 *
 * This node implements the tree structure of an if-else statement.
 */
class if_else_node : public ternary_node {
public:
	/// Constructor.
	if_else_node() noexcept : ternary_node() { }
	/// Default destructor.
	virtual ~if_else_node() noexcept = default;

	/* GETTERS */

	[[nodiscard]] node_type get_node_type() const noexcept {
		return node_type::if_else_statement;
	}

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept;

	/* OTHERS */

	void print_tree_id(stream& os) const noexcept;
};

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
