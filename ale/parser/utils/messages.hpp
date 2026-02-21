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

#include <ale/lexer/utils/token_type_enum.hpp>

namespace ale {
namespace parser {

[[nodiscard]] std::string unexpected_token(const lexer::token_type_e t);

[[nodiscard]] std::string
unexpected_token_after(const lexer::token_type_e t, const std::string_view msg);

[[nodiscard]] std::string expected_after_token(
	const std::string_view msg, const lexer::token_type_e after
);

[[nodiscard]] std::string expected_token(
	const lexer::token_type_e expected, const lexer::token_type_e found
);

[[nodiscard]] std::string
expected_token(const std::string_view msg, const lexer::token_type_e found);

[[nodiscard]] std::string expected_token_after(
	const lexer::token_type_e expected, const std::string_view msg
);

[[nodiscard]] std::string expected_token(
	const lexer::token_type_e expected,
	const std::string_view msg,
	const lexer::token_type_e found
);

[[nodiscard]] std::string expected_token_either_or(
	const lexer::token_type_e expected1,
	const lexer::token_type_e expected2,
	const lexer::token_type_e found
);

[[nodiscard]] std::string expected_token_either_or(
	const lexer::token_type_e expected1,
	const lexer::token_type_e expected2,
	const std::string_view msg,
	const lexer::token_type_e found
);

} // namespace parser
} // namespace ale
