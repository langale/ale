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
#include <memory>

// ale includes
#include <ale/memory/memory.hpp>
#include <ale/ast/node_type.hpp>
#include <ale/ast/n_ary_node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/**
 * @brief Subscope modifier.
 *
 * This node implements the pushing and popping of subscopes into the current
 * scope, and the execution of all the nodes between the push and pop operations.
 */
class subscope_modifier_node : public n_ary_node {
public:
	/// Default constructor.
	subscope_modifier_node() noexcept : n_ary_node() { }
	/// Default destructor.
	virtual ~subscope_modifier_node() noexcept { }

	/* MODIFIERS */

	void link_memory(std::shared_ptr<memory::memory> mem) noexcept {
		m_memory = mem;
	}

	/* GETTERS */

	[[nodiscard]] node_type get_node_type() const noexcept
	{ return node_type::subscope_modifier; }

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept;

	[[nodiscard]]
	std::vector<std::unique_ptr<node>>&& retrieve_children() noexcept
	{ return std::move(m_children); }

	/* OTHERS */

	std::string_view get_operation_string() const noexcept { return "{..}"; }

	void print_tree_id(stream& os) const noexcept
	{ os << "Subscope modifier"; }

private:
	/// Pointer to the memory of the program this node is associated to.
	std::shared_ptr<memory::memory> m_memory;
};

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
