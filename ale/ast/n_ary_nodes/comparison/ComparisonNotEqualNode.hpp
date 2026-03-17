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

#include <ostream>

#include <ale/ast/n_ary_nodes/ComparisonNode.hpp>

namespace ale {
namespace ast {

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
class ComparisonNotEqualNode : public ComparisonNode {
public:

	/// Constructor.
	ComparisonNotEqualNode() noexcept
		: ComparisonNode()
	{ }
	/// Deleted copy constructor.
	ComparisonNotEqualNode(const ComparisonNotEqualNode&) noexcept = delete;
	/// Deleted move constructor.
	ComparisonNotEqualNode(ComparisonNotEqualNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	ComparisonNotEqualNode&
	operator= (const ComparisonNotEqualNode&) noexcept = delete;
	/// Deleted move assignment operator.
	ComparisonNotEqualNode&
	operator= (ComparisonNotEqualNode&&) noexcept = delete;
	/// Default destructor.
	~ComparisonNotEqualNode() noexcept override = default;

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Comparison_Not_Equal;
	}

	[[nodiscard]] std::string_view
	get_operation_string() const noexcept override
	{
		return "!=";
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto comparison = std::make_unique<ComparisonNotEqualNode>();
		for (const auto& child : m_children) {
			comparison->push_node(child->clone(), false);
		}
		return comparison;
	}

	/* OTHERS */

	void print_tree_id(std::ostream& os) const override
	{
		os << "Not-equal comparison (" << get_node_type() << ")";
	}
};

} // namespace ast
} // namespace ale
