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

#include <ale/ast/unary_nodes/negation_node.hpp>

// ale includes
#include <ale/ast/node.hpp>
#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>

#include <ale/logger.hpp>

namespace ale {
namespace AST {
namespace nodes {

/* GETTERS */

std::optional<std::any> negation_node::evaluate() const noexcept {
	std::optional<std::any> rr = m_child->evaluate();
	if (not rr.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Node evaluation failed.\n";
		return {};
	}

	const std::any& r = *rr;
	if (detail::is_type<bool>(r)) {
		return not std::any_cast<bool>(r);
	}

	if (detail::is_type<uint64_t>(r)) {
		return not std::any_cast<uint64_t>(r);
	}

	if (detail::is_type<int64_t>(r)) {
		return not std::any_cast<int64_t>(r);
	}

	if (detail::is_type<double>(r)) {
		return not static_cast<int64_t>(std::any_cast<double>(r));
	}

	UNHANDLED_ANY(error(), r);

	return {};
}

/* OTHERS */

void negation_node::print_code(stream& os, const std::string& tab) const noexcept
{
	os << tab << '-';
	if (m_child->is_terminal_node()) {
		m_child->print_code(os);
	}
	else {
		os << '(';
		m_child->print_code(os);
		os << ')';
	}
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
