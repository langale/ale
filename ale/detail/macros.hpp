/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *      https://github.com/LAL-project/linear-arrangement-library.git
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
 *     https://github.com/lluisalemanypuig/alelang
 *
 ********************************************************************/

#pragma once

// C++ includes
#include <cstdint>

namespace ale {
namespace detail {

#define UNIMPLEMENTED								\
	error()											\
		<< "Error ("								\
		<< __PRETTY_FUNCTION__ << '/' << __LINE__	\
		<< ") : Unimplemented\n"

template <typename T>
[[nodiscard]] double to_double(const T& x) noexcept
{ return static_cast<double>(x); }

template <typename T>
[[nodiscard]] uint64_t to_uint64(const T& x) noexcept
{ return static_cast<uint64_t>(x); }

template <typename T>
[[nodiscard]] int64_t to_int64(const T& x) noexcept
{ return static_cast<int64_t>(x); }

} // -- namespace detail
} // -- namespace ale
