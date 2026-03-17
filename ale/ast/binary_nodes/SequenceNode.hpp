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

#include <optional>
#include <ostream>

#include <ale/ast/BinaryNode.hpp>
#include <ale/ast/utils/node_type_enum.hpp>

namespace ale {
namespace ast {

/**
 * @brief Sequence node.
 *
 * This node represents a series of variables operated via an operator.
 *
 * The children of this node can either be both a subscripted variable, or both
 * a @ref SequenceNode. In either case, the order of the parse should make
 * the left child be the first entity parsed, and the right child be the second
 * entity parsed.
 */
class SequenceNode : public BinaryNode {
public:

	/// Constructor.
	SequenceNode() noexcept
		: BinaryNode()
	{ }
	/// Deleted copy constructor.
	SequenceNode(const SequenceNode&) noexcept = delete;
	/// Deleted move constructor.
	SequenceNode(SequenceNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	SequenceNode& operator= (const SequenceNode&) noexcept = delete;
	/// Deleted move assignment operator.
	SequenceNode& operator= (SequenceNode&&) noexcept = delete;
	/// Default destructor.
	~SequenceNode() noexcept override = default;

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Sequence;
	}

	[[nodiscard]] std::optional<node_type_e> get_operator_type() const noexcept
	{
		return m_operator;
	}

	/* SETTERS */

	void set_operator_type(const node_type_e op) noexcept
	{
		m_operator = op;
	}
	void unset_operator() noexcept
	{
		m_operator = {};
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto seq = std::make_unique<SequenceNode>();
		seq->set_left_child(get_left_child()->clone());
		seq->set_right_child(get_right_child()->clone());
		seq->m_operator = m_operator;
		return seq;
	}

	/* OTHERS */

	void print_tree_id(std::ostream& os) const override
	{
		os << "Sequence. Operator: '";
		if (m_operator) {
			os << *m_operator;
		}
		else {
			os << "{}";
		}
		os << "'";
	}

private:

	std::optional<node_type_e> m_operator;
};

} // namespace ast
} // namespace ale
