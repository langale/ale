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
#include <iostream>
#include <print>

#include <ale/logger/Stream.hpp>

namespace ale {
namespace logger {

/**
 * @brief Logger class.
 *
 * A singleton class to log messages to output and error streams.
 */
class Logger {
public:

	[[nodiscard]] static Logger& get_instance() noexcept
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

[[nodiscard]] inline Logger& get_instance() noexcept
{
	return Logger::get_instance();
}

template <typename... args_t>
void print(std::format_string<args_t...> fmt, args_t&&...args)
{
	auto& l = get_instance();
	std::print(l.out(), "{}", l.tab());
	std::print(l.out(), fmt, std::forward<args_t>(args)...);
}

template <typename... args_t>
void println(std::format_string<args_t...> fmt, args_t&&...args)
{
	auto& l = get_instance();
	std::print(l.out(), "{}", l.tab());
	std::println(l.out(), fmt, std::forward<args_t>(args)...);
}

template <typename... args_t>
void printerr(std::format_string<args_t...> fmt, args_t&&...args)
{
	auto& l = get_instance();
	std::print(l.err(), "{}", l.tab());
	std::print(l.err(), fmt, std::forward<args_t>(args)...);
}

template <typename... args_t>
void printlnerr(std::format_string<args_t...> fmt, args_t&&...args)
{
	auto& l = get_instance();
	std::print(l.err(), "{}", l.tab());
	std::println(l.err(), fmt, std::forward<args_t>(args)...);
}

template <typename... args_t>
void printloc(
	const std::source_location loc,
	std::format_string<args_t...> fmt,
	args_t&&...args
)
{
	auto& l = get_instance();
	const auto filename =
		std::filesystem::relative(loc.file_name(), ALE_PROJECT_DIRECTORY)
			.string();

	std::print(l.out(), "{}({}::{}) ", l.tab(), filename, loc.line());
	std::print(l.out(), fmt, std::forward<args_t>(args)...);
}

template <typename... args_t>
void printlnloc(
	const std::source_location loc,
	std::format_string<args_t...> fmt,
	args_t&&...args
)
{
	auto& l = get_instance();
	const auto filename =
		std::filesystem::relative(loc.file_name(), ALE_PROJECT_DIRECTORY)
			.string();

	std::print(l.out(), "{}({}::{}) ", l.tab(), filename, loc.line());
	std::println(l.out(), fmt, std::forward<args_t>(args)...);
}

template <typename... args_t>
void printerrloc(
	const std::source_location loc,
	std::format_string<args_t...> fmt,
	args_t&&...args
)
{
	auto& l = get_instance();
	const auto filename =
		std::filesystem::relative(loc.file_name(), ALE_PROJECT_DIRECTORY)
			.string();

	std::print(l.err(), "{}({}::{}) ", l.tab(), filename, loc.line());
	std::print(l.err(), fmt, std::forward<args_t>(args)...);
}

template <typename... args_t>
void printlnerrloc(
	const std::source_location loc,
	std::format_string<args_t...> fmt,
	args_t&&...args
)
{
	auto& l = get_instance();
	const auto filename =
		std::filesystem::relative(loc.file_name(), ALE_PROJECT_DIRECTORY)
			.string();

	std::print(l.err(), "{}({}::{}) ", l.tab(), filename, loc.line());
	std::println(l.err(), fmt, std::forward<args_t>(args)...);
}

} // namespace logger
} // namespace ale
