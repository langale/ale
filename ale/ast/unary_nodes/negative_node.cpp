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

#include <ale/ast/unary_nodes/negative_node.hpp>

// C++ includes
#include <optional>
#include <any>

// ale includes
#include <ale/logger.hpp>

#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>

namespace ale {
namespace AST {

/* GETTERS */

std::optional<std::any> negative_node::evaluate() const noexcept {
	std::optional<std::any> rr = m_child->evaluate();
	if (not rr.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Node evaluation failed.\n";
		return {};
	}

	const std::any& r = *rr;
	if (detail::is_type<uint64_t>(r)) {
		const uint64_t ri = std::any_cast<uint64_t>(r);
		return -detail::to_int64(ri);
	}

	if (detail::is_type<int64_t>(r)) {
		const int64_t ri = std::any_cast<int64_t>(r);
		return -ri;
	}

	if (detail::is_type<double>(r)) {
		const double ri = std::any_cast<double>(r);
		return -ri;
	}

	UNHANDLED_ANY(error(), r);

	return {};
}

} // -- namespace AST
} // -- namespace ale
