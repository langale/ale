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

#include <ale/ast/n_ary_nodes/arithmetic_subtraction_node.hpp>

// C++ includes
#if defined DEBUG
#include <cassert>
#endif
#include <ranges>

// ale includes
#include <ale/detail/macros.hpp>
#include <ale/detail/any_output.hpp>

#include <ale/logger.hpp>

namespace ale {
namespace AST {
namespace nodes {

std::optional<std::any> compute_subtraction(const std::any& a, const std::any& b)
noexcept
{
	if (detail::is_type<uint64_t>(a)) {
		const uint64_t ai = std::any_cast<uint64_t>(a);

		if (detail::is_type<uint64_t>(b)) {
			const uint64_t bi = std::any_cast<uint64_t>(b);
			if (ai < bi) {
				return detail::to_int64(ai) - detail::to_int64(bi);
			}
			else {
				return ai - bi;
			}
		}

		if (detail::is_type<int64_t>(b)) {
			const int64_t bi = std::any_cast<int64_t>(b);
			const int64_t r = detail::to_int64(ai) - bi;
			if (r >= 0) { return static_cast<uint64_t>(r); }
			return r;
		}

		if (detail::is_type<double>(b)) {
			const double bd = std::any_cast<double>(b);
			return detail::to_double(ai) - bd;
		}

		UNHANDLED_ANY(error(), b);
	}

	if (detail::is_type<int64_t>(a)) {
		const int64_t ai = std::any_cast<int64_t>(a);

		if (detail::is_type<uint64_t>(b)) {
			const uint64_t bi = std::any_cast<uint64_t>(b);
			const int64_t r = ai - detail::to_int64(bi);
			if (r >= 0) { return static_cast<uint64_t>(r); }
			return r;
		}

		if (detail::is_type<int64_t>(b)) {
			const int64_t bi = std::any_cast<int64_t>(b);
			const int64_t r = ai - bi;
			if (r >= 0) { return static_cast<uint64_t>(r); }
			return r;
		}

		if (detail::is_type<double>(b)) {
			return detail::to_double(ai) - std::any_cast<double>(b);
		}

		UNHANDLED_ANY(error(), b);
	}

	if (detail::is_type<double>(a)) {
		const double ai = std::any_cast<double>(a);

		if (detail::is_type<uint64_t>(b)) {
			const uint64_t bi = std::any_cast<uint64_t>(b);
			return ai - detail::to_double(bi);
		}

		if (detail::is_type<int64_t>(b)) {
			const int64_t bi = std::any_cast<int64_t>(b);
			return ai - detail::to_double(bi);
		}

		if (detail::is_type<double>(b)) {
			const double bd = std::any_cast<double>(b);
			return ai - bd;
		}

		UNHANDLED_ANY(error(), b);
	}

	UNHANDLED_ANY(error(), a);

	return {};
}

/* GETTERS */

std::optional<std::any> arithmetic_subtraction_node::evaluate() const noexcept {
#if defined DEBUG
	assert(m_children.size() >= 2);
#endif

	const auto node_eval =
	[&](const std::unique_ptr<node>& v) -> std::optional<std::any>
	{
		const std::optional<std::any> res = v->evaluate();
		if (not res.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Evaluation of node failed in arithmetic subtraction node.";
			return {};
		}
		return res;
	};

	std::optional<std::any> r = node_eval(m_children[0]);
	if (not r.has_value()) { return {}; }

	for (const std::unique_ptr<node>& v : m_children | std::views::drop(1)) {
		const std::optional<std::any> rv = node_eval(v);
		if (not rv.has_value()) { return {}; }

		r = compute_subtraction(*r, *rv);
		if (not r.has_value()) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Operation in arithmetic addition node failed.";
			return {};
		}
	}
	return r;
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
