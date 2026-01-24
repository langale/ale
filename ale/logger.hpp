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

#pragma once

// C++ includes
#include <iostream>
#include <fstream>
#include <ostream>

namespace ale {

#define ERROR_LOCATION                                                         \
	"Error (" << __PRETTY_FUNCTION__ << ", " << __LINE__ << "): "
#define WARNING_LOCATION                                                       \
	"Warning (" << __PRETTY_FUNCTION__ << ", " << __LINE__ << "): "

/**
 * @brief Stream class.
 *
 * A helper class for @ref logger to be able to more easily log messages to
 * different streams.
 */
class stream {
public:

	/// Constructor
	stream(
		const bool& state_os,
		const bool& state_fos,
		const bool& use_os,
		std::ostream& os,
		std::ofstream& fos
	) noexcept
		: m_state_os(state_os),
		  m_state_fos(state_fos),
		  m_use_os(use_os),
		  m_os(os),
		  m_fos(fos)
	{ }

	/// Destructor
	inline ~stream() noexcept
	{
		flush();
	}

	template <typename T>
	inline stream& operator<< (const T& t) noexcept
	{
		if (m_use_os and m_state_os) {
			m_os << t;
		}
		if (not m_use_os and m_state_fos) {
			m_fos << t;
		}
		return *this;
	}

	/// Flush the steam into its output
	void flush() noexcept
	{
		if (m_use_os and m_state_os) {
			m_os.flush();
		}
		if (not m_use_os and m_state_fos) {
			m_fos.flush();
		}
	}

private:

	/// Is the @ref m_os stream enabled?
	const bool& m_state_os;
	/// Is the @ref m_fos stream enabled?
	const bool& m_state_fos;
	/// What stream should we use?
	const bool& m_use_os;
	/// Reference to the actual (terminal) output stream.
	std::ostream& m_os;
	/// Reference to the actual (file) output stream.
	std::ofstream& m_fos;
};

/**
 * @brief Logger class.
 *
 * A singleton class to log messages to output and error streams.
 */
class logger {
public:

	/// Returns the only instance that can exist for this class.
	static logger& get_instance() noexcept
	{
		static logger instance;
		return instance;
	}

	logger(const logger&) = delete;
	logger& operator= (const logger&) = delete;

	/// Returns a reference to @ref m_cout.
	stream& out() noexcept
	{
		return m_cout;
	}
	/// Returns a reference to @ref m_cerr.
	stream& err() noexcept
	{
		return m_cerr;
	}

	void force_flush() noexcept
	{
		m_cerr.flush();
		m_ferr.flush();
		m_cout.flush();
		m_fout.flush();
	}

	/**
	 * @brief Configure the state of the logger.
	 * @param state_terminal_out Set the state of the terminal output stream.
	 * @param state_terminal_err Set the state of the terminal error output stream.
	 * @param state_file_out Set the state of the file output stream.
	 * @param state_file_err Set the state of the file error output stream.
	 * @param use_terminal_out Use terminal output instead of file output.
	 * @param use_terminal_err Use terminal error output instead of file error output.
	 */
	void configure(
		bool state_terminal_out,
		bool state_terminal_err,
		bool state_file_out,
		bool state_file_err,
		bool use_terminal_out,
		bool use_terminal_err
	) noexcept
	{
		m_state_out = state_terminal_out;
		m_state_err = state_terminal_err;
		m_state_fout = state_file_out;
		m_state_ferr = state_file_err;
		m_use_terminal_out = use_terminal_out;
		m_use_terminal_err = use_terminal_err;
	}

	/// Disable all streams.
	void disable_all() noexcept
	{
		configure(false, false, false, false, false, false);
	}

	/// Configure this logger to use a terminal stream.
	void use_terminal_stream() noexcept
	{
		configure(true, true, false, false, true, true);
	}
	/// Set the state of the terminal output.
	void configure_terminal_output(bool s) noexcept
	{
		m_state_out = s;
	}
	/// Set the state of the terminal error.
	void configure_terminal_error(bool s) noexcept
	{
		m_state_err = s;
	}

	/// Configure this logger to use a terminal stream.
	void use_file_stream() noexcept
	{
		configure(false, false, true, true, false, false);
	}
	/// Set the state of the file output.
	void configure_file_output(bool s) noexcept
	{
		m_state_fout = s;
	}
	/// Set the state of the file error.
	void configure_file_error(bool s) noexcept
	{
		m_state_ferr = s;
	}

	/// Initializes file output stream @ref m_fout.
	void open_file_output(const std::string& name) noexcept
	{
		if (m_fout.is_open()) {
			m_fout.close();
		}
		m_fout.open(name);
	}
	/// Initializes file output stream @ref m_fout.
	void open_file_error(const std::string& name) noexcept
	{
		if (m_ferr.is_open()) {
			m_ferr.close();
		}
		m_ferr.open(name);
	}

private:

	/// Constructor
	logger() noexcept
		: m_cout(
			  m_state_out, m_state_fout, m_use_terminal_out, std::cout, m_fout
		  ),
		  m_cerr(
			  m_state_err, m_state_ferr, m_use_terminal_err, std::cerr, m_ferr
		  )
	{
		use_terminal_stream();
	}

private:

	/// Is m_cout enabled?
	bool m_state_out;
	/// Is m_cerr enabled?
	bool m_state_err;

	/// Is m_cout enabled?
	bool m_state_fout;
	/// Is m_cerr enabled?
	bool m_state_ferr;

	/// Should terminal output be used instead of file output?
	bool m_use_terminal_out;
	/// Should terminal error output be used instead of file error output?
	bool m_use_terminal_err;

	/// File terminal output.
	std::ofstream m_fout;
	/// File error output.
	std::ofstream m_ferr;

	/// terminal output stream.
	stream m_cout;
	/// terminal error stream.
	stream m_cerr;
};

/// Shortcut to get the output stream of @ref logger.
[[nodiscard]] inline stream& output() noexcept
{
	return logger::get_instance().out();
}
/// Shortcut to get the error stream of @ref logger.
[[nodiscard]] inline stream& error() noexcept
{
	return logger::get_instance().err();
}

} // namespace ale
