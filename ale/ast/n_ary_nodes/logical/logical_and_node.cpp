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

#include <ale/ast/n_ary_nodes/logical/logical_and_node.hpp>

// C++ includes
#include <optional>
#include <any>

// ale includes
#include <ale/logger.hpp>

#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>

namespace ale {
namespace AST {

/* PROTECTED */

std::optional<bool> logical_and_node::compute
(const bool a, const std::any& b)
const noexcept
{
	if (not detail::is_type<bool>(b)) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Right-hand side of 'and' expression is not a Boolean value.\n";
		return {};
	}

	return a and std::any_cast<bool>(b);
}

} // -- namespace AST
} // -- namespace ale
