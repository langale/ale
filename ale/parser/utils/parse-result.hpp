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

#include <variant>
#include <memory>
#include <vector>

#include <ale/ast/node.hpp>
#include <ale/lexer/utils/token-type-enum.hpp>
#include <ale/parser/utils/error-enum.hpp>
#include <ale/parser/utils/rule-enum.hpp>
#include <ale/detail/make-variant.hpp>

namespace ale {
namespace parser {

/// A rule was matched successfully and a node is returned.
struct MatchedRule {
	std::unique_ptr<ast::Node> node;
	std::size_t next_token;
	bool is_parenthesized;
};

/**
 * @brief A rule was not matched successfully.
 *
 * A rule was not matched before the point of ambiguity.
 *
 * Example: Suppose we are trying to match an if-statement. Maybe the first
 * 'if' is never matched. We return a value of this type. However, if the 'if'
 * token is matched, we would expect a '(' next: if that is not matched, we
 * return an error.
 */
struct UnmatchedRule {
	rule_e rule;
};

/// The end of the set of tokens was reached.
struct EndOfProgram {
	rule_e rule;
};

/**
 * @brief A rule was not matched unsuccessfully.
 *
 * A rule was matched until the point of ambiguity, but after that point something
 * did not match properly. This kind of error includes unexpected termination
 * of input.
 *
 * Example: Suppose we are trying to match an if-statement. Maybe the first
 * 'if' is never matched. However, if the 'if' token is matched, we expect a
 * '(' next; if that is not matched, we return a value of this type, an error.
 */
struct MatchError {
	std::vector<rule_e> rules;
	std::vector<error_e> errors;
	std::vector<std::string> messages;
	std::vector<std::size_t> program_token_numbers;
};

/// Result of trying to match a certain rule in the grammar.
using ParseResult =
	std::variant<MatchedRule, EndOfProgram, UnmatchedRule, MatchError>;

[[nodiscard]] MatchError unexpected_end_of_program_error(
	const rule_e rule,
	const std::string_view diagnostic,
	const lexer::token_type_e token,
	const size_t line,
	const size_t token_number
);

[[nodiscard]] MatchError append_error(
	MatchError&& err,
	const rule_e rule,
	const error_e error,
	std::string&& message,
	const size_t token_number
);

[[nodiscard]] MatchError append_error(
	ParseResult&& err,
	const rule_e rule,
	const error_e error,
	std::string&& message,
	const size_t token_number
);

template <typename type_t>
[[nodiscard]] bool result_is(const ParseResult& res) noexcept
{
	return std::holds_alternative<type_t>(res);
}

[[nodiscard]] inline bool result_is_matched_rule(const ParseResult& res
) noexcept
{
	return std::holds_alternative<MatchedRule>(res);
}

[[nodiscard]] inline bool result_is_end_of_program(const ParseResult& res
) noexcept
{
	return std::holds_alternative<EndOfProgram>(res);
}

[[nodiscard]] inline bool result_is_unmatched_rule(const ParseResult& res
) noexcept
{
	return std::holds_alternative<UnmatchedRule>(res);
}

[[nodiscard]] inline bool result_is_match_error(const ParseResult& res) noexcept
{
	return std::holds_alternative<MatchError>(res);
}

// helper functions

template <typename result_t, typename... params_t>
[[nodiscard]] ParseResult make_parse_result(params_t&&...params)
{
	return detail::make_variant<ParseResult, result_t>(
		std::forward<params_t>(params)...
	);
}

template <typename... params_t>
[[nodiscard]] ParseResult make_matched_rule(params_t&&...params)
{
	return make_parse_result<MatchedRule>(std::forward<params_t>(params)...);
}

template <typename... params_t>
[[nodiscard]] ParseResult make_end_of_program(params_t&&...params)
{
	return make_parse_result<EndOfProgram>(std::forward<params_t>(params)...);
}

template <typename... params_t>
[[nodiscard]] ParseResult make_unmatched_rule(params_t&&...params)
{
	return make_parse_result<UnmatchedRule>(std::forward<params_t>(params)...);
}

template <typename... params_t>
[[nodiscard]] ParseResult make_match_error(params_t&&...params)
{
	return make_parse_result<MatchError>(std::forward<params_t>(params)...);
}

} // namespace parser
} // namespace ale
