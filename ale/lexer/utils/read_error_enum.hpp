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
enum class read_error_e : std::uint8_t {
	Unmatched_Comments,
	File_Does_Not_Exist,
	Could_Not_Open_File,
};

[[nodiscard]] constexpr std::string_view
read_error_to_string(const read_error_e e) noexcept
{
	switch (e) {
	case read_error_e::Unmatched_Comments:	return "Unmatched_Comments";
	case read_error_e::File_Does_Not_Exist: return "File_Does_Not_Exist";
	case read_error_e::Could_Not_Open_File: return "Could_Not_Open_File";
	default:								return "?";
	}
}

} // namespace lexer
} // namespace ale

template <>
struct std::formatter<ale::lexer::read_error_e> : std::formatter<std::string> {
	auto
	format(const ale::lexer::read_error_e t, std::format_context& ctx) const
	{
		return std::format_to(
			ctx.out(), "{}", ale::lexer::read_error_to_string(t)
		);
	}
};

namespace ale {
namespace lexer {

template <typename stream_t>
stream_t& operator<< (stream_t& os, const read_error_e t)
{
	os << read_error_to_string(t);
	return os;
}

} // namespace lexer
} // namespace ale
