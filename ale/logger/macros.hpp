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

#if defined ALE_LOGGING_MESSAGES

#include <ale/logger/Logger.hpp>
#include <ale/logger/AutomaticTab.hpp>

#define ALE_ENTER_PARSER_FUNCTION(func, i)                                     \
	ale::logger::CyanTab parser_tabulator_variable_do_not_use(                 \
		ale::logger::SourceLocation(                                           \
			std::source_location::current(), ALE_PROJECT_DIRECTORY             \
		),                                                                     \
		{i},                                                                   \
		[]<typename... args_t>(                                                \
			std::format_string<args_t...> fmt, args_t&&...args                 \
		)                                                                      \
		{                                                                      \
			func(fmt, std::forward<args_t>(args)...);                          \
		}                                                                      \
	)

#define ALE_ENTER_FUNCTION(func)                                               \
	ale::logger::GrayTab ale_tabulator_variable_do_not_use(                    \
		ale::logger::SourceLocation(                                           \
			std::source_location::current(), ALE_PROJECT_DIRECTORY             \
		),                                                                     \
		{},                                                                    \
		[]<typename... args_t>(                                                \
			std::format_string<args_t...> fmt, args_t&&...args                 \
		)                                                                      \
		{                                                                      \
			func(fmt, std::forward<args_t>(args)...);                          \
		}                                                                      \
	)

#define ALE_FUNC_LOCATION_NAME(func) func##loc

#define ALE_PRINT_LOC(func, fmt, ...)                                          \
	ALE_FUNC_LOCATION_NAME(func)(                                              \
		ale::logger::SourceLocation(                                           \
			std::source_location::current(), ALE_PROJECT_DIRECTORY             \
		),                                                                     \
		fmt __VA_OPT__(, ) __VA_ARGS__                                         \
	)

#else

#define ALE_ENTER_PARSER_FUNCTION(func, i)

#define ALE_ENTER_FUNCTION(func)

#define ALE_PRINT_LOC(func, fmt, ...)

#endif
