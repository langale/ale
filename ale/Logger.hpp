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

#include <ale/Stream.hpp>

namespace ale {

#define ERROR_LOCATION                                                         \
	"Error (" << __PRETTY_FUNCTION__ << ", " << __LINE__ << "): "
#define WARNING_LOCATION                                                       \
	"Warning (" << __PRETTY_FUNCTION__ << ", " << __LINE__ << "): "

/**
 * @brief Logger class.
 *
 * A singleton class to log messages to output and error streams.
 */
class Logger {
public:

	/// Returns the only instance that can exist for this class.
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

	/// Returns a reference to @ref m_cout.
	[[nodiscard]] Stream& out() noexcept
	{
		return m_out;
	}
	/// Returns a reference to @ref m_cerr.
	[[nodiscard]] Stream& err() noexcept
	{
		return m_err;
	}

	void force_flush() noexcept
	{
		m_err.flush<true>();
		m_out.flush<true>();
	}

	/// Disable all streams.
	void disable_all() noexcept
	{
		m_out.set_terminal_state(false);
		m_out.set_file_state(false);
		m_err.set_terminal_state(false);
		m_err.set_file_state(false);
	}

	void use_terminal_output() noexcept
	{
		m_out.use_terminal();
	}
	void set_terminal_output_state(const bool v) noexcept
	{
		m_out.set_terminal_state(v);
	}
	void use_file_output() noexcept
	{
		m_out.use_file();
	}
	void set_file_output_state(const bool v) noexcept
	{
		m_out.set_file_state(v);
	}
	void use_terminal_error() noexcept
	{
		m_err.use_terminal();
	}
	void set_terminal_error_state(const bool v) noexcept
	{
		m_err.set_terminal_state(v);
	}
	void use_file_error() noexcept
	{
		m_err.use_file();
	}
	void set_file_error_state(const bool v) noexcept
	{
		m_err.set_file_state(v);
	}

	void use_terminal_output_only() noexcept
	{
		use_terminal_output();
		set_terminal_output_state(true);
		set_file_output_state(false);
	}
	void use_terminal_error_only() noexcept
	{
		use_terminal_error();
		set_terminal_error_state(true);
		set_file_error_state(false);
	}
	void use_terminal_only() noexcept
	{
		use_terminal_output_only();
		use_terminal_error_only();
	}

	void use_file_output_only() noexcept
	{
		use_file_output();
		set_terminal_output_state(false);
		set_file_output_state(true);
	}
	void use_file_error_only() noexcept
	{
		use_file_error();
		set_terminal_error_state(false);
		set_file_error_state(true);
	}
	void use_file_only() noexcept
	{
		use_file_output_only();
		use_file_error_only();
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

private:

	/// Constructor
	Logger() noexcept
		: m_out(true, false, true, std::cout, m_fout),
		  m_err(true, false, true, std::cerr, m_ferr)
	{
		use_terminal_only();
	}

private:

	std::ofstream m_fout;
	std::ofstream m_ferr;

	/// output stream.
	Stream m_out;
	/// error stream.
	Stream m_err;
};

/// Shortcut to get the output stream of @ref logger.
[[nodiscard]] static inline Stream& output() noexcept
{
	return Logger::get_instance().out();
}

/// Shortcut to get the error stream of @ref logger.
[[nodiscard]] static inline Stream& error() noexcept
{
	return Logger::get_instance().err();
}

} // namespace ale
