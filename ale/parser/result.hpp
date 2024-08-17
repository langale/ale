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
	/// Was there an error when trying yo match?
	bool error;
	/// Is the result contained within a parenthesized expression?
	bool is_parenthesized;

	/// make a result that does not contain an error
	[[nodiscard]]
	static result make_null(
		std::size_t i = 0,
		bool m = false,
		bool e = false,
		bool p = false
	)
	noexcept
	{
		return {
			.node = nullptr,
			.next = i,
			.match = m,
			.error = e,
			.is_parenthesized = p
		};
	}

	/// make a result that does not contain an error
	[[nodiscard]]
	static result make_match_error(std::size_t i = 0, bool p = false) noexcept
	{
		return {
			.node = nullptr,
			.next = i,
			.match = true,
			.error = true,
			.is_parenthesized = p
		};
	}
};

} // -- namespace parser
} // -- namespace ale
