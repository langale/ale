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

#include <string>

#include <ale/lexer/utils/token-type-enum.hpp>
#include <ale/parser/utils/parse-result.hpp>
#include <ale/parser/utils/rule-enum.hpp>

#include <ale/lexer/utils/token-type-to-string.hpp>

namespace ale {
namespace parser {

MatchError unexpected_end_of_program_error(
	const rule_e rule,
	const std::string_view diagnostic,
	const lexer::token_type_e token,
	const size_t line,
	const size_t token_number
)
{
	return MatchError{
		.rules = {rule},
		.errors = {error_e::Unexpected_End_Of_Program},
		.messages = {std::format(
			"Program ended unexpectedly before rule was completed.\n"
			"    Token:        {}\n"
			"    Line number:  {}\n"
			"    Token number: {}\n"
			"    Message:      {}",
			line,
			token_number,
			token,
			diagnostic
		)},
		.program_token_numbers = {token_number}
	};
}

MatchError append_error(
	MatchError&& err,
	const rule_e rule,
	const error_e error,
	std::string&& message,
	const size_t token_number
)
{
	err.rules.push_back(rule);
	err.errors.push_back(error);
	err.messages.push_back(std::move(message));
	err.program_token_numbers.push_back(token_number);
	return err;
}

MatchError append_error(
	ParseResult&& err,
	const rule_e rule,
	const error_e error,
	std::string&& message,
	const size_t token_number
)
{
	if (result_is_match_error(err)) {
		return append_error(
			std::get<MatchError>(std::move(err)),
			rule,
			error,
			std::move(message),
			token_number
		);
	}
	if (result_is_end_of_program(err)) {
		const EndOfProgram end_of_program =
			std::get<EndOfProgram>(std::move(err));
		return MatchError{
			.rules = {end_of_program.rule, rule},
			.errors = {error_e::Unexpected_End_Of_Program, error},
			.messages = {"Unexpected end of program.", std::move(message)},
			.program_token_numbers = {token_number, token_number}
		};
	}
	return MatchError{};
}

} // namespace parser
} // namespace ale
