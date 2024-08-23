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
#include <any>

// ale includes
#include <ale/logger.hpp>

#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>

#include <ale/ast/binary_nodes/variable_sequence_node.hpp>

namespace ale {
namespace ast {

std::optional<std::any> logical_node::evaluate() const noexcept {
	const std::optional<bool> rc = node_eval(m_children[0]);
	if (not rc.has_value()) { return {}; }

	const bool when_to_break = break_when();

	bool r = *rc;
	for (const std::unique_ptr<node>& v : m_children | std::views::drop(1)) {
		if (r == when_to_break) { break; }

		const std::optional<bool> rv = node_eval(v);
		if (not rv.has_value()) { return {}; }

		r = compute(r, *rv);
	}
	return r;
}

std::optional<bool> logical_node::node_eval(const std::unique_ptr<node>& v)
const noexcept
{
	if (v->get_node_type() == node_type::variable_sequence) {
#if defined DEBUG
		assert(m_memory != nullptr);
#endif

		const bool when_to_break = break_when();
		const variable_sequence_node *vv = dynamic_cast<variable_sequence_node *>(v.get());
		variable_sequence_node_iterator iter(*vv);

		bool eval = not when_to_break;
		bool first = true;

		while ((eval != when_to_break) and not iter.end()) {
			const std::vector<uint64_t>& current = iter.get_current_indices();
			const std::string var = vv->make_variable_name(current);

			if (not m_memory->variable_exists(var)) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Trying to use an undeclared variable '"
						<< var
						<< "'.\n";
				return {};
			}

			const std::optional<memory::variable_value> variable_value = m_memory->get_variable(var);
			if (not variable_value.has_value()) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Variable '" << var << "' exists but it has no value.\n";
				return {};
			}

			const std::any& value = variable_value->value;
			if (not detail::is_type<bool>(value)) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Variable '" << var << "' is not a Boolean value.\n";
				return {};
			}

			const bool val = std::any_cast<bool>(value);
			if (first) {
				eval = val;
				first = false;
			}
			else {
				eval = compute(eval, val);
			}

			iter.next_indices();
		}
		return {eval};
	}

	const std::optional<std::any> res = v->evaluate();
	if (not res.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Evaluation of node failed in logical node '"
				<< get_operation_string()
				<< "'.\n";
		return {};
	}
	const std::any& r = *res;
	if (not detail::is_type<bool>(r)) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Evaluation of node is not a Boolean value.\n";
		return {};
	}
	return { std::any_cast<bool>(r) };
}

} // -- namespace ast
} // -- namespace ale
