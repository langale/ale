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
#include <variant>
#include <memory>

// ale includes
#include <ale/ast/node.hpp>

namespace ale {
namespace parser {

struct result {

	std::unique_ptr<ast::node> node;
	/// Next token in the sequence.
	size_t next;
	/// Was the grammar rule actually matched?
	bool match;
	/// Was there an error when trying yo match?
	bool error;
	/// Is the result contained within a parenthesized expression?
	bool is_parenthesized;

	/// Make a result that does not contain an error
	[[nodiscard]] static result make_null(
		const size_t i = 0,
		const bool m = false,
		const bool e = false,
		const bool p = false
	) noexcept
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
	[[nodiscard]] static result
	make_match_error(const size_t i = 0, const bool p = false) noexcept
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

} // namespace parser
} // namespace ale
