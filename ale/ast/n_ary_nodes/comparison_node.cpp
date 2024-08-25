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

#include <ale/ast/n_ary_nodes/comparison_node.hpp>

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
#include <ale/detail/any_output.hpp>

#include <ale/ast/binary_nodes/variable_sequence_node.hpp>

namespace ale {
namespace ast {

using detail::operator<<;

std::optional<std::any> comparison_node::evaluate() const noexcept {
#if defined DEBUG
	assert(m_children.size() > 0);
#endif

	if (m_children[0]->get_node_type() == node_type::variable_sequence) {
		std::optional<std::any> res = node_eval(m_children[0]);
		if (not res.has_value()) {
			return {};
		}
#if defined DEBUG
		assert(detail::is_type<bool>(*res));
#endif

		const bool comparison_result = std::any_cast<bool>(*res);
		if (not comparison_result) {
			return false;
		}
	}

	std::optional<std::any> previous = last_value(m_children[0]);
	if (not previous.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Evaluation of node failed in '"
				<< get_operation_string()
				<< "' comparison node.\n";
		return {};
	}

	for (const std::unique_ptr<node>& v : m_children | std::views::drop(1)) {
		std::optional<std::any> current = first_value(v);
		if (not current.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of node failed in '"
					<< get_operation_string()
					<< "' comparison node.\n";
			return {};
		}

		{
		const std::optional<bool> comparison_result = compare(*previous, *current);
		if (not comparison_result.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    No pair was matched for '"
					<< get_operation_string()
					<< "' comparison.\n";
			error() << "    Left:  " << *previous << '\n';
			error() << "    Right: " << *current << '\n';
			return {};
		}
		if (not *comparison_result) {
			return false;
		}
		}

		if (v->get_node_type() == node_type::variable_sequence) {
			std::optional<std::any> res = node_eval(m_children[0]);
			if (not res.has_value()) {
				return {};
			}
#if defined DEBUG
			assert(detail::is_type<bool>(*res));
#endif

			const std::optional<bool> comparison_result = std::any_cast<bool>(*res);
			if (not comparison_result.has_value()) {
				error() << ERROR_LOCATION << '\n';
				error() << "    No pair was matched for '"
						<< get_operation_string()
						<< "' comparison.\n";
				error() << "    Left:  " << *previous << '\n';
				error() << "    Right: " << *current << '\n';
				return {};
			}
			if (not *comparison_result) {
				return false;
			}

			previous = last_value(v);
		}
		else {
			previous = std::move(current);
		}
	}

	return true;
}

std::optional<std::any> comparison_node::node_eval(const std::unique_ptr<node>& v)
const noexcept
{
	if (v->get_node_type() == node_type::variable_sequence) {
		const variable_sequence_node *vv = dynamic_cast<variable_sequence_node *>(v.get());
		variable_sequence_node_iterator iter(*vv);

		bool eval = true;
		bool first = true;

		std::optional<std::any> previous;
		while (eval and not iter.end()) {
			const std::vector<int64_t>& current_idx = iter.get_current_indices();
			const std::string var = vv->make_variable_name(current_idx);

			std::optional<std::any> current = vv->get_variable_value(var);
			if (not current.has_value()) {
				return {};
			}

			if (first) [[unlikely]] {
				previous = current;
				first = false;
			}
			else [[likely]] {
				std::optional<bool> res = compare(*previous, *current);
				if (not res.has_value()) {
					error() << ERROR_LOCATION << '\n';
					error() << "    No pair was matched for '"
							<< get_operation_string()
							<< "' comparison.\n";
					error() << "    Left:  " << *previous << '\n';
					error() << "    Right: " << *current << '\n';
					return {};
				}

				eval = *res;
				previous = std::move(current);
			}
			iter.next_indices();
		}

		return eval;
	}

	std::optional<std::any> value = v->evaluate();
	if (not value.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Evaluation of node failed in '"
				<< get_operation_string()
				<< "' comparison node.\n";
		return {};
	}
	return value;
}

std::optional<std::any> comparison_node::first_value(const std::unique_ptr<node>& v)
const noexcept
{
	if (v->get_node_type() == node_type::variable_sequence) {
		const variable_sequence_node * const vv =
			dynamic_cast<variable_sequence_node *>(v.get());

		variable_sequence_node_iterator iter(*vv);

		const std::vector<int64_t>& current_idx = iter.get_first_indices();
		const std::string var = vv->make_variable_name(current_idx);

		std::optional<std::any> value = vv->get_variable_value(var);
		if (not value.has_value()) {
			return {};
		}

		return value;
	}

	std::optional<std::any> value = v->evaluate();
	if (not value.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Evaluation of node failed in '"
				<< get_operation_string()
				<< "' comparison node.\n";
		return {};
	}
	return value;
}

std::optional<std::any> comparison_node::last_value(const std::unique_ptr<node>& v)
const noexcept
{
	if (v->get_node_type() == node_type::variable_sequence) {
		const variable_sequence_node * const vv =
			dynamic_cast<variable_sequence_node *>(v.get());

		variable_sequence_node_iterator iter(*vv);

		const std::vector<int64_t>& current_idx = iter.get_last_indices();
		const std::string var = vv->make_variable_name(current_idx);

		std::optional<std::any> value = vv->get_variable_value(var);
		if (not value.has_value()) {
			return {};
		}

		return value;
	}

	std::optional<std::any> value = v->evaluate();
	if (not value.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Evaluation of node failed in '"
				<< get_operation_string()
				<< "' comparison node.\n";
		return {};
	}
	return value;
}

} // -- namespace ast
} // -- namespace ale
