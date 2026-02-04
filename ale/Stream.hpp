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
class Stream {
public:

	/// Constructor
	Stream(
		const bool state_os,
		const bool state_fos,
		const bool use_os,
		std::ostream& os,
		std::ofstream& fos
	) noexcept
		: m_use_tos(use_os),
		  m_enabled_tos(state_os),
		  m_enabled_fos(state_fos),
		  m_tos(os),
		  m_fos(fos)
	{ }

	Stream() = delete;
	Stream(const Stream&) = delete;
	Stream(Stream&&) = delete;
	Stream& operator= (const Stream&) = delete;
	Stream& operator= (Stream&&) = delete;

	/// Destructor
	inline ~Stream() noexcept
	{
		flush();
	}

	template <typename T>
	inline Stream& operator<< (const T& t) noexcept
	{
		if (m_use_tos and m_enabled_tos) {
			m_tos << t;
		}
		if (not m_use_tos and m_enabled_fos) {
			m_fos << t;
		}
		return *this;
	}

	/// Flush the steam into its output
	template <bool force = false>
	void flush() noexcept
	{
		if constexpr (force) {
			m_tos.flush();
			m_fos.flush();
		}
		else {
			if (m_use_tos and m_enabled_tos) {
				m_tos.flush();
			}
			if (not m_use_tos and m_enabled_fos) {
				m_fos.flush();
			}
		}
	}

	[[nodiscard]] inline std::ostream& tout() noexcept
	{
		return m_tos;
	}
	[[nodiscard]] inline std::ofstream& fout() noexcept
	{
		return m_fos;
	}

	inline void use_terminal() noexcept
	{
		m_use_tos = true;
	}
	inline void use_file() noexcept
	{
		m_use_tos = false;
	}
	inline void set_terminal_state(const bool v) noexcept
	{
		m_enabled_tos = v;
	}
	inline void set_file_state(const bool v) noexcept
	{
		m_enabled_fos = v;
	}

private:

	/// What stream should we use?
	bool m_use_tos;
	/// Is the @ref m_tos stream enabled?
	bool m_enabled_tos;
	/// Is the @ref m_fos stream enabled?
	bool m_enabled_fos;
	/// Reference to the actual (terminal) output stream.
	std::ostream& m_tos;
	/// Reference to the actual (file) output stream.
	std::ofstream& m_fos;
};

} // namespace ale
