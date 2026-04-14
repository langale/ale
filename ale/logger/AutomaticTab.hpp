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

#include <source_location>
#include <filesystem>
#include <optional>
#include <string>

#include <ale/logger/colors.hpp>

#define TAB_NAME(name) name##Tab

#define GENERIC_TAB(name, color)                                               \
	template <typename callable_t>                                             \
	struct TAB_NAME(name) {                                                    \
		TAB_NAME(name)(                                                        \
			const std::source_location loc,                                    \
			const std::optional<size_t> token_num,                             \
			callable_t&& print                                                 \
		) noexcept                                                             \
			: source_file_name(                                                \
				  std::filesystem::relative(                                   \
					  loc.file_name(), PROJECT_DIRECTORY                       \
				  )                                                            \
					  .string()                                                \
			  ),                                                               \
			  function_name(loc.function_name()),                              \
			  file_line_number(loc.line()),                                    \
			  token_number(token_num),                                         \
			  print_function(std::forward<callable_t>(print))                  \
		{                                                                      \
			if (token_number) {                                                \
				print_function(                                                \
					ITALICS(color) "({}::{} [{}]) Function {}" END_COLOR,      \
					source_file_name,                                          \
					file_line_number,                                          \
					*token_number,                                             \
					function_name                                              \
				);                                                             \
			}                                                                  \
			else {                                                             \
				print_function(                                                \
					ITALICS(color) "({}::{}) Function {}" END_COLOR,           \
					source_file_name,                                          \
					file_line_number,                                          \
					function_name                                              \
				);                                                             \
			}                                                                  \
			get_instance().push_tab();                                         \
		}                                                                      \
		TAB_NAME(name)(const TAB_NAME(name) &) noexcept = default;             \
		TAB_NAME(name)(TAB_NAME(name) &&) noexcept = default;                  \
		~TAB_NAME(name)() noexcept                                             \
		{                                                                      \
			get_instance().pop_tab();                                          \
			if (token_number) {                                                \
				print_function(                                                \
					DIM(color) "({}::{} [{}]) Function {}" END_COLOR,          \
					source_file_name,                                          \
					file_line_number,                                          \
					*token_number,                                             \
					function_name                                              \
				);                                                             \
			}                                                                  \
			else {                                                             \
				print_function(                                                \
					DIM(color) "({}::{}) Function {}" END_COLOR,               \
					source_file_name,                                          \
					file_line_number,                                          \
					function_name                                              \
				);                                                             \
			}                                                                  \
		}                                                                      \
                                                                               \
		TAB_NAME(name) & operator= (const TAB_NAME(name) &) noexcept = delete; \
		TAB_NAME(name) & operator= (TAB_NAME(name) &&) noexcept = default;     \
                                                                               \
		const std::string source_file_name;                                    \
		const std::string function_name;                                       \
		const size_t file_line_number;                                         \
		const std::optional<size_t> token_number;                              \
		const callable_t print_function;                                       \
	}

namespace ale {
namespace logger {

/// GrayTab
GENERIC_TAB(Gray, GRAY);
/// CyanTab
GENERIC_TAB(Cyan, CYAN);
/// RedTab
GENERIC_TAB(Red, RED);
/// GreenTab
GENERIC_TAB(Green, GREEN);
/// YellowTab
GENERIC_TAB(Yellow, YELLOW);
/// PurpleTab
GENERIC_TAB(Purple, YELLOW);

} // namespace logger
} // namespace ale
