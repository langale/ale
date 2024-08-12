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
#if defined DEBUG
#include <cassert>
#endif
#include <vector>
#include <string>

// ale includes
#include <ale/lexer/token_type.hpp>

namespace ale {
namespace lexer {

class token_vector {
public:

	/* SETTERS */

	/// Sets all characters to this object.
	void set_all_chars(std::string&& s) noexcept {
		m_all_chars = std::move(s);
	}
	/// Sets all the line numbers to this object.
	void set_all_line_numbers(std::vector<std::size_t>&& ls) noexcept {
		m_line_numbers = std::move(ls);
	}

	/* MODIFIERS */

	/// Adds a token and its type.
	void add_token(std::string&& s, const token_type& tt) noexcept {
		m_tokens.push_back(std::move(s));
		m_token_types.push_back(tt);
	}

	/* GETTERS */

	/// The number of characters in this object.
	std::size_t get_num_chars() const noexcept {
		return m_all_chars.size();
	}

	/// The number of tokens in this object.
	std::size_t get_num_tokens() const noexcept {
		return m_tokens.size();
	}

	/// All the characters in the file.
	const std::string& get_all_chars() const noexcept {
		return m_all_chars;
	}

	/// The line number of th ei-th character.
	std::size_t get_line_number(std::size_t i) const noexcept {
#if defined DEBUG
		assert(i < m_line_numbers.size());
#endif
		return m_line_numbers[i];
	}

	/// The i-th token.
	const std::string& get_token(std::size_t i) const noexcept {
#if defined DEBUG
		assert(i < m_tokens.size());
#endif
		return m_tokens[i];
	}

	/// The i-th token.
	std::string& get_token(std::size_t i) noexcept {
#if defined DEBUG
		assert(i < m_tokens.size());
#endif
		return m_tokens[i];
	}

	/// The token type of the i-th token.
	token_type get_token_type(std::size_t i) const noexcept {
#if defined DEBUG
		assert(i < m_token_types.size());
#endif
		return m_token_types[i];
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

} // -- namespace lexer
} // -- namespace ale
