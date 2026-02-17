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
namespace variable_sequence_node {

enum class correctness_check_result_e : std::uint8_t {
	Ok,
	Left_Child_Is_Not_Subscripted_Variable,
	Right_Child_Is_Not_Subscripted_Variable,
	Children_Mismatch,
	Different_Variable_Names
};

[[nodiscard]] constexpr std::string_view
range_correctness_to_string(const correctness_check_result_e e) noexcept
{
	switch (e) {
	case correctness_check_result_e::Ok: return "Ok";
	case correctness_check_result_e::Left_Child_Is_Not_Subscripted_Variable:
		return "Left Child Is Not Subscripted Variable";
	case correctness_check_result_e::Right_Child_Is_Not_Subscripted_Variable:
		return "Right Child Is Not Subscripted Variable";
	case correctness_check_result_e::Children_Mismatch:
		return "There is a mismatch between the children";
	case correctness_check_result_e::Different_Variable_Names:
		return "Different Variable Names";
	default: return "?";
	}
}

} // namespace variable_sequence_node

/**
 * @brief Variable sequence node.
 *
 * This node represents the declaration of a series variable.
 *
 * The children of this node can either be both a subcripted variable, or both
 * a @ref VariableSequenceNode. In either case, the order of the pasrse should make
 * the left child be the first entity parsed, and the right child be the second
 * entity parsed.
 */
class VariableSequenceNode : public BinaryNode {
public:

	/// Constructor.
	VariableSequenceNode() noexcept
		: BinaryNode()
	{ }
	/// Deleted copy constructor.
	VariableSequenceNode(const VariableSequenceNode&) noexcept = delete;
	/// Deleted move constructor.
	VariableSequenceNode(VariableSequenceNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	VariableSequenceNode&
	operator= (const VariableSequenceNode&) noexcept = delete;
	/// Deleted move assignment operator.
	VariableSequenceNode& operator= (VariableSequenceNode&&) noexcept = delete;
	/// Default destructor.
	~VariableSequenceNode() noexcept override = default;

	/* GETTERS */

	/**
	 * @brief Checks that the range of variables determined by the children is Ok.
	 * @returns True if the variables are the same; false otherwise.
	 */
	[[nodiscard]] variable_sequence_node::correctness_check_result_e
	check_correctness() const noexcept;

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
		return node_type_e::Variable_Sequence;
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
class VariableSequenceNodeIterator {
public:

	/// Constructor
	VariableSequenceNodeIterator(
		std::vector<int64_t>&& first_indices,
		std::vector<int64_t>&& last_indices
	) noexcept;

	/// Default destructor.
	~VariableSequenceNodeIterator() noexcept = default;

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

template <>
struct std::formatter<
	ale::ast::variable_sequence_node::correctness_check_result_e>
	: std::formatter<std::string> {
	auto format(
		const ale::ast::variable_sequence_node::correctness_check_result_e t,
		std::format_context& ctx
	) const
	{
		return std::format_to(
			ctx.out(),
			"{}",
			ale::ast::variable_sequence_node::range_correctness_to_string(t)
		);
	}
};

template <typename stream_t>
stream_t& operator<< (
	stream_t& os,
	const ale::ast::variable_sequence_node::correctness_check_result_e t
)
{
	os << ale::ast::variable_sequence_node::range_correctness_to_string(t);
	return os;
}
