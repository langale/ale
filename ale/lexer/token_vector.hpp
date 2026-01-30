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
#if defined DEBUG
#include <cassert>
#endif
#include <vector>
#include <string>

// ale includes
#include <ale/lexer/token_type.hpp>

namespace ale {
namespace lexer {

/**
 * @brief The indexer class
 *
 * A type-safe container of an unsigned integer value.
 */
struct indexer {
	/// Constructor.
	indexer(const std::size_t v) noexcept
		: m_index(v)
	{ }
	/// Dereference operator.
	[[nodiscard]] std::size_t operator* () const noexcept
	{
		return m_index;
	}
	/// Index.
	std::size_t m_index;
};

/// Indexer for tokens (strings)
struct token_ : indexer { };
/// Indexer for token types (@ref ale::lexer::token_type)
struct token_type_ : indexer { };
/// Indexer for line numbers
struct line_num_ : indexer { };

/**
 * @brief Is type @e T an indexer type?
 * @tparam T Type.
 */
template <typename T>
concept Indexer = std::is_base_of_v<indexer, T>;

/**
 * @brief The token_vector class
 */
class token_vector {
public:

	/* SETTERS */

	/**
	 * @brief Sets all characters to this object.
	 * @param s The string of all the contents of the program, except comments.
	 */
	void set_all_chars(std::string&& s) noexcept
	{
		m_all_chars = std::move(s);
	}
	/// Sets all the line numbers to this object.
	void set_all_line_numbers(std::vector<std::size_t>&& ls) noexcept
	{
		m_line_numbers = std::move(ls);
	}

	/* MODIFIERS */

	/// Adds a token and its type.
	void add_token(std::string&& s, const token_type& tt) noexcept
	{
		m_tokens.push_back(std::move(s));
		m_token_types.push_back(tt);
	}

	/* GETTERS */

	/**
	 * @brief Access operator.
	 * @tparam I Type of the indexer @e i.
	 * @param i Index to an array of data.
	 */
	template <Indexer I>
	[[nodiscard]] const auto& operator[] (const I& i) const noexcept
	{
		if constexpr (std::is_same_v<I, token_>) {
#if defined DEBUG
			assert(*i < m_tokens.size());
#endif
			return m_tokens[*i];
		}
		else if constexpr (std::is_same_v<I, token_type_>) {
#if defined DEBUG
			assert(*i < m_token_types.size());
#endif
			return m_token_types[*i];
		}
		else if constexpr (std::is_same_v<I, line_num_>) {
#if defined DEBUG
			assert(*i < m_line_numbers.size());
#endif
			return m_line_numbers[*i];
		}
		else {
			static_assert(false);
		}
	}

	/**
	 * @brief Access operator.
	 * @tparam I Type of the indexer @e i.
	 * @param i Index to an array of data.
	 */
	template <Indexer I>
	[[nodiscard]] auto& operator[] (const I& i) noexcept
	{
		if constexpr (std::is_same_v<I, token_>) {
#if defined DEBUG
			assert(*i < m_tokens.size());
#endif
			return m_tokens[*i];
		}
		else if constexpr (std::is_same_v<I, token_type_>) {
#if defined DEBUG
			assert(*i < m_token_types.size());
#endif
			return m_token_types[*i];
		}
		else if constexpr (std::is_same_v<I, line_num_>) {
#if defined DEBUG
			assert(*i < m_line_numbers.size());
#endif
			return m_line_numbers[*i];
		}
		else {
			static_assert(false);
		}
	}

	/// The number of tokens in this object.
	[[nodiscard]] std::size_t get_num_tokens() const noexcept
	{
		return m_tokens.size();
	}

	/// Returns the size of the elements referenced by @e I.
	template <Indexer I>
	[[nodiscard]] std::size_t size() const noexcept
	{
		if constexpr (std::is_same_v<I, token_>) {
			return m_tokens.size();
		}
		else if constexpr (std::is_same_v<I, token_type_>) {
			return m_token_types.size();
		}
		else if constexpr (std::is_same_v<I, line_num_>) {
			return m_line_numbers.size();
		}
	}

	/// All the characters in the file.
	[[nodiscard]] const std::string& get_all_chars() const noexcept
	{
		return m_all_chars;
	}

private:

	/// All the characters in the file.
	std::string m_all_chars;
	/// The line number of each character in @ref m_all_chars.
	std::vector<std::size_t> m_line_numbers;

	/// All the tokens extracted from @ref m_all_chars.
	std::vector<std::string> m_tokens;
	/// The token type of each token in @ref m_tokens.
	std::vector<token_type> m_token_types;
};

} // namespace lexer
} // namespace ale
