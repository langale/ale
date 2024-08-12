/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *      https://github.com/LAL-project/linear-arrangement-library.git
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
 *     https://github.com/lluisalemanypuig/alelang
 *
 ********************************************************************/

#pragma once

// C++ includes
#include <string>
#include <any>

// ale includes
#include <ale/ast/node_type.hpp>
#include <ale/ast/zero_ary_node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/// Node containing a literal value.
class literal_node : public zero_ary_node {
public:
	/// Default constructor.
	literal_node() noexcept : zero_ary_node() { }
	/// Default destructor.
	virtual ~literal_node() noexcept { }

	/* MODIFIERS */

	void clear() noexcept { }

	/* SETTERS */

	/// Sets an integer value to this node.
	template <typename T>
	void set_value(T&& v) noexcept {
		m_value = std::move(v);
	}

	/* GETTERS */

	[[nodiscard]] node_type get_node_type() const noexcept { return node_type::Literal; }

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept
	{ return m_value; }

	/* OTHERS */

	void print_code(stream& os, const std::string& tab) const noexcept;

	void print_tree_id(stream& os) const noexcept;

private:
	/// The value held in this node.
	std::any m_value;
};

/// Factory method to create a literal node.
[[nodiscard]]
inline std::unique_ptr<literal_node> make_literal_node(std::any&& v) noexcept {
	std::unique_ptr<literal_node> n = std::make_unique<literal_node>();
	n->set_value(std::move(v));
	return n;
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
