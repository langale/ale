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
#include <string_view>
#include <optional>
#include <memory>
#include <any>

// ale includes
#include <ale/ast/n_ary_node.hpp>
#include <ale/memory/memory.hpp>

namespace ale {
namespace ast {

/// A logical node.
class logical_node : public n_ary_node {
public:
	/// Constructor.
	logical_node() noexcept : n_ary_node() { }
	/// Default destructor.
	virtual ~logical_node() noexcept = default;

	/* MODIFIERS */

	void link_memory(const std::shared_ptr<memory::memory>& mem) noexcept {
		m_memory = mem;
	}

	/* GETTERS */

	/**
	 * @brief Break the evaluation when a certain value is found.
	 * @returns True or False, as the value that determines when to stop evaluating.
	 */
	[[nodiscard]] virtual bool break_when() const noexcept = 0;

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept;

	[[nodiscard]]
	virtual std::string_view get_operation_string() const noexcept = 0;

protected:
	/**
	 * @brief Computes two Boolean values.
	 *
	 * This computation is a logical operation.
	 * @param left Left hand-side of the operation.
	 * @param right Right hand-side of the operation.
	 * @returns A bool if the operation was successful.
	 */
	[[nodiscard]]
	virtual bool compute(const bool left, const bool right) const noexcept = 0;

	/// Evaluation of a node @e v.
	std::optional<bool> node_eval(const std::unique_ptr<node>& v) const noexcept;

protected:
	/// Pointer to the memory of the program this node is associated to.
	std::shared_ptr<memory::memory> m_memory;
};

} // -- namespace ast
} // -- namespace ale
