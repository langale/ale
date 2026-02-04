/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 - 2026 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/langale/ale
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

#include <memory>

#include <ale/ast/node_type.hpp>
#include <ale/ast/NAryNode.hpp>

namespace ale {
namespace ast {

/**
 * @brief Variable group node.
 *
 * This node implements a list of values separated by a comma. These values
 */
class CommaSeparatedGroupNode : public NAryNode {
public:

	/// Constructor.
	CommaSeparatedGroupNode() noexcept
		: NAryNode()
	{ }
	/// Default destructor.
	virtual ~CommaSeparatedGroupNode() noexcept = default;

	/* GETTERS */

	[[nodiscard]] node_type_t get_node_type() const noexcept
	{
		return node_type_t::Comma_Separated_Group;
	}

	[[nodiscard]] std::vector<std::unique_ptr<Node>>&&
	retrieve_children() noexcept
	{
		return std::move(m_children);
	}

	/* OTHERS */

	void print_tree_id(Stream& os) const noexcept
	{
		os << "Comma separated group";
	}
};

} // namespace ast
} // namespace ale
