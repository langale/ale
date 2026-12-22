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

#include <variant>

namespace ale {
namespace detail {

template <typename variant_t, typename type_t, typename... params_t>
[[nodiscard]] constexpr variant_t make_variant(params_t&&...params)
{
	if constexpr (sizeof...(params) > 0) {
		static_assert(std::is_constructible_v<
					  variant_t,
					  std::in_place_type_t<type_t>,
					  params_t...>);
	}

	return variant_t(
		std::in_place_type_t<type_t>{}, std::forward<params_t>(params)...
	);
}

} // namespace detail
} // namespace ale
