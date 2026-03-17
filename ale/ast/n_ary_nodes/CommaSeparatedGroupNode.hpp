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

#include <ale/ast/utils/node_type_enum.hpp>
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
	/// Deleted copy constructor.
	CommaSeparatedGroupNode(const CommaSeparatedGroupNode&) noexcept = delete;
	/// Deleted move constructor.
	CommaSeparatedGroupNode(CommaSeparatedGroupNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	CommaSeparatedGroupNode&
	operator= (const CommaSeparatedGroupNode&) noexcept = delete;
	/// Deleted move assignment operator.
	CommaSeparatedGroupNode&
	operator= (CommaSeparatedGroupNode&&) noexcept = delete;
	/// Default destructor.
	~CommaSeparatedGroupNode() noexcept override = default;

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Comma_Separated_Group;
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto comma = std::make_unique<CommaSeparatedGroupNode>();
		for (const auto& child : m_children) {
			comma->push_node(child->clone(), false);
		}
		return comma;
	}

	/* OTHERS */

	void print_tree_id(std::ostream& os) const override
	{
		os << "Comma separated group";
	}
};

} // namespace ast
} // namespace ale
