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

#include <ale/ast/zero_ary_nodes/variable_node.hpp>

// C++ includes
#if defined DEBUG
#include <cassert>
#endif
#include <optional>
#include <any>

// ale includes
#include <ale/logger.hpp>

#include <ale/detail/any_type.hpp>

namespace ale {
namespace ast {

void variable_node::set_name(std::string&& v) noexcept {
	m_name = std::move(v);
	if (m_name.size() == 0) {
		error() << WARNING_LOCATION << '\n';
		error() << "    Empty variable assigned to variable node.\n";
	}
}

void variable_node::set_name(const std::string& v) noexcept {
	m_name = v;
	if (m_name.size() == 0) {
		error() << WARNING_LOCATION << '\n';
		error() << "    Empty variable assigned to variable node.\n";
	}
}

std::optional<std::any> variable_node::evaluate() const noexcept {
	if (not m_memory) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Node not associated to any ale::memory.\n";
		return {};
	}

	if (not m_memory->variable_exists(get_name())) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Variable '" << get_name() << "' undefined in the current scope.\n";
		return {};
	}

	std::optional<memory::variable_value> res = m_memory->get_variable(get_name());
#if defined DEBUG
	assert(res.has_value());
#endif

	if (detail::is_type<void>(res->value)) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Variable '" << get_name() << "' has no value in the current scope.\n";
		return {};
	}

	return std::move(res->value);
}

} // -- AST
} // -- namespace
