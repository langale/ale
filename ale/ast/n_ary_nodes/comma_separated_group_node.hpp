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
 * @brief Variable group node.
 *
 * This node implements a list of values separated by a comma. These values
 */
class comma_separated_group_node : public n_ary_node {
public:
	/// Constructor.
	comma_separated_group_node() noexcept : n_ary_node() { }
	/// Default destructor.
	virtual ~comma_separated_group_node() noexcept = default;

	/* GETTERS */

	[[nodiscard]] node_type get_node_type() const noexcept {
		return node_type::comma_separated_group;
	}

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept;

	[[nodiscard]]
	std::vector<std::unique_ptr<node>>&& retrieve_children() noexcept {
		return std::move(m_children);
	}

	/* OTHERS */

	std::string_view get_operation_string() const noexcept {
		return ", .. ,";
	}

	void print_tree_id(stream& os) const noexcept {
		os << "Comma separated group";
	}
};

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
