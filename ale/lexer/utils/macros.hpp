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

#include <ale/lexer/utils/TokenizeResult.hpp>
#include <ale/lexer/utils/ReadResult.hpp>

namespace ale {
namespace lexer {

template <typename T, typename... Params>
ReadResult make_read_result(Params&&...params)
{
	using Good = ReadResult::value_type;
	using Bad = ReadResult::error_type;

	if constexpr (std::is_same_v<T, Good>) {

		if constexpr (std::is_constructible_v<Good, Params...>) {
			return ReadResult(
				std::in_place_t{}, std::forward<Params>(params)...
			);
		}
		else {
			static_assert(false);
			return {};
		}
	}
	else if constexpr (std::is_same_v<T, Bad>) {
		if constexpr (std::is_constructible_v<Bad, Params...>) {
			return ReadResult(
				std::unexpect_t{}, std::forward<Params>(params)...
			);
		}
		else {
			static_assert(false);
			return {};
		}
	}
	else {
		static_assert(false);
		return {};
	}
}

template <typename T, typename... Params>
TokenizeResult make_tokenize_result(Params&&...params)
{
	using Good = TokenizeResult::value_type;
	using Bad = TokenizeResult::error_type;

	if constexpr (std::is_same_v<T, Good>) {

		if constexpr (std::is_constructible_v<Good, Params...>) {
			return TokenizeResult(
				std::in_place_t{}, std::forward<Params>(params)...
			);
		}
		else {
			static_assert(false);
			return {};
		}
	}
	else if constexpr (std::is_same_v<T, Bad>) {
		if constexpr (std::is_constructible_v<Bad, Params...>) {
			return TokenizeResult(
				std::unexpect_t{}, std::forward<Params>(params)...
			);
		}
		else {
			static_assert(false);
			return {};
		}
	}
	else {
		static_assert(false);
		return {};
	}
}

} // namespace lexer
} // namespace ale
