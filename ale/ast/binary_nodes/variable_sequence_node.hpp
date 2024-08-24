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
#include <optional>
#include <memory>
#include <string>
#include <vector>
#include <any>

// ale includes
#include <ale/ast/binary_node.hpp>
#include <ale/memory/memory.hpp>

namespace ale {
namespace ast {

/**
 * @brief Variable sequence node.
 *
 * This node represents the declaration of a series variable. The left child is
 * the first subscripted variable, and the right child is the last subscripted
 * variable in the range that the user wishes to refer to.
 */
class variable_sequence_node : public binary_node {
public:
	/// Constructor.
	variable_sequence_node() noexcept : binary_node() { }
	/// Default destructor.
	virtual ~variable_sequence_node() noexcept = default;

	/* MODIFIERS */

	void link_memory(const std::shared_ptr<memory::memory>& mem) noexcept {
		m_memory = mem;
	}

	/* GETTERS */

	/**
	 * @brief Checks that the range of variables determined by the children is Ok.
	 * @returns True if the variables are the same; false otherwise.
	 */
	[[nodiscard]] bool check_range_is_Ok() const noexcept;

	/**
	 * @brief Make the name of the variable used in the sequence.
	 * @param indices The list of indices to use.
	 * @returns The name of the variable that corresponds to the indices passed
	 * as parameter.
	 */
	[[nodiscard]]
	std::string make_variable_name(const std::vector<uint64_t>& indices)
	const noexcept;

	[[nodiscard]] node_type get_node_type() const noexcept {
		return node_type::variable_sequence;
	}

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept;

	/**
	 * @brief Returns the value of the variable @e var.
	 * @param var Name of the variable to get.
	 * @returns An empty optional value if the variable is not declared.
	 */
	[[nodiscard]] std::optional<std::any> get_variable_value(const std::string& var) const noexcept;

	/* OTHERS */

	void print_tree_id(stream& os) const noexcept {
		os << "Variable sequence (...)";
	}

protected:
	/// Pointer to the memory of the program this node is associated to.
	std::shared_ptr<memory::memory> m_memory;
};

/**
 * @brief Iterator over a sequence of variables.
 *
 * Iterates over a sequence of variables encoded in a @ref ale::ast::variable_sequence_node.
 */
class variable_sequence_node_iterator {
public:
	/// Constructor
	variable_sequence_node_iterator(const variable_sequence_node& node) noexcept;

	/// Default destructor.
	~variable_sequence_node_iterator() noexcept = default;

	/* GETTERS */

	/// Returns the size of the variable sequence.
	[[nodiscard]] std::size_t size() const noexcept;

	/// Did we reach the end of the iteration?
	[[nodiscard]] bool end() const noexcept {
		return m_reached_end;
	}

	/// Returns the indices of the first variable.
	[[nodiscard]] const std::vector<uint64_t>& get_first_indices() const noexcept {
		return m_first_indices;
	}
	/// Returns the indices of the last variable.
	[[nodiscard]] const std::vector<uint64_t>& get_last_indices() const noexcept {
		return m_last_indices;
	}

	/// Returns the indices of the current variable.
	[[nodiscard]] const std::vector<uint64_t>& get_current_indices() const noexcept {
		return m_current_indices;
	}

	/// Computes the indices of the next variable.
	void next_indices() noexcept;

private:
	/// Constant reference to the node iterated on.
	const variable_sequence_node& m_node;

	/// Did the iteration reach the end?
	bool m_reached_end;
	/// The original of the variable sequence in @ref m_node.
	std::vector<uint64_t> m_first_indices;
	/// Current indices within the variable sequence in @ref m_node.
	std::vector<uint64_t> m_current_indices;
	/// End indices of the variable in @ref m_node.
	std::vector<uint64_t> m_last_indices;
};

} // -- namespace ast
} // -- namespace ale
