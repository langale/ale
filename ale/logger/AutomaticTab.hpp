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

#include <optional>

#include <ale/logger/Logger.hpp>

namespace ale {
namespace logger {

#define WHITE "1"
#define GRAY "2"
#define RED "31"
#define GREEN "32"
#define YELLOW "33"
#define BLUE "34"
#define PURPLE "35"
#define CYAN "36"
#define LIGHT_GRAY "37"

#define COLOR(c) "\033[m\033[1;" c "m"
#define DIM(c) "\033[m\033[2;" c "m"
#define ITALICS(c) "\033[m\033[3;" c "m"
#define BLINKING(c) "\033[m\033[6;" c "m"
#define HIGHLIGHT(c) "\033[m\033[7;" c "m"
#define END_COLOR "\033[0m"

template <typename callable_t>
struct AutomaticTab {
	AutomaticTab(
		std::string&& file_name,
		const std::string_view func_name,
		const size_t line_number,
		const std::optional<size_t> token_num,
		callable_t&& print
	) noexcept
		: source_file_name(std::move(file_name)),
		  function_name(func_name),
		  file_line_number(line_number),
		  token_number(token_num),
		  print_function(std::forward<callable_t>(print))
	{
		if (token_number) {
			print_function(
				ITALICS(CYAN) "({}::{} [{}]) Function {}" END_COLOR,
				source_file_name,
				file_line_number,
				*token_number,
				function_name
			);
		}
		else {
			print_function(
				ITALICS(CYAN) "({}::{}) Function {}" END_COLOR,
				source_file_name,
				file_line_number,
				function_name
			);
		}
		get_instance().push_tab();
	}
	AutomaticTab(const AutomaticTab&) noexcept = default;
	AutomaticTab(AutomaticTab&&) noexcept = default;
	~AutomaticTab() noexcept
	{
		get_instance().pop_tab();
		if (token_number) {
			print_function(
				DIM(CYAN) "({}::{} [{}]) Function {}" END_COLOR,
				source_file_name,
				file_line_number,
				*token_number,
				function_name
			);
		}
		else {
			print_function(
				DIM(CYAN) "({}::{}) Function {}" END_COLOR,
				source_file_name,
				file_line_number,
				function_name
			);
		}
	}

	AutomaticTab& operator= (const AutomaticTab&) noexcept = delete;
	AutomaticTab& operator= (AutomaticTab&&) noexcept = default;

	const std::string source_file_name;
	const std::string_view function_name;
	const size_t file_line_number;
	const std::optional<size_t> token_number;
	const callable_t print_function;
};

} // namespace logger
} // namespace ale
