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
#include <any>

// ale includes
#include <ale/ast/node_type.hpp>
#include <ale/ast/node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/**
 * @brief Zero-ary node.
 *
 * Node with no children. This is a terminal node.
 */
class zero_ary_node : public node {
public:
	/// Default constructor.
	zero_ary_node() noexcept : node(), empty{'0'} { }
	/// Default destructor.
	virtual ~zero_ary_node() noexcept { }

	/* GETTERS */

	[[nodiscard]] bool is_n_ary_node() const noexcept { return false; }
	[[nodiscard]] bool is_ternary_node() const noexcept { return false; }
	[[nodiscard]] bool is_binary_node() const noexcept { return false; }
	[[nodiscard]] bool is_unary_node() const noexcept { return false; }
	[[nodiscard]] bool is_terminal_node() const noexcept { return true; }

	/* OTHERS */

	void print_tree(stream& os, const std::string& tab) const noexcept;

private:
	/// 'Empty' value holding a char.
	const std::any empty;
};

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
