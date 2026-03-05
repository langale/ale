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

#if defined DEBUG
#include <cassert>
#endif
#include <vector>
#include <string>

#include <ale/utils/binary_nodes/sequence_node/SequenceNodeIterator.hpp>
#include <ale/detail/macros.hpp>

namespace ale {
namespace utils {

SequenceNodeIterator::SequenceNodeIterator(
	std::vector<int64_t>&& first_indices, std::vector<int64_t>&& last_indices
) noexcept
	: m_reached_end(false),
	  m_first_indices(std::move(first_indices)),
	  m_current_indices(m_first_indices),
	  m_last_indices(std::move(last_indices))
{ }

size_t SequenceNodeIterator::size() const noexcept
{
	size_t s = 1;
	for (size_t i = 0; i < m_first_indices.size(); ++i) {
		const int64_t diff = m_last_indices[i] - m_first_indices[i];
#if defined DEBUG
		assert(diff >= 0);
#endif
		s *= detail::to_uint64(diff);
	}
	return s;
}

void SequenceNodeIterator::next_indices() noexcept
{
	size_t i = 0;
	if (m_current_indices[i] < m_last_indices[i]) {
		++m_current_indices[i];
		return;
	}

	while (i < m_current_indices.size() and
		   m_current_indices[i] == m_last_indices[i]) {
		m_current_indices[i] = m_first_indices[i];
		++i;
	}

	if (i == m_current_indices.size()) {
		m_reached_end = true;
		return;
	}

	++m_current_indices[i];
}

} // namespace utils
} // namespace ale
