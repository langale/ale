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

#include <ale/ast/binary_nodes/while_loop_node.hpp>

// C++ includes
#include <optional>
#include <any>

// ale includes
#include <ale/detail/any_type.hpp>
#include <ale/detail/any_output.hpp>
#include <ale/detail/macros.hpp>
#include <ale/logger.hpp>

namespace ale {
namespace AST {
namespace nodes {

[[nodiscard]]
inline std::optional<bool> convert_to_bool(const std::any& a) noexcept {
	if (detail::is_type<bool>(a)) { return std::any_cast<bool>(a); }
	if (detail::is_type<int64_t>(a)) { return std::any_cast<int64_t>(a); }
	if (detail::is_type<uint64_t>(a)) { return std::any_cast<uint64_t>(a); }
	if (detail::is_type<double>(a)) { return detail::to_int64(std::any_cast<double>(a)); }
	return {};
}

std::optional<std::any> while_loop_node::evaluate() const noexcept {
	using detail::operator<<;

	if (m_left == nullptr) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Condition node of while loop is null.\n";
		return {};
	}

	bool stop = false;
	while (not stop) {

		const std::optional<std::any> cond = m_left->evaluate();
		if (not cond.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of while loop condition failed.\n";
			return {};
		}

		const std::optional<bool> cond_bool = convert_to_bool(*cond);
		if (not cond_bool.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Condition of while loop could not be converted into a Boolean value.\n";
			error() << "    Evaluation: " << *cond << '\n';
			return {};
		}

		stop = not *cond_bool;
		if (*cond_bool) {
			// yes, this may produce infinite loops
			if (m_right == nullptr) { continue; }

			const std::optional<std::any> r = m_right->evaluate();
			if (not r.has_value()) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Evaluation of while loop body.\n";
				return {};
			}
		}
	}

	return {{}};
}

/* OTHERS */

void while_loop_node::print_tree_id(stream& os) const noexcept {
	os << "while loop";
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
