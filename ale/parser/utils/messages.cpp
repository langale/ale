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

#include <ale/lexer/utils/token_type_enum.hpp>

#include <ale/lexer/utils/token_type_to_string.hpp>
#include <ale/ast/utils/node_type_to_string.hpp>

namespace ale {
namespace parser {

std::string msg_found_unexpected_token_t(const lexer::token_type_e t)
{
	return std::format("Found unexpected token '{}'.", t);
}

std::string msg_found_unexpected_token_t_after_x(
	const lexer::token_type_e t, const std::string_view msg
)
{
	return std::format("Found unexpected token '{}' after {}.", t, msg);
}

std::string msg_expected_x_after_token_t(
	const std::string_view msg, const lexer::token_type_e after
)
{
	return std::format("Expected {} after token '{}'.", msg, after);
}

std::string msg_expected_token_t_found_token_t(
	const lexer::token_type_e expected, const lexer::token_type_e found
)
{
	return std::format(
		"Expected token '{}'. Instead found token '{}'.", expected, found
	);
}

std::string msg_expected_x_found_token_t(
	const std::string_view msg, const lexer::token_type_e found
)
{
	return std::format("Expected {}. Instead found token '{}'.", msg, found);
}

std::string msg_expected_token_t_after_x(
	const lexer::token_type_e expected, const std::string_view msg
)
{
	return std::format("Expected token '{}' after {}.", expected, msg);
}

std::string msg_expected_token_tx_found_t(
	const lexer::token_type_e expected,
	const std::string_view msg,
	const lexer::token_type_e found
)
{
	return std::format(
		"Expected token '{}' {}. Instead found token '{}'.",
		expected,
		msg,
		found
	);
}

std::string msg_expected_either_token_t_or_token_t_found_t(
	const lexer::token_type_e expected1,
	const lexer::token_type_e expected2,
	const lexer::token_type_e found
)
{
	return std::format(
		"Expected either token '{}' or token '{}'. Instead found token '{}'.",
		expected1,
		expected2,
		found
	);
}

std::string msg_expected_either_token_t_or_token_t_found_t(
	const lexer::token_type_e expected1,
	const lexer::token_type_e expected2,
	const std::string_view msg,
	const lexer::token_type_e found
)
{
	return std::format(
		"Expected either token '{}' or token '{}' {}. Instead found token "
		"'{}'.",
		expected1,
		expected2,
		msg,
		found
	);
}

} // namespace parser
} // namespace ale
