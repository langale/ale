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

#include <cstdint>

namespace ale {
namespace parser {

struct ParseParams {
	size_t i = 0;
	bool calculate_sequence_depth = true;
};

[[nodiscard]] inline ParseParams
next_params(const ParseParams p, const size_t i) noexcept
{
	return ParseParams{
		.i = i, .calculate_sequence_depth = p.calculate_sequence_depth
	};
}

[[nodiscard]] inline ParseParams
next_params(const ParseParams p, const bool calculate_sequence_depth) noexcept
{
	return ParseParams{
		.i = p.i, .calculate_sequence_depth = calculate_sequence_depth
	};
}

} // namespace parser
} // namespace ale
