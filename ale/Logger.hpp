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

#include <iostream>
#include <print>

#include <ale/Stream.hpp>

namespace ale {
namespace logger {

#define ERROR_LOCATION                                                         \
	"Error (" << __PRETTY_FUNCTION__ << ", " << __LINE__ << "):   "
#define WARNING_LOCATION                                                       \
	"Warning (" << __PRETTY_FUNCTION__ << ", " << __LINE__ << "): "

/**
 * @brief Logger class.
 *
 * A singleton class to log messages to output and error streams.
 */
class Logger {
public:

	[[nodiscard]] static inline Logger& get_instance() noexcept
	{
		static Logger instance;
		return instance;
	}

	Logger(const Logger&) = delete;
	Logger(Logger&&) = delete;
	Logger& operator= (const Logger&) = delete;
	Logger& operator= (Logger&&) = delete;
	~Logger() = default;

	[[nodiscard]] Stream& sout() noexcept
	{
		return m_out;
	}
	[[nodiscard]] std::ostream& out() noexcept
	{
		return m_out.out();
	}

	[[nodiscard]] Stream& serr() noexcept
	{
		return m_err;
	}
	[[nodiscard]] std::ostream& err() noexcept
	{
		return m_err.out();
	}

	void force_flush() noexcept
	{
		m_err.flush<true>();
		m_out.flush<true>();
	}

	void disable_terminal() noexcept
	{
		set_terminal_output_state(false);
		set_terminal_error_state(false);
	}
	void disable_file() noexcept
	{
		set_file_output_state(false);
		set_file_error_state(false);
	}
	void disable_all() noexcept
	{
		disable_terminal();
		disable_file();
	}

	void use_terminal_output() noexcept
	{
		m_out.use_terminal();
		set_terminal_output_state(true);
		set_file_output_state(false);
	}
	void use_file_output() noexcept
	{
		m_out.use_file();
		set_terminal_output_state(false);
		set_file_output_state(true);
	}

	void set_terminal_output_state(const bool v) noexcept
	{
		m_out.set_terminal_state(v);
	}
	void set_file_output_state(const bool v) noexcept
	{
		m_out.set_file_state(v);
	}

	void use_terminal_error() noexcept
	{
		m_err.use_terminal();
		set_terminal_error_state(true);
		set_file_error_state(false);
	}
	void use_file_error() noexcept
	{
		m_err.use_file();
		set_terminal_error_state(false);
		set_file_error_state(true);
	}

	void set_terminal_error_state(const bool v) noexcept
	{
		m_err.set_terminal_state(v);
	}
	void set_file_error_state(const bool v) noexcept
	{
		m_err.set_file_state(v);
	}

	void use_terminal_only() noexcept
	{
		use_terminal_output();
		use_terminal_error();
	}
	void use_file_only() noexcept
	{
		use_file_output();
		use_file_error();
	}

	void open_file_output(const std::string& name) noexcept
	{
		if (m_out.fout().is_open()) {
			m_out.fout().close();
		}
		m_out.fout().open(name);
	}
	void open_file_error(const std::string& name) noexcept
	{
		if (m_err.fout().is_open()) {
			m_err.fout().close();
		}
		m_err.fout().open(name);
	}

	void push_tab(const std::string& add = "|   ")
	{
		m_tab += add;
	}
	void pop_tab()
	{
		m_tab = m_tab.substr(0, m_tab.length() - 4);
	}
	[[nodiscard]] size_t tab_depth() const noexcept
	{
		return m_tab.size() / 4;
	}
	[[nodiscard]] const std::string& tab() const noexcept
	{
		return m_tab;
	}

private:

	/// Constructor
	Logger() noexcept
		: m_out(false, false, false, std::cout, m_fout),
		  m_err(false, false, false, std::cerr, m_ferr)
	{
		use_terminal_only();
	}

private:

	std::string m_tab;

	std::ofstream m_fout;
	std::ofstream m_ferr;

	Stream m_out;
	Stream m_err;
};

[[nodiscard]] inline Stream& output() noexcept
{
	return Logger::get_instance().sout();
}

[[nodiscard]] inline Logger& get_instance() noexcept
{
	return Logger::get_instance();
}

template <typename... Args>
void print(std::format_string<Args...> fmt, Args&&...args)
{
	auto& l = logger::get_instance();
	std::print(l.out(), "{}", l.tab());
	std::print(l.out(), fmt, std::forward<Args>(args)...);
}

template <typename... Args>
void println(std::format_string<Args...> fmt, Args&&...args)
{
	auto& l = logger::get_instance();
	std::print(l.out(), "{}", l.tab());
	std::println(l.out(), fmt, std::forward<Args>(args)...);
}

template <typename... Args>
void printerr(std::format_string<Args...> fmt, Args&&...args)
{
	auto& l = logger::get_instance();
	std::print(l.err(), "{}", l.tab());
	std::print(l.err(), fmt, std::forward<Args>(args)...);
}

template <typename... Args>
void printlnerr(std::format_string<Args...> fmt, Args&&...args)
{
	auto& l = logger::get_instance();
	std::print(l.err(), "{}", l.tab());
	std::println(l.err(), fmt, std::forward<Args>(args)...);
}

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

template <typename Callable_t>
struct AutomaticTab {
	AutomaticTab(
		const std::string_view func_name,
		const size_t l,
		const size_t token_num,
		Callable_t print
	) noexcept
		: function_name(func_name),
		  file_line(l),
		  token_number(token_num),
		  print_function(print)
	{
		print_function(
			ITALICS(
				CYAN
			) "Entering function '{}', line {}, from token {}" END_COLOR,
			function_name,
			file_line,
			token_number
		);
		get_instance().push_tab();
	}
	AutomaticTab(const AutomaticTab&) noexcept = default;
	AutomaticTab(AutomaticTab&&) noexcept = default;
	~AutomaticTab() noexcept
	{
		get_instance().pop_tab();
		print_function(
			DIM(CYAN) "Leaving function {}, started at line {}" END_COLOR,
			function_name,
			file_line
		);
	}

	const std::string_view function_name;
	const size_t file_line;
	const size_t token_number;
	const Callable_t print_function;
};

} // namespace logger
} // namespace ale

#define ALE_ENTER_FUNCTION(func, i)                                            \
	ale::logger::AutomaticTab ale_tabulator_variable_do_not_use(               \
		__PRETTY_FUNCTION__,                                                   \
		__LINE__,                                                              \
		i,                                                                     \
		[]<typename... T0>(std::format_string<T0...> fmt, T0&&...args)         \
		{                                                                      \
			func(fmt, std::forward<T0>(args)...);                              \
		}                                                                      \
	)
