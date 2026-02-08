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

#if defined DEBUG
#include <cassert>
#endif
#include <vector>
#include <string>

#include <ale/lexer/token_type_enum.hpp>

namespace ale {
namespace lexer {

/**
 * @brief The indexer class
 *
 * A type-safe container of an unsigned integer value.
 */
struct Indexer {
	/// Constructor.
	Indexer(const size_t v) noexcept
		: m_index(v)
	{ }
	/// Dereference operator.
	[[nodiscard]] size_t operator* () const noexcept
	{
		return m_index;
	}
	/// Index.
	size_t m_index;
};

/// Indexer for tokens (strings)
struct Token : Indexer { };
/// Indexer for token types (@ref ale::lexer::token_type)
struct TokenType : Indexer { };
/// Indexer for line numbers
struct LineNum : Indexer { };

/**
 * @brief Is type @e T an indexer type?
 * @tparam T Type.
 */
template <typename T>
concept Indexer_c = std::is_base_of_v<Indexer, T>;

/**
 * @brief The token_vector class
 */
class TokenVector {
public:

	/* MODIFIERS */

	/// Adds a token and its type.
	void add_token(std::string&& s, const token_type_e& tt, const size_t l)
	{
		m_tokens.push_back(std::move(s));
		m_token_types.push_back(tt);
		m_line_numbers.push_back(l);
	}

	/* GETTERS */

	/**
	 * @brief Access operator.
	 * @tparam Ind_t Type of the indexer @e i.
	 * @param i Index to an array of data.
	 */
	template <Indexer_c Ind_t>
	[[nodiscard]] const auto& operator[] (const Ind_t& i) const noexcept
	{
#if defined DEBUG
		assert(m_tokens.size() == m_token_types.size());
		assert(m_token_types.size() == m_line_numbers.size());
		assert(*i < m_tokens.size());
#endif

		if constexpr (std::is_same_v<Ind_t, Token>) {
			return m_tokens[*i];
		}
		else if constexpr (std::is_same_v<Ind_t, TokenType>) {
			return m_token_types[*i];
		}
		else if constexpr (std::is_same_v<Ind_t, LineNum>) {
			return m_line_numbers[*i];
		}
		else {
			static_assert(false);
		}
	}

	/**
	 * @brief Access operator.
	 * @tparam ind_t Type of the indexer @e i.
	 * @param i Index to an array of data.
	 */
	template <Indexer_c ind_t>
	[[nodiscard]] auto& operator[] (const ind_t& i) noexcept
	{
#if defined DEBUG
		assert(m_tokens.size() == m_token_types.size());
		assert(m_token_types.size() == m_line_numbers.size());
		assert(*i < m_tokens.size());
#endif

		if constexpr (std::is_same_v<ind_t, Token>) {
			return m_tokens[*i];
		}
		else if constexpr (std::is_same_v<ind_t, TokenType>) {
			return m_token_types[*i];
		}
		else if constexpr (std::is_same_v<ind_t, LineNum>) {
			return m_line_numbers[*i];
		}
		else {
			static_assert(false);
		}
	}

	/// The number of tokens in this object.
	[[nodiscard]] size_t get_num_tokens() const noexcept
	{
		return m_tokens.size();
	}

	/// Returns the size of the elements referenced by @e I.
	template <Indexer_c ind_t>
	[[nodiscard]] size_t size() const noexcept
	{
		if constexpr (std::is_same_v<ind_t, Token>) {
			return m_tokens.size();
		}
		else if constexpr (std::is_same_v<ind_t, TokenType>) {
			return m_token_types.size();
		}
		else if constexpr (std::is_same_v<ind_t, LineNum>) {
			return m_line_numbers.size();
		}
		else {
			static_assert(false);
		}
	}

private:

	/// The line number of each character in @ref m_all_chars.
	std::vector<size_t> m_line_numbers;
	/// All the tokens extracted from @ref m_all_chars.
	std::vector<std::string> m_tokens;
	/// The token type of each token in @ref m_tokens.
	std::vector<token_type_e> m_token_types;
};

} // namespace lexer
} // namespace ale
