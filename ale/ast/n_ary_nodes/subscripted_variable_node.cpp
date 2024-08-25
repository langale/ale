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

#include <ale/ast/n_ary_nodes/subscripted_variable_node.hpp>

// C++ includes
#if defined DEBUG
#include <cassert>
#endif
#include <optional>
#include <any>

// ale includes
#include <ale/logger.hpp>

#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>
#include <ale/detail/any_output.hpp>

namespace ale {
namespace ast {

/* GETTERS */

std::optional<std::any> subscripted_variable_node::evaluate() const noexcept {
	const std::string full_variable_name = make_full_variable_name();
	if (not m_memory->variable_exists(full_variable_name)) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Variable '" << full_variable_name << "' does not exist in this scope.\n";
		return {};
	}
	std::optional<memory::variable_value> res = m_memory->get_variable(full_variable_name);
#if defined DEBUG
	assert(res.has_value());
#endif

	if (detail::is_type<void>(res->value)) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Variable '" << full_variable_name << "' has no value in the current scope.\n";
		return {};
	}

	return std::move(res->value);
}

std::string subscripted_variable_node::make_full_variable_name() const noexcept {
	using detail::operator<<;

	std::string full_variable_name = get_variable_name();
	for (const std::unique_ptr<node>& c : m_children) {
		const std::optional<std::any> res = c->evaluate();
		if (not res.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of subscript node failed.\n";
			return {};
		}
		const std::any& r = *res;

		const bool is_uint64 = detail::is_type<uint64_t>(r);
		const bool is_int64 = detail::is_type<int64_t>(r);
		if (not is_uint64 and not is_int64) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of subscript is not an unsigned integer value.\n";
			error() << "    Result: '" << r << "'.\n";
			return {};
		}

		if (is_uint64) {
			const uint64_t j = std::any_cast<uint64_t>(r);
			full_variable_name += "_" + std::to_string(j);
		}
		else {
			const int64_t j = std::any_cast<int64_t>(r);
			full_variable_name += "_" + std::to_string(j);
		}
	}
	return full_variable_name;
}

std::vector<int64_t> subscripted_variable_node::get_index_sequence() const noexcept {
	using detail::operator<<;

	std::vector<int64_t> indices(m_children.size());
	std::size_t i = 0;
	for (const std::unique_ptr<node>& c : m_children) {
		const std::optional<std::any> res = c->evaluate();
		if (not res.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of subscript node failed.\n";
			return {};
		}

		const std::any& r = *res;
		const bool is_uint64 = detail::is_type<uint64_t>(r);
		const bool is_int64 = detail::is_type<int64_t>(r);
		if (not is_uint64 and not is_int64) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of subscript is not an unsigned integer value.\n";
			error() << "    Result: '" << r << "'.\n";
			return {};
		}

		if (is_uint64) {
			const uint64_t j = std::any_cast<uint64_t>(r);
			indices[i++] = detail::to_int64(j);
		}
		else {
			const int64_t j = std::any_cast<int64_t>(r);
			indices[i++] = j;
		}
	}
	return indices;
}

} // -- namespace ast
} // -- namespace ale
