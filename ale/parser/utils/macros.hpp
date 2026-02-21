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

#include <ale/parser/utils/unexpected_token.hpp>
#include <ale/parser/utils/expected_token.hpp>

#include <ale/logger/macros.hpp>

#define ALE_UNEXPECTED_END_OF_INPUT(rule, message)                             \
	if (i == tokens.size()) {                                                  \
		ALE_PRINT_LOC2(                                                        \
			logger::println,                                                   \
			"Unexpected end of token stream at token number {}.",              \
			i                                                                  \
		);                                                                     \
		return unexpected_end_of_program_error(                                \
			rule, message, tokens[TokenType{i - 1}], tokens[LineNum{i - 1}], i \
		);                                                                     \
	}

#define ALE_ENFORCE_TOKEN(expected, rule, after_msg)                           \
	if (tokens[TokenType{i}] != expected) {                                    \
		ALE_PRINT_LOC2(                                                        \
			logger::println,                                                   \
			"Expected token '{}'. Found '{}'. At token number {}.",            \
			expected,                                                          \
			tokens[TokenType{i}],                                              \
			i                                                                  \
		);                                                                     \
		return MatchError{                                                     \
			.rules = {rule, rule},                                             \
			.errors =                                                          \
				{expected_token_error(expected),                               \
				 unexpected_token_error(tokens[TokenType{i}])},                \
			.messages =                                                        \
				{expected_token(expected, after_msg, tokens[TokenType{i}]),    \
				 std::format("Unexpected token '{}'.", tokens[TokenType{i}])}, \
			.program_token_numbers = {i, i}                                    \
		};                                                                     \
	}                                                                          \
	else {                                                                     \
		ALE_PRINT_LOC2(                                                        \
			logger::println,                                                   \
			"Found expected token '{}'. At token number {}.",                  \
			expected,                                                          \
			i                                                                  \
		);                                                                     \
	}

#define ALE_FORBID_TOKEN(forbidden, rule, after_msg)                           \
	if (tokens[TokenType{i}] == forbidden) {                                   \
		ALE_PRINT_LOC2(                                                        \
			logger::println,                                                   \
			"Unexpected token '{}'. Found '{}'. At token number {}.",          \
			forbidden,                                                         \
			tokens[TokenType{i}],                                              \
			i                                                                  \
		);                                                                     \
		return MatchError{                                                     \
			.rules = {rule},                                                   \
			.errors = {unexpected_token_error(forbidden)},                     \
			.messages = {msg},                                                 \
			.program_token_numbers = {i}                                       \
		};                                                                     \
	}                                                                          \
	else {                                                                     \
		ALE_PRINT_LOC2(                                                        \
			logger::println,                                                   \
			"Found other token '{}'. At token number {}.",                     \
			tokens[TokenType{i}],                                              \
			i                                                                  \
		);                                                                     \
	}

#define ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(                           \
	result, message, rule, error, msg                                          \
)                                                                              \
	if (result_is_match_error(result) or result_is_end_of_program(result)) {   \
		ALE_PRINT_LOC2(                                                        \
			logger::println,                                                   \
			"Match error or end of program at token number {}.",               \
			i                                                                  \
		);                                                                     \
		ALE_PRINT_LOC(logger::println, message);                               \
		return append_error(std::move(result), rule, error, msg, i);           \
	}

#define ALE_RESULT_IS_UNMATCHED_RULE(result, msg, ...)                         \
	if (result_is_unmatched_rule(result)) {                                    \
		ALE_PRINT_LOC2(                                                        \
			logger::println, "Unmatched rule at token number {}.", i           \
		);                                                                     \
		ALE_PRINT_LOC(logger::println, msg);                                   \
		return __VA_ARGS__;                                                    \
	}
