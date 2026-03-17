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
 * @brief Greater than comparison node.
 *
 * This is the usual equal comparison '>'. Every comparison returns a Boolean
 * value (true/false).
 *
 * This node implements the comparison of multiple elements at once. The equality
 *
 * \f$n_1 > n_2 > n_3 > \dots > n_k\f$,
 *
 * where each \f$n_i\f$ is a node, is a comparison that is evaluated in consecutive
 * elements \f$n_i > n_{i+1}\f$ for all \f$1 \le i \le k-1\f$.
 *
 * Notice, however, that
 *
 * \f$n_1 > n_2 > n_3 > \dots > n_k \neq (n_1 > n_2) > n_3 > \dots > n_k\f$,
 *
 * where \f$(n_1 > n_2)\f$ in the RHS is evaluated as a true/false value which
 * will make the comparison in the RHS be evaluated as
 *
 * \f$ Boolean > n_3 > \dots > n_k\f$.
 */
class ComparisonGreaterThanNode : public ComparisonNode {
public:

	/// Constructor.
	ComparisonGreaterThanNode() noexcept
		: ComparisonNode()
	{ }
	/// Deleted copy constructor.
	ComparisonGreaterThanNode(const ComparisonGreaterThanNode&) noexcept =
		delete;
	/// Deleted move constructor.
	ComparisonGreaterThanNode(ComparisonGreaterThanNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	ComparisonGreaterThanNode&
	operator= (const ComparisonGreaterThanNode&) noexcept = delete;
	/// Deleted move assignment operator.
	ComparisonGreaterThanNode&
	operator= (ComparisonGreaterThanNode&&) noexcept = delete;
	/// Default destructor.
	~ComparisonGreaterThanNode() noexcept override = default;

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Comparison_Greater_Than;
	}

	[[nodiscard]] std::string_view
	get_operation_string() const noexcept override
	{
		return ">";
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto comparison = std::make_unique<ComparisonGreaterThanNode>();
		for (const auto& child : m_children) {
			comparison->push_node(child->clone(), false);
		}
		return comparison;
	}

	/* OTHERS */

	void print_tree_id(std::ostream& os) const override
	{
		os << "Greater than comparison (" << get_node_type() << ")";
	}
};

} // namespace ast
} // namespace ale
