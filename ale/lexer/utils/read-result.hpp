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
#include <vector>

#include <ale/lexer/token-vector.hpp>
#include <ale/lexer/utils/read-error-enum.hpp>
#include <ale/detail/make-expected.hpp>

namespace ale {
namespace lexer {

/// The file was successfully read
struct SuccessfulRead {
	std::string characters;
	std::vector<size_t> line_numbers;
};

/**
 * @brief Unsuccessful read of a file.
 */
struct ReadError {
	read_error_e error;
	size_t line;
	size_t character_number;
};

/// Result of trying to read a file.
using ReadResult = std::expected<SuccessfulRead, ReadError>;

template <typename... params_t>
[[nodiscard]] ReadResult make_good_read_result(params_t&&...params)
{
	return detail::make_expected<detail::expected_type_e::Good, ReadResult>(
		std::forward<params_t>(params)...
	);
}

template <typename... params_t>
[[nodiscard]] ReadResult make_bad_read_result(params_t&&...params)
{
	return detail::make_expected<detail::expected_type_e::Bad, ReadResult>(
		std::forward<params_t>(params)...
	);
}

} // namespace lexer
} // namespace ale
