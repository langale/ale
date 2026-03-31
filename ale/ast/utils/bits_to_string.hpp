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

#include <string_view>
#include <utility>
#include <format>

#include <ale/ast/utils/bits_enum.hpp>

namespace ale {
namespace ast {

[[nodiscard]] constexpr std::string_view bits_to_string(const bits_e t) noexcept
{
	switch (t) {
	case bits_e::B0:   return "0";
	case bits_e::B8:   return "8";
	case bits_e::B16:  return "16";
	case bits_e::B32:  return "32";
	case bits_e::B64:  return "64";
	case bits_e::None: return "None";
	}
	return "?";
}

[[nodiscard]] constexpr std::optional<bits_e>
string_to_bits(const std::string_view s) noexcept
{
	static constexpr auto N = std::to_underlying(bits_e::None);

	for (size_t i = 0; i < N; ++i) {
		const auto b = static_cast<bits_e>(i);
		if (s == bits_to_string(b)) {
			return {b};
		}
	}
	return {};
}

} // namespace ast
} // namespace ale

template <>
struct std::formatter<ale::ast::bits_e> : std::formatter<std::string> {
	auto format(const ale::ast::bits_e t, std::format_context& ctx) const
	{
		return std::format_to(ctx.out(), "{}", ale::ast::bits_to_string(t));
	}
};

namespace ale {
namespace ast {

template <typename stream_t>
stream_t& operator<< (stream_t& os, const bits_e t)
{
	os << bits_to_string(t);
	return os;
}

} // namespace ast
} // namespace ale
