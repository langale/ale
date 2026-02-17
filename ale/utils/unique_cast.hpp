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

#include <memory>

namespace ale {
namespace utils {

// Thanks to: https://stackoverflow.com/a/26377517/12075306
template <typename convert_to_t, typename from_t, typename deleter_t>
std::unique_ptr<convert_to_t, deleter_t>
dynamic_unique_cast(std::unique_ptr<from_t, deleter_t>&& p)
{
	convert_to_t *cast = dynamic_cast<convert_to_t *>(p.get());
	if (cast != nullptr) {
		std::unique_ptr<convert_to_t, deleter_t> result(
			cast, std::move(p.get_deleter())
		);
		p.release();
		return result;
	}
	return std::unique_ptr<convert_to_t, deleter_t>(nullptr);
}

} // namespace utils
} // namespace ale
