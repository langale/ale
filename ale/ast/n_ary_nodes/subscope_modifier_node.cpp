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

// ale includes
#include <ale/ast/n_ary_nodes/subscope_modifier_node.hpp>
#include <ale/detail/any_output.hpp>
#include <ale/logger.hpp>

namespace ale {
namespace AST {
namespace nodes {

/* GETTERS */

std::optional<std::any> subscope_modifier_node::evaluate() const noexcept {
	using detail::operator<<;

	m_memory->get_current_scope().push_subscope();
	for (const std::unique_ptr<node>& v : m_children) {
		const std::optional<std::any> r = v->evaluate();
		if (not r.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of node failed.\n";
			return {};
		}
		const std::any& value = *r;
		if (value.has_value()) {
			output() << value << '\n';
		}
	}
	m_memory->get_current_scope().pop_subscope();
	return {{}};
}

} // -- nodes
} // -- AST
} // -- namespace
