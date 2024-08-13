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
namespace AST {
namespace nodes {

/// A logical node.
class logical_node : public n_ary_node {
public:
	/// Default constructor.
	logical_node() noexcept : n_ary_node() { }
	/// Default destructor.
	virtual ~logical_node() noexcept { }

	/* GETTERS */

	[[nodiscard]] std::optional<std::any> evaluate() const noexcept;

	/* OTHERS */

	void print_code(stream& os, const std::string& tab = "") const noexcept;

protected:

	/**
	 * @brief Computes a bool and a std::any and returns a bool as the result.
	 *
	 * This computation is a logical operation.
	 * @param left Left hand-side of the operation.
	 * @param right Right hand-side of the operation.
	 * @returns A bool if the operation was successful.
	 */
	[[nodiscard]]
	virtual std::optional<bool> compute
	(const bool left, const std::any& right)
	const noexcept = 0;
};

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
