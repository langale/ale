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
#include <ale/parser/utils/ParseResult.hpp>

#include <ale/logger/macros.hpp>

template <typename result_t, typename... params_t>
ale::parser::ParseResult make_parse_result(params_t&&...params)
{
	return ale::parser::ParseResult(
		std::in_place_type_t<result_t>{}, std::forward<params_t>(params)...
	);
}

#define PRINT_TOKENS(func)                                                     \
	for (size_t j_ = 0; j_ < tokens.size(); ++j_) {                            \
		ALE_PRINT_LOC2(                                                        \
			func, "    Token at {}: {}.", j_, tokens[TokenType{j_}]            \
		);                                                                     \
	}

#define ALE_UNEXPECTED_END_OF_INPUT(func, rule, message)                       \
	if (i == tokens.size()) {                                                  \
		ALE_PRINT_LOC2(                                                        \
			func, "Unexpected end of token stream at token number {}.", i      \
		);                                                                     \
		PRINT_TOKENS(func);                                                    \
		return unexpected_end_of_program_error(                                \
			rule, message, tokens[TokenType{i - 1}], tokens[LineNum{i - 1}], i \
		);                                                                     \
	}

#define ALE_EXPECT_TOKEN(func, expected, rule_)                                \
	if (tokens[TokenType{i}] != expected) {                                    \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Expected token '{}'. Found '{}'. At token number {}.",            \
			expected,                                                          \
			tokens[TokenType{i}],                                              \
			i                                                                  \
		);                                                                     \
		return make_parse_result<UnmatchedRule>(rule_);                        \
	}                                                                          \
	else {                                                                     \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Found expected token '{}'. At token number {}.",                  \
			expected,                                                          \
			i                                                                  \
		);                                                                     \
	}

#define ALE_ENFORCE_TOKEN(func, expected, rule)                                \
	if (tokens[TokenType{i}] != expected) {                                    \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Expected token '{}'. Found '{}'. At token number {}.",            \
			expected,                                                          \
			tokens[TokenType{i}],                                              \
			i                                                                  \
		);                                                                     \
		PRINT_TOKENS(func);                                                    \
		return make_parse_result<MatchError>(                                  \
			std::vector{rule, rule},                                           \
			std::vector{                                                       \
				expected_token_error(expected),                                \
				unexpected_token_error(tokens[TokenType{i}])                   \
			},                                                                 \
			std::vector{                                                       \
				msg_expected_token_t_found_token_t(                            \
					expected, tokens[TokenType{i}]                             \
				),                                                             \
				msg_found_unexpected_token_t(tokens[TokenType{i}])             \
			},                                                                 \
			std::vector{i, i}                                                  \
		);                                                                     \
	}                                                                          \
	else {                                                                     \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Found expected token '{}'. At token number {}.",                  \
			expected,                                                          \
			i                                                                  \
		);                                                                     \
	}

#define ALE_FORBID_TOKEN(func, forbidden, rule)                                \
	if (tokens[TokenType{i}] == forbidden) {                                   \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Unexpected token '{}'. Found '{}'. At token number {}.",          \
			forbidden,                                                         \
			tokens[TokenType{i}],                                              \
			i                                                                  \
		);                                                                     \
		return make_parse_result<MatchError>(                                  \
			std::vector{rule},                                                 \
			std::vector{unexpected_token_error(forbidden)},                    \
			std::vector{msg_found_unexpected_token_t(forbidden)},              \
			std::vector{i}                                                     \
		);                                                                     \
	}                                                                          \
	else {                                                                     \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Found other token '{}'. At token number {}.",                     \
			tokens[TokenType{i}],                                              \
			i                                                                  \
		);                                                                     \
	}

#define ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(                           \
	func, result, rule, error, msg                                             \
)                                                                              \
	if (result_is_match_error(result) or result_is_end_of_program(result)) {   \
		if (result_is_match_error(result)) {                                   \
			ALE_PRINT_LOC2(func, "Match error at token number {}.", i);        \
		}                                                                      \
		if (result_is_end_of_program(result)) {                                \
			ALE_PRINT_LOC2(                                                    \
				func, "Unexpected end of program at token number {}.", i       \
			);                                                                 \
		}                                                                      \
		ALE_PRINT_LOC2(func, "{}", msg);                                       \
		return append_error(std::move(result), rule, error, msg, i);           \
	}

#define ALE_RESULT_IS_END_OF_PROGRAM(func, result, rule, error, msg)           \
	if (result_is_end_of_program(result)) {                                    \
		ALE_PRINT_LOC2(                                                        \
			func, "Unexpected end of program at token number {}.", i           \
		);                                                                     \
		ALE_PRINT_LOC2(func, "{}", msg);                                       \
		return append_error(std::move(result), rule, error, msg, i);           \
	}

#define ALE_RESULT_IS_MATCH_ERROR(func, result, rule, error, msg)              \
	if (result_is_match_error(result)) {                                       \
		ALE_PRINT_LOC2(func, "Match error at token number {}.", i);            \
		ALE_PRINT_LOC2(func, "{}", msg);                                       \
		return append_error(std::move(result), rule, error, msg, i);           \
	}

#define ALE_RESULT_IS_UNMATCHED_RULE(func, result, try_rule, ...)              \
	if (result_is_unmatched_rule(result)) {                                    \
		ALE_PRINT_LOC2(                                                        \
			func, "Unmatched rule '{}' at token number {}.", try_rule, i       \
		);                                                                     \
		ALE_PRINT_LOC2(func, "Could not match rule '{}'.", try_rule);          \
		return make_parse_result<MatchError>(__VA_ARGS__);                     \
	}
