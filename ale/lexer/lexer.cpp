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

#include <regex>
#include <array>
#include <string_view>
#include <utility>

#include <ale/logger/macros.hpp>
#include <ale/lexer/utils/tokenize-result.hpp>
#include <ale/lexer/lexer.hpp>
#include <ale/lexer/trie.hpp>

namespace ale {
namespace lexer {

static void skip_blank_spaces(const std::string& s, size_t& i) noexcept
{
	while (i < s.length() and (s[i] == ' ' or s[i] == '\t' or s[i] == '\\')) {
		i += s[i] == '\\';
		++i;
	}
}

[[nodiscard]] static bool match(
	const std::string::const_iterator begin,
	const std::string::const_iterator end,
	const std::regex& start,
	const std::regex& full_exp,
	std::smatch& match
)
{
	return std::regex_search(begin, begin + 1, start)
			   ? std::regex_search(begin, end, match, full_exp)
			   : false;
}

static constexpr std::array<std::pair<token_type_e, std::string_view>, 41>
	fixed_tokens{
		{{token_type_e::True, "true"},
		 {token_type_e::False, "false"},
		 {token_type_e::Underscore, "_"},
		 {token_type_e::Plus, "+"},
		 {token_type_e::Dash, "-"},
		 {token_type_e::Asterisk, "*"},
		 {token_type_e::Slash, "/"},
		 {token_type_e::Caret, "^"},
		 {token_type_e::Percentage, "%"},
		 {token_type_e::Exclamation_Mark, "!"},
		 {token_type_e::Pipe2, "||"},
		 {token_type_e::Pipe, "|"},
		 {token_type_e::Ampersand2, "&&"},
		 {token_type_e::Ampersand, "&"},
		 {token_type_e::Not, "not"},
		 {token_type_e::And, "and"},
		 {token_type_e::Or, "or"},
		 {token_type_e::Equal2, "=="},
		 {token_type_e::Not_Equal, "!="},
		 {token_type_e::Less_Than_Equal, "<="},
		 {token_type_e::Less_Than, "<"},
		 {token_type_e::Greater_Than_Equal, ">="},
		 {token_type_e::Greater_Than, ">"},
		 {token_type_e::Equal, "="},
		 {token_type_e::Parenthesis_Left, "("},
		 {token_type_e::Parenthesis_Right, ")"},
		 {token_type_e::Curly_Bracket_Left, "{"},
		 {token_type_e::Curly_Bracket_Right, "}"},
		 {token_type_e::Square_Bracket_Left, "["},
		 {token_type_e::Square_Bracket_Right, "]"},
		 {token_type_e::Keyword_Let, "let"},
		 {token_type_e::Keyword_Const, "const"},
		 {token_type_e::Keyword_Declare, "declare"},
		 {token_type_e::Keyword_If, "if"},
		 {token_type_e::Keyword_Else, "else"},
		 {token_type_e::Keyword_While, "while"},
		 {token_type_e::Keyword_Function, "fn"},
		 {token_type_e::Colon, ":"},
		 {token_type_e::Semicolon, ";"},
		 {token_type_e::Comma, ","},
		 {token_type_e::Dot3, "..."}}
	};

static constexpr std::size_t fixed_token_length(const token_type_e token
) noexcept
{
	for (const auto& [candidate, spelling] : fixed_tokens) {
		if (candidate == token) {
			return spelling.size();
		}
	}
	return 0;
}

static constexpr bool is_keyword(const token_type_e token) noexcept
{
	switch (token) {
	case token_type_e::True:
	case token_type_e::False:
	case token_type_e::Not:
	case token_type_e::And:
	case token_type_e::Or:
	case token_type_e::Keyword_Let:
	case token_type_e::Keyword_Const:
	case token_type_e::Keyword_Declare:
	case token_type_e::Keyword_If:
	case token_type_e::Keyword_Else:
	case token_type_e::Keyword_While:
	case token_type_e::Keyword_Function: return true;
	default:							 return false;
	}
}

static constexpr bool is_keyword_character(const char character) noexcept
{
	return character == '_' or (character >= 'a' and character <= 'z') or
		   (character >= 'A' and character <= 'Z') or
		   (character >= '0' and character <= '9');
}

TokenizeResult tokenize(const SuccessfulRead& chars)
{
	const std::string& stream = chars.characters;
	const std::vector<size_t>& lines = chars.line_numbers;
	TokenVector tokens;

	static const std::regex lit_number(R"(\d+(\.\d+)?)");
	static const std::regex s_lit_number(R"(\d)");
	static const std::regex lit_string(R"("[^"]*")");
	static const std::regex s_lit_string(R"(")");

	static const std::regex identifier(R"([_a-zA-Z]+[_a-zA-Z0-9]*)");
	static const std::regex s_identifier(R"([_a-zA-Z])");

	static const Trie<fixed_tokens> fixed_tokens_trie;

	size_t i = 0;
	while (i < stream.length()) {
		skip_blank_spaces(stream, i);
		if (i == stream.length()) {
			break;
		}

		std::smatch m;

		const auto ii = static_cast<std::string::difference_type>(i);
		const auto line_num = lines[i];

		const std::string_view remaining(stream.data() + i, stream.size() - i);
		const auto fixed_token = fixed_tokens_trie.accepts(remaining);
		const bool fixed_keyword_boundary =
			fixed_token and is_keyword(*fixed_token) and
			i + fixed_token_length(*fixed_token) < stream.size() and
			is_keyword_character(stream[i + fixed_token_length(*fixed_token)]);

		if (fixed_token and not fixed_keyword_boundary) {
			const auto length = fixed_token_length(*fixed_token);
			tokens.add_token(*fixed_token, line_num);
			i += length;
		}

		// identifier, number

		else if (match(
					 stream.begin() + ii,
					 stream.end(),
					 s_lit_number,
					 lit_number,
					 m
				 )) {

			std::string str = m.str();
			i += str.length();
			tokens.add_token(std::move(str), token_type_e::Number, line_num);
		}
		else if (match(
					 stream.begin() + ii,
					 stream.end(),
					 s_lit_string,
					 lit_string,
					 m
				 )) {

			std::string str = m.str();
			i += str.length();
			tokens.add_token(std::move(str), token_type_e::String, line_num);
		}
		else if (match(
					 stream.begin() + ii,
					 stream.end(),
					 s_identifier,
					 identifier,
					 m
				 )) {

			std::string str = m.str();
			i += str.length();
			if (str.length() == 1 and str == "_") {
				tokens.add_token(token_type_e::Underscore, line_num);
			}
			else {

				if (str.back() == '_') {

					tokens.add_token(
						str.substr(0, str.length() - 1),
						token_type_e::Identifier,
						line_num
					);
					tokens.add_token(token_type_e::Underscore, line_num);
				}
				else {
					tokens.add_token(
						std::move(str), token_type_e::Identifier, line_num
					);
				}
			}
		}
		else {
			ALE_PRINT(
				"Could not match string '{}' starting at character {} (# {}).",
				stream.substr(i, i + 20),
				stream[i],
				i
			);

			return make_bad_tokenize_result(
				tokenize_error_e::No_Rule_Matched,
				line_num,
				stream[i],
				stream.substr(i, i + 20)
			);
		}
	}

	return make_good_tokenize_result(std::move(tokens));
}

} // namespace lexer
} // namespace ale
