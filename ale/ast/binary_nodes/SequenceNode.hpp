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
#include <string>
#include <vector>
#include <format>

#include <ale/ast/BinaryNode.hpp>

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
	SequenceNode&
	operator= (const SequenceNode&) noexcept = delete;
	/// Deleted move assignment operator.
	SequenceNode& operator= (SequenceNode&&) noexcept = delete;
	/// Default destructor.
	~SequenceNode() noexcept override = default;

	/* GETTERS */

	/**
	 * @brief Make the name of the variable used in the sequence.
	 * @param indices The list of indices to use.
	 * @returns The name of the variable that corresponds to the indices passed
	 * as parameter.
	 */
	[[nodiscard]] std::string
	make_variable_name(const std::vector<int64_t>& indices) const noexcept;

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Sequence;
	}

	[[nodiscard]] const std::unique_ptr<Node>& get_operator() const noexcept
	{
		return m_operator;
	}

	/* SETTERS */

	void set_operator(std::unique_ptr<Node> op) noexcept
	{
		m_operator = std::move(op);
	}

	/* OTHERS */

	void print_tree_id(std::ostream& os) const override
	{
		os << "Variable sequence (" << get_node_type() << ")";
	}

private:

	std::unique_ptr<Node> m_operator;
};

/**
 * @brief Iterator over a sequence of variables.
 *
 * Iterates over a sequence of variables encoded in a @ref ale::ast::variable_sequence_node.
 *
 * TODO: try to replace with C++23 std::generator
 */
class SequenceNodeIterator {
public:

	SequenceNodeIterator() = delete;
	SequenceNodeIterator(const SequenceNodeIterator&) = default;
	SequenceNodeIterator(SequenceNodeIterator&&) noexcept = default;
	SequenceNodeIterator& operator= (const SequenceNodeIterator&) = default;
	SequenceNodeIterator& operator= (SequenceNodeIterator&&) noexcept = default;

	/// Constructor
	SequenceNodeIterator(
		std::vector<int64_t>&& first_indices,
		std::vector<int64_t>&& last_indices
	) noexcept;

	/// Default destructor.
	~SequenceNodeIterator() noexcept = default;

	/* GETTERS */

	/// Returns the size of the variable sequence.
	[[nodiscard]] size_t size() const noexcept;

	/// Did we reach the end of the iteration?
	[[nodiscard]] bool end() const noexcept
	{
		return m_reached_end;
	}

	/// Returns the indices of the first variable.
	[[nodiscard]] const std::vector<int64_t>& get_first_indices() const noexcept
	{
		return m_first_indices;
	}
	/// Returns the indices of the last variable.
	[[nodiscard]] const std::vector<int64_t>& get_last_indices() const noexcept
	{
		return m_last_indices;
	}

	/// Returns the indices of the current variable.
	[[nodiscard]] const std::vector<int64_t>&
	get_current_indices() const noexcept
	{
		return m_current_indices;
	}

	/// Computes the indices of the next variable.
	void next_indices() noexcept;

private:

	/// Did the iteration reach the end?
	bool m_reached_end;
	/// The original of the variable sequence in @ref m_node.
	std::vector<int64_t> m_first_indices;
	/// Current indices within the variable sequence in @ref m_node.
	std::vector<int64_t> m_current_indices;
	/// End indices of the variable in @ref m_node.
	std::vector<int64_t> m_last_indices;
};

} // namespace ast
} // namespace ale
