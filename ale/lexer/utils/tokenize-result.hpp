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

#include <ale/lexer/token-vector.hpp>
#include <ale/lexer/utils/tokenize-error-enum.hpp>
#include <ale/detail/make-expected.hpp>

namespace ale {
namespace lexer {

struct TokenizeError {
	tokenize_error_e error;
	size_t line;
	char character;
	std::string unmatched_text;
};

/// Result of trying to tokenize a file.
using TokenizeResult = std::expected<TokenVector, TokenizeError>;

template <typename... params_t>
[[nodiscard]] TokenizeResult make_good_tokenize_result(params_t&&...params)
{
	return detail::make_expected<detail::expected_type_e::Good, TokenizeResult>(
		std::forward<params_t>(params)...
	);
}

template <typename... params_t>
[[nodiscard]] TokenizeResult make_bad_tokenize_result(params_t&&...params)
{
	return detail::make_expected<detail::expected_type_e::Bad, TokenizeResult>(
		std::forward<params_t>(params)...
	);
}

} // namespace lexer
} // namespace ale
