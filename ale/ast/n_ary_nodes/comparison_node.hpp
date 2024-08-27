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

// ale includes
#include <ale/ast/n_ary_node.hpp>

namespace ale {
namespace ast {

/// A comparison node.
class comparison_node : public n_ary_node {
public:
	/// Constructor.
	comparison_node() noexcept : n_ary_node() { }
	/// Default destructor.
	virtual ~comparison_node() noexcept = default;

	/* GETTERS */

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept;

	[[nodiscard]]
	virtual std::string_view get_operation_string() const noexcept = 0;

protected:
	/**
	 * @brief Compares two std::any and returns a bool if they could be compared.
	 * @param left Left hand-side of the comparison.
	 * @param right Right hand-side of the comparison.
	 * @returns True or false if the comparison succeeded.
	 */
	[[nodiscard]]
	virtual std::optional<bool> compare
	(const std::any& left, const std::any& right)
	const noexcept = 0;

	/**
	 * @brief Returns the first_value value of node @e v.
	 * @param v Input node.
	 * @returns The value of @e v, or the first_value value in the sequence @e v.
	 */
	std::optional<bool> node_eval_sequence(const std::unique_ptr<node>& v) const noexcept;

	/**
	 * @brief Returns the first_value value of node @e v.
	 * @param v Input node.
	 * @returns The value of @e v, or the first_value value in the sequence @e v.
	 */
	std::optional<std::any> first_value(const std::unique_ptr<node>& v) const noexcept;

	/**
	 * @brief Returns the last_value value of node @e v.
	 * @param v Input node.
	 * @returns The value of @e v, or the last_value value in the sequence @e v.
	 */
	std::optional<std::any> last_value(const std::unique_ptr<node>& v) const noexcept;
};

} // -- namespace ast
} // -- namespace ale
