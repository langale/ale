/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 - 2026 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/langale/ale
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

#pragma once

#include <expected>

namespace ale {
namespace detail {

enum class expected_type_e : int8_t {
	Good,
	Bad
};

template <expected_type_e type, typename expected_t, typename... Params>
[[nodiscard]] constexpr expected_t make_expected(Params&&...params)
{
	using Good = expected_t::value_type;
	using Bad = expected_t::error_type;

	if constexpr (type == expected_type_e::Good) {

		if constexpr (sizeof...(params) > 0) {
			static_assert(std::is_constructible_v<Good, Params...>);
		}

		return expected_t(std::in_place_t{}, std::forward<Params>(params)...);
	}
	else if constexpr (type == expected_type_e::Bad) {
		if constexpr (sizeof...(params) > 0) {
			static_assert(std::is_constructible_v<Bad, Params...>);
		}
		return expected_t(std::unexpect_t{}, std::forward<Params>(params)...);
	}
	else {
		static_assert(false);
	}

	return {};
}

} // namespace detail
} // namespace ale
