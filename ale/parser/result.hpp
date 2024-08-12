/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *      https://github.com/LAL-project/linear-arrangement-library.git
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
 *     https://github.com/lluisalemanypuig/alelang
 *
 ********************************************************************/

#pragma once

// C++ includes
#include <memory>

// ale includes
#include <ale/ast/node.hpp>

namespace ale {
namespace parser {

/// Result of matching a certain rule in the grammar.
struct result {
	/// The node that was constructed while trying to match the grammar rule.
	std::unique_ptr<AST::nodes::node> node;
	/// Next token in the sequence.
	std::size_t next;
	/// Was the grammar rule actually matched?
	bool match;
	/// Is the result contained within a parenthesized expression?
	bool is_parenthesized;

	/**
	 * @brief Is this result an error?
	 *
	 * A result is an error if the node that it contains is nullptr but the
	 * arithmetic expression was matched nonetheless.
	 * @returns Whether or not this result is an error.
	 */
	[[nodiscard]] bool is_error() const noexcept {
		return node and match;
	}

	/// Simply a null, unmatched or error result
	[[nodiscard]] static result null(std::size_t i = 0, bool m = false) noexcept {
		return {.node = nullptr, .next = i, .match = m, .is_parenthesized = false};
	}
};

} // -- namespace parser
} // -- namespace ale
