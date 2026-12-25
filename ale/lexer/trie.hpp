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

#include <array>
#include <string_view>
#include <optional>

#include <ale/lexer/utils/token-type-enum.hpp>

namespace ale {
namespace lexer {

static constexpr std::size_t MAX_NUM_CHILDREN = 256;

template <const auto& tokens>
class Trie {
private:

	struct Node {
		std::array<std::size_t, MAX_NUM_CHILDREN> children{};
		std::optional<token_type_e> token;
	};

	[[nodiscard]] static consteval std::size_t max_nodes()
	{
		std::size_t count = 1;
		for (const auto& [_, spelling] : tokens) {
			count += spelling.size();
		}
		return count;
	}

	[[nodiscard]] static consteval std::size_t first_invalid_token()
	{
		for (std::size_t i = 0; i < tokens.size(); ++i) {
			if (tokens[i].second.empty()) {
				return i;
			}
			for (std::size_t j = i + 1; j < tokens.size(); ++j) {
				if (tokens[i].second == tokens[j].second &&
					tokens[i].first != tokens[j].first) {
					return i;
				}
			}
		}
		return tokens.size();
	}

public:

	consteval Trie()
	{
		static_assert(
			first_invalid_token() == tokens.size(),
			"Trie spellings must be non-empty and unambiguous"
		);

		std::size_t next_node_index = 1;
		for (const auto& [token, spelling] : tokens) {

			std::size_t node_index = 0;
			for (const char character : spelling) {

				const auto byte = static_cast<unsigned char>(character);
				std::size_t& child = m_nodes[node_index].children[byte];
				if (child == 0) {
					child = next_node_index;
					++next_node_index;
				}
				node_index = child;
			}

			m_nodes[node_index].token = token;
		}
	}

	[[nodiscard]] constexpr std::optional<token_type_e>
	accepts(const std::string_view s) const noexcept
	{
		std::size_t node_index = 0;
		std::optional<token_type_e> match;

		for (const char character : s) {
			const auto byte = static_cast<unsigned char>(character);
			const std::size_t child = m_nodes[node_index].children[byte];
			if (child == 0) {
				break;
			}
			node_index = child;
			if (m_nodes[node_index].token) {
				match = m_nodes[node_index].token;
			}
		}
		return match;
	}

private:

	static constexpr std::size_t node_capacity = max_nodes();
	std::array<Node, node_capacity> m_nodes{};
};

} // namespace lexer
} // namespace ale
