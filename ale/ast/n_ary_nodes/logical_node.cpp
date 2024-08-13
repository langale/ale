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

#include <ale/ast/n_ary_nodes/logical_node.hpp>

// C++ includes
#if defined DEBUG
#include <cassert>
#endif
#include <optional>
#include <ranges>

// ale includes
#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>

#include <ale/logger.hpp>

namespace ale {
namespace AST {
namespace nodes {

std::optional<std::any> logical_node::evaluate() const noexcept {
#if defined DEBUG
	assert(m_children.size() >= 2);
#endif

	const auto node_eval =
		[&](const std::unique_ptr<node>& v) -> std::optional<std::any>
	{
		const std::optional<std::any> res = v->evaluate();
		if (not res.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of node failed in logical node "
					<< get_operation_string()
					<< ".\n";
			return {};
		}
		return res;
	};

	const std::optional<std::any> rc = node_eval(m_children[0]);
	if (not rc.has_value()) { return {}; }

	const std::any& rr = *rc;
	if (not detail::is_type<bool>(rr)) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Left-hand side of logical expression is not a Boolean value.\n";
		return {};
	}

	bool r = std::any_cast<bool>(rr);
	for (const std::unique_ptr<node>& v : m_children | std::views::drop(1)) {
		if (not r) { break; }

		const std::optional<std::any> rv = node_eval(v);
		if (not rv.has_value()) { return {}; }

		const std::optional<bool> res_comp = compute(r, *rv);
		if (not res_comp.has_value()) { return {}; }
		r = *res_comp;
	}
	return r;
}

/* OTHERS */

void logical_node::print_code(stream& os, const std::string& tab)
const noexcept
{
	auto output_node = [&](const std::unique_ptr<node>& v) {
		if (not v->is_terminal_node()) {
			os << '(';
			v->print_code(os);
			os << ')';
		}
		else {
			v->print_code(os);
		}
	};

	output() << tab;
	for (const std::unique_ptr<node>& v: m_children | std::views::take(1)) {
		output_node(v);
	}
	for (const std::unique_ptr<node>& v: m_children | std::views::drop(1)) {
		output() << ' ' << get_operation_string() << ' ';
		output_node(v);
	}
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
