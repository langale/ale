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

#include <ale/ast/binary_nodes/comparison_not_equal_node.hpp>

// C++ includes
#if defined DEBUG
#include <cassert>
#endif
#include <optional>

// ale includes
#include <ale/detail/macros.hpp>
#include <ale/detail/any_type.hpp>

#include <ale/logger.hpp>

namespace ale {
namespace AST {
namespace nodes {

/* OTHERS */

template <typename T, typename U>
[[nodiscard]] inline std::optional<bool> any_compare_not_equal
(const std::any& left, const std::any& right)
noexcept
{
	if constexpr (std::equality_comparable_with<T,U>) {
		if (detail::is_type<T>(left) and detail::is_type<U>(right)) {
			const T l = std::any_cast<T>(left);
			const U r = std::any_cast<U>(right);
			if constexpr (std::is_floating_point_v<T> or std::is_floating_point_v<U>) {
				typedef std::conditional_t<std::is_floating_point_v<T>, T, U> F;
				const F _l = static_cast<F>(l);
				const F _r = static_cast<F>(r);
				return _l != _r;
			}
			else if (std::is_integral_v<T> and std::is_integral_v<U>){
				typedef std::conditional_t<std::is_signed_v<T>, T, U> I;
				const I _l = static_cast<I>(l);
				const I _r = static_cast<I>(r);
				return _l != _r;
			}
			else {
				return l != r;
			}
		}
	}
	return {};
}

template <typename Left>
[[nodiscard]] inline std::optional<bool> any_compare_not_equal_right_numeric
(const std::any& left, const std::any& right)
noexcept
{
	if (auto r = any_compare_not_equal<Left, bool>(left, right); r.has_value()) {
		return r;
	}
	if (auto r = any_compare_not_equal<Left, int64_t>(left, right); r.has_value()) {
		return r;
	}
	if (auto r = any_compare_not_equal<Left, uint64_t>(left, right); r.has_value()) {
		return r;
	}
	if (auto r = any_compare_not_equal<Left, double>(left, right); r.has_value()) {
		return r;
	}
	return {};
}

[[nodiscard]] inline std::optional<bool> any_compare_not_equal_left
(const std::any& left, const std::any& right)
noexcept
{
	if (auto r = any_compare_not_equal_right_numeric<bool>(left, right); r.has_value()) {
		return r;
	}
	if (auto r = any_compare_not_equal_right_numeric<int64_t>(left, right); r.has_value()) {
		return r;
	}
	if (auto r = any_compare_not_equal_right_numeric<uint64_t>(left, right); r.has_value()) {
		return r;
	}
	if (auto r = any_compare_not_equal_right_numeric<double>(left, right); r.has_value()) {
		return r;
	}

	if (auto r = any_compare_not_equal<std::string, std::string>(left, right);
		r.has_value()
	)
	{
		return r;
	}
	return {};
}

std::optional<std::any> comparison_not_equal_node::evaluate() const noexcept {
#if defined DEBUG
	assert(m_left);
	assert(m_right);
#endif

	std::optional<std::any> left = m_left->evaluate();
	if (not left.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Evaluation of left node failed in not equal comparison node.";
		return {};
	}

	std::optional<std::any> right = m_right->evaluate();
	if (not right.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Evaluation of right node failed in not equal comparison node.";
		return {};
	}

	const std::optional<bool> r = any_compare_not_equal_left(*left, *right);
	if (not r.has_value()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    No pair was matched for not-equality comparison.\n";
		error() << "    In node: ";
		print_code(error());
		error() << '\n';
		return {};
	}

	return *r;
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
