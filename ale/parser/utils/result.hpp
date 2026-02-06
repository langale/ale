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
#include <format>
#include <vector>

#include <ale/ast/Node.hpp>
#include <ale/lexer/token_type.hpp>
#include <ale/parser/utils/error_type.hpp>
#include <ale/parser/utils/rule_type.hpp>

namespace ale {
namespace parser {

/// The type of result after trying to match a rule.
struct Result { };

/// A rule was matched successfully and a node is returned.
// TODO: Rename this class to 'MatchedRule'
struct MatchedNode : public Result {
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
struct UnmatchedRule : public Result { };

/// The end of the set of tokens was reached.
struct EndOfProgram : public Result { };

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
struct MatchError : public Result {
	std::vector<rule_t> rules;
	std::vector<error_t> errors;
	std::vector<std::string> messages;
	std::vector<std::size_t> program_token_numbers;
};

/// Result of trying to match a certain rule in the grammar.
using result =
	std::variant<MatchedNode, EndOfProgram, UnmatchedRule, MatchError>;

[[nodiscard]] MatchError unexpected_end_of_program_error(
	const rule_t rule,
	const std::string_view diagnostic,
	const lexer::token_type_t token,
	const size_t line,
	const size_t token_number
);

[[nodiscard]] MatchError append_error(
	MatchError&& err,
	const rule_t rule,
	const error_t error,
	std::string&& message,
	const size_t token_number
);

[[nodiscard]] MatchError append_error(
	result&& err,
	const rule_t rule,
	const error_t error,
	std::string&& message,
	const size_t token_number
);

template <typename T>
[[nodiscard]] static inline bool result_is(const result& res) noexcept
{
	return std::holds_alternative<T>(res);
}

[[nodiscard]] static inline bool result_is_matched_node(const result& res
) noexcept
{
	return std::holds_alternative<MatchedNode>(res);
}

[[nodiscard]] static inline bool result_is_end_of_program(const result& res
) noexcept
{
	return std::holds_alternative<EndOfProgram>(res);
}

[[nodiscard]] static inline bool result_is_unmatched_rule(const result& res
) noexcept
{
	return std::holds_alternative<UnmatchedRule>(res);
}

[[nodiscard]] static inline bool result_is_match_error(const result& res
) noexcept
{
	return std::holds_alternative<MatchError>(res);
}

} // namespace parser
} // namespace ale
