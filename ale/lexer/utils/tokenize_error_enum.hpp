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

#include <format>
#include <cstdint>

namespace ale {
namespace lexer {

/// The different types of parsing errors that are detected.
enum class tokenize_error_e : std::uint8_t {
	No_Rule_Matched,
};

[[nodiscard]] constexpr std::string_view
tokenize_error_to_string(const tokenize_error_e e) noexcept
{
	switch (e) {
	case tokenize_error_e::No_Rule_Matched: return "No_Rule_Matched";
	default:								return "?";
	}
}

} // namespace lexer
} // namespace ale

template <>
struct std::formatter<ale::lexer::tokenize_error_e>
	: std::formatter<std::string> {
	auto
	format(const ale::lexer::tokenize_error_e t, std::format_context& ctx) const
	{
		return std::format_to(
			ctx.out(), "{}", ale::lexer::tokenize_error_to_string(t)
		);
	}
};

namespace ale {
namespace lexer {

template <typename stream_t>
stream_t& operator<< (stream_t& os, const tokenize_error_e t)
{
	os << tokenize_error_to_string(t);
	return os;
}

} // namespace lexer
} // namespace ale
