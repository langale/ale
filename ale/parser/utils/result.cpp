/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/lluisalemanypuig/alelang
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

#if defined DEBUG
#include <cassert>
#endif
#include <string>

#include <ale/parser/utils/result.hpp>

namespace ale {
namespace parser {

match_error_t unexpected_end_of_program_error(
	const rule_t rule,
	const size_t line,
	const size_t token_number,
	const std::string_view diagnostic
)
{
	return match_error_t{
		.error = error_t::end_of_program,
		.rule = rule,
		.message = std::format(
			"Program ended unexpectedly before rule was completed.\n"
			"    Line number: {}\n"
			"    Token number: {}\n"
			"    Message: '{}'",
			line,
			token_number,
			diagnostic
		),
		.line = line,
		.token_number = token_number
	};
}

} // namespace parser
} // namespace ale
