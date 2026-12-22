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

#include <ale/parser/utils/unexpected-token.hpp>
#include <ale/parser/utils/expected-token.hpp>
#include <ale/parser/utils/parse-result.hpp>

#include <ale/lexer/utils/token-type-to-string.hpp>
#include <ale/ast/utils/node-type-to-string.hpp>
#include <ale/parser/utils/rule-to-string.hpp>
#include <ale/parser/utils/error-to-string.hpp>

#include <ale/logger/macros.hpp>

#define PRINT_TOKENS                                                           \
	for (size_t j_ = 0; j_ < m_num_tokens; ++j_) {                             \
		ALE_PRINT("    Token at {}: {}.", j_, get_token_type(j_));             \
	}

#define ALE_UNEXPECTED_END_OF_INPUT(rule, message)                             \
	if (p.i == m_num_tokens) {                                                 \
		ALE_PRINT("Unexpected end of token stream at token number {}.", p.i);  \
		PRINT_TOKENS;                                                          \
		return unexpected_end_of_program_error(                                \
			rule, message, get_token_type(p.i - 1), get_line_num(p.i - 1), p.i \
		);                                                                     \
	}

#define ALE_EXPECT_TOKEN(expected, rule_)                                      \
	if (get_token_type(p.i) != expected) {                                     \
		ALE_PRINT(                                                             \
			"Expected token '{}'. Found '{}'. At token number {}.",            \
			expected,                                                          \
			get_token_type(p.i),                                               \
			p.i                                                                \
		);                                                                     \
		return make_unmatched_rule(rule_);                                     \
	}                                                                          \
	else {                                                                     \
		ALE_PRINT(                                                             \
			"Found expected token '{}'. At token number {}.", expected, p.i    \
		);                                                                     \
	}

#define ALE_ENFORCE_TOKEN(expected, rule)                                      \
	if (get_token_type(p.i) != expected) {                                     \
		ALE_PRINT(                                                             \
			"Expected token '{}'. Found '{}'. At token number {}.",            \
			expected,                                                          \
			get_token_type(p.i),                                               \
			p.i                                                                \
		);                                                                     \
		PRINT_TOKENS;                                                          \
		return make_match_error(                                               \
			std::vector{rule, rule},                                           \
			std::vector{                                                       \
				expected_token_error(expected),                                \
				unexpected_token_error(get_token_type(p.i))                    \
			},                                                                 \
			std::vector{                                                       \
				msg_expected_token_t_found_token_t(                            \
					expected, get_token_type(p.i)                              \
				),                                                             \
				msg_found_unexpected_token_t(get_token_type(p.i))              \
			},                                                                 \
			std::vector{p.i, p.i}                                              \
		);                                                                     \
	}                                                                          \
	else {                                                                     \
		ALE_PRINT(                                                             \
			"Found expected token '{}'. At token number {}.", expected, p.i    \
		);                                                                     \
	}

#define ALE_FORBID_TOKEN(forbidden, rule)                                      \
	if (get_token_type(p.i) == forbidden) {                                    \
		ALE_PRINT(                                                             \
			"Unexpected token '{}'. Found '{}'. At token number {}.",          \
			forbidden,                                                         \
			get_token_type(p.i),                                               \
			p.i                                                                \
		);                                                                     \
		return make_match_error(                                               \
			std::vector{rule},                                                 \
			std::vector{unexpected_token_error(forbidden)},                    \
			std::vector{msg_found_unexpected_token_t(forbidden)},              \
			std::vector{p.i}                                                   \
		);                                                                     \
	}                                                                          \
	else {                                                                     \
		ALE_PRINT(                                                             \
			"Found other token '{}'. At token number {}.",                     \
			get_token_type(p.i),                                               \
			p.i                                                                \
		);                                                                     \
	}

#define ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(result, rule, error, msg)  \
	if (result_is_match_error(result) or result_is_end_of_program(result)) {   \
		if (result_is_match_error(result)) {                                   \
			ALE_PRINT("Match error at token number {}.", p.i);                 \
		}                                                                      \
		if (result_is_end_of_program(result)) {                                \
			ALE_PRINT("Unexpected end of program at token number {}.", p.i);   \
		}                                                                      \
		ALE_PRINT("{}", msg);                                                  \
		return append_error(std::move(result), rule, error, msg, p.i);         \
	}

#define ALE_RESULT_IS_END_OF_PROGRAM(result, rule, error, msg)                 \
	if (result_is_end_of_program(result)) {                                    \
		ALE_PRINT("Unexpected end of program at token number {}.", p.i);       \
		ALE_PRINT("{}", msg);                                                  \
		return append_error(std::move(result), rule, error, msg, p.i);         \
	}

#define ALE_RESULT_IS_MATCH_ERROR(result, rule, error, msg)                    \
	if (result_is_match_error(result)) {                                       \
		ALE_PRINT("Match error at token number {}.", p.i);                     \
		ALE_PRINT("{}", msg);                                                  \
		return append_error(std::move(result), rule, error, msg, p.i);         \
	}

#define ALE_RESULT_IS_UNMATCHED_RULE(result, try_rule, ...)                    \
	if (result_is_unmatched_rule(result)) {                                    \
		ALE_PRINT("Unmatched rule '{}' at token number {}.", try_rule, p.i);   \
		ALE_PRINT("Could not match rule '{}'.", try_rule);                     \
		return make_match_error(__VA_ARGS__);                                  \
	}
