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

#include <ale/ast/n_ary_nodes/LogicalNode.hpp>

namespace ale {
namespace ast {

/**
 * @brief Logical and node.
 *
 * This is the usual logical conjunction operation 'and'.
 *
 * This is a specialized class for binary nodes \f$+\f$ the application of which
 * can be simplified from a (nested) binary tree of arbitrary depth to an n-ary
 * tree of height 2. That is, the expression
 *
 * \f$(((n_1 and n_2) and n_3) + \dots) and n_k = n_1 and n_2 and n_3 and \dots and n_k\f$
 *
 * can be reduced to
 *
 * \f$and (n_1, n_2, n_3, \dots, n_k)\f$
 *
 * where each \f$n_i\f$ is a node.
 */
class LogicalAndNode : public LogicalNode {
public:

	/// Constructor.
	LogicalAndNode() noexcept
		: LogicalNode()
	{ }
	/// Deleted copy constructor.
	LogicalAndNode(const LogicalAndNode&) noexcept = delete;
	/// Deleted move constructor.
	LogicalAndNode(LogicalAndNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	LogicalAndNode& operator= (const LogicalAndNode&) noexcept = delete;
	/// Deleted move assignment operator.
	LogicalAndNode& operator= (LogicalAndNode&&) noexcept = delete;
	/// Default destructor.
	~LogicalAndNode() noexcept override = default;

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Logical_And;
	}

	[[nodiscard]] std::string_view
	get_operation_string() const noexcept override
	{
		return "and";
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto comparison = std::make_unique<LogicalAndNode>();
		for (const auto& child : m_children) {
			comparison->push_node(child->clone(), false);
		}
		return comparison;
	}

	/* OTHERS */

	void print_tree_id(std::ostream& os) const override
	{
		os << "And (" << get_node_type() << ")";
	}
};

} // namespace ast
} // namespace ale
