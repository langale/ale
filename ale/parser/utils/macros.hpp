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

#include <ale/lexer/utils/token_type_to_string.hpp>
#include <ale/ast/utils/node_type_to_string.hpp>
#include <ale/parser/utils/rule_to_string.hpp>
#include <ale/parser/utils/error_to_string.hpp>

#include <ale/logger/macros.hpp>

#define PRINT_TOKENS(func)                                                     \
	for (size_t j_ = 0; j_ < m_tokens.size(); ++j_) {                          \
		ALE_PRINT_LOC2(                                                        \
			func, "    Token at {}: {}.", j_, m_tokens[TokenType{j_}]          \
		);                                                                     \
	}

#define ALE_UNEXPECTED_END_OF_INPUT(func, rule, message)                       \
	if (p.i == m_tokens.size()) {                                              \
		ALE_PRINT_LOC2(                                                        \
			func, "Unexpected end of token stream at token number {}.", p.i    \
		);                                                                     \
		PRINT_TOKENS(func);                                                    \
		return unexpected_end_of_program_error(                                \
			rule,                                                              \
			message,                                                           \
			m_tokens[TokenType{p.i - 1}],                                      \
			m_tokens[LineNum{p.i - 1}],                                        \
			p.i                                                                \
		);                                                                     \
	}

#define ALE_EXPECT_TOKEN(func, expected, rule_)                                \
	if (m_tokens[TokenType{p.i}] != expected) {                                \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Expected token '{}'. Found '{}'. At token number {}.",            \
			expected,                                                          \
			m_tokens[TokenType{p.i}],                                          \
			p.i                                                                \
		);                                                                     \
		return make_unmatched_rule(rule_);                                     \
	}                                                                          \
	else {                                                                     \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Found expected token '{}'. At token number {}.",                  \
			expected,                                                          \
			p.i                                                                \
		);                                                                     \
	}

#define ALE_ENFORCE_TOKEN(func, expected, rule)                                \
	if (m_tokens[TokenType{p.i}] != expected) {                                \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Expected token '{}'. Found '{}'. At token number {}.",            \
			expected,                                                          \
			m_tokens[TokenType{p.i}],                                          \
			p.i                                                                \
		);                                                                     \
		PRINT_TOKENS(func);                                                    \
		return make_match_error(                                               \
			std::vector{rule, rule},                                           \
			std::vector{                                                       \
				expected_token_error(expected),                                \
				unexpected_token_error(m_tokens[TokenType{p.i}])               \
			},                                                                 \
			std::vector{                                                       \
				msg_expected_token_t_found_token_t(                            \
					expected, m_tokens[TokenType{p.i}]                         \
				),                                                             \
				msg_found_unexpected_token_t(m_tokens[TokenType{p.i}])         \
			},                                                                 \
			std::vector{p.i, p.i}                                              \
		);                                                                     \
	}                                                                          \
	else {                                                                     \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Found expected token '{}'. At token number {}.",                  \
			expected,                                                          \
			p.i                                                                \
		);                                                                     \
	}

#define ALE_FORBID_TOKEN(func, forbidden, rule)                                \
	if (m_tokens[TokenType{p.i}] == forbidden) {                               \
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Unexpected token '{}'. Found '{}'. At token number {}.",          \
			forbidden,                                                         \
			m_tokens[TokenType{p.i}],                                          \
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
		ALE_PRINT_LOC2(                                                        \
			func,                                                              \
			"Found other token '{}'. At token number {}.",                     \
			m_tokens[TokenType{p.i}],                                          \
			p.i                                                                \
		);                                                                     \
	}

#define ALE_RESULT_IS_MATCH_ERROR_OR_END_OF_PROGRAM(                           \
	func, result, rule, error, msg                                             \
)                                                                              \
	if (result_is_match_error(result) or result_is_end_of_program(result)) {   \
		if (result_is_match_error(result)) {                                   \
			ALE_PRINT_LOC2(func, "Match error at token number {}.", p.i);      \
		}                                                                      \
		if (result_is_end_of_program(result)) {                                \
			ALE_PRINT_LOC2(                                                    \
				func, "Unexpected end of program at token number {}.", p.i     \
			);                                                                 \
		}                                                                      \
		ALE_PRINT_LOC2(func, "{}", msg);                                       \
		return append_error(std::move(result), rule, error, msg, p.i);         \
	}

#define ALE_RESULT_IS_END_OF_PROGRAM(func, result, rule, error, msg)           \
	if (result_is_end_of_program(result)) {                                    \
		ALE_PRINT_LOC2(                                                        \
			func, "Unexpected end of program at token number {}.", p.i         \
		);                                                                     \
		ALE_PRINT_LOC2(func, "{}", msg);                                       \
		return append_error(std::move(result), rule, error, msg, p.i);         \
	}

#define ALE_RESULT_IS_MATCH_ERROR(func, result, rule, error, msg)              \
	if (result_is_match_error(result)) {                                       \
		ALE_PRINT_LOC2(func, "Match error at token number {}.", p.i);          \
		ALE_PRINT_LOC2(func, "{}", msg);                                       \
		return append_error(std::move(result), rule, error, msg, p.i);         \
	}

#define ALE_RESULT_IS_UNMATCHED_RULE(func, result, try_rule, ...)              \
	if (result_is_unmatched_rule(result)) {                                    \
		ALE_PRINT_LOC2(                                                        \
			func, "Unmatched rule '{}' at token number {}.", try_rule, p.i     \
		);                                                                     \
		ALE_PRINT_LOC2(func, "Could not match rule '{}'.", try_rule);          \
		return make_match_error(__VA_ARGS__);                                  \
	}
