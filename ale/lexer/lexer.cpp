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

#include <ale/logger/macros.hpp>
#include <ale/lexer/utils/tokenize-result.hpp>
#include <ale/lexer/lexer.hpp>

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

[[nodiscard]] static bool match_simple(
	const std::string::const_iterator begin,
	const char start,
	const size_t size,
	const std::regex& full_exp
)
{
	const auto dsize = static_cast<std::string::difference_type>(size);
	return *begin == start ? std::regex_search(begin, begin + dsize, full_exp)
						   : false;
}

[[nodiscard]] static bool match_simple(
	const std::string::const_iterator begin,
	const char start,
	const size_t size,
	const std::regex& full_exp,
	const std::regex& forbidden_next_char
)
{
	const auto dsize = static_cast<std::string::difference_type>(size);
	if (*begin != start) {
		return false;
	}
	return std::regex_search(begin, begin + dsize, full_exp) and
		   not std::regex_search(
			   begin + dsize, begin + dsize + 1, forbidden_next_char
		   );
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

	static const std::regex keyword_let(R"(let)");
	static const std::regex keyword_const(R"(const)");
	static const std::regex keyword_declare(R"(declare)");
	static const std::regex keyword_if(R"(if)");
	static const std::regex keyword_else(R"(else)");
	static const std::regex keyword_while(R"(while)");
	static const std::regex keyword_function(R"(fn)");

	static const std::regex ln_keyword(R"([_a-zA-Z0-9])");

	static const std::regex identifier(R"([_a-zA-Z]+[_a-zA-Z0-9]*)");
	static const std::regex s_identifier(R"([_a-zA-Z])");

	static const std::regex a_prod(R"(\*)");
	static const std::regex a_sum(R"(\+)");
	static const std::regex a_sub(R"(\-)");
	static const std::regex a_div(R"(\/)");
	static const std::regex a_pow(R"(\^)");
	static const std::regex a_mod(R"(\%)");

	static const std::regex l_or(R"(or)");
	static const std::regex l_or_old(R"(\|\|)");
	static const std::regex l_and(R"(and)");
	static const std::regex l_and_old(R"(\&\&)");
	static const std::regex l_not(R"(not)");
	static const std::regex l_not_old(R"(\!)");

	static const std::regex b_or(R"(\|)");
	static const std::regex b_and(R"(\&)");

	static const std::regex l_true(R"(true)");
	static const std::regex l_false(R"(false)");

	static const std::regex paren_left(R"(\()");
	static const std::regex paren_right(R"(\))");
	static const std::regex curly_bracket_left(R"(\{)");
	static const std::regex curly_bracket_right(R"(\})");
	static const std::regex square_bracket_left(R"(\[)");
	static const std::regex square_bracket_right(R"(\])");

	static const std::regex compare_eq(R"(==)");
	static const std::regex compare_ne(R"(!=)");
	static const std::regex compare_le(R"(<=)");
	static const std::regex compare_lt(R"(<)");
	static const std::regex compare_ge(R"(>=)");
	static const std::regex compare_gt(R"(>)");

	static const std::regex assignation(R"(=)");

	static const std::regex colon(R"(:)");
	static const std::regex semicolon(R"(;)");
	static const std::regex comma(R"(,)");
	static const std::regex dotdotdot(R"(...)");

	size_t i = 0;
	while (i < stream.length()) {
		skip_blank_spaces(stream, i);
		if (i == stream.length()) {
			break;
		}

		std::smatch m;

		const auto ii = static_cast<std::string::difference_type>(i);
		const auto line_num = lines[i];

		// ==, !=, <=, <, >=, >

		if (match_simple(stream.begin() + ii, '=', 2, compare_eq)) {
			tokens.add_token(token_type_e::Equal2, line_num);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '!', 2, compare_ne)) {
			tokens.add_token(token_type_e::Not_Equal, line_num);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '<', 2, compare_le)) {
			tokens.add_token(token_type_e::Less_Than_Equal, line_num);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '<', 1, compare_lt)) {
			tokens.add_token(token_type_e::Less_Than, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '>', 2, compare_ge)) {
			tokens.add_token(token_type_e::Greater_Than_Equal, line_num);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '>', 1, compare_gt)) {
			tokens.add_token(token_type_e::Greater_Than, line_num);
			i += 1;
		}

		// or, ||, and, &&, not, !

		else if (match_simple(stream.begin() + ii, 'o', 2, l_or, ln_keyword)) {
			tokens.add_token(token_type_e::Or, line_num);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '|', 2, l_or_old, b_or)) {
			tokens.add_token(token_type_e::Pipe2, line_num);
			i += 2;
		}

		else if (match_simple(stream.begin() + ii, 'a', 3, l_and, ln_keyword)) {
			tokens.add_token(token_type_e::And, line_num);
			i += 3;
		}
		else if (match_simple(stream.begin() + ii, '&', 2, l_and_old)) {
			tokens.add_token(token_type_e::Ampersand2, line_num);
			i += 2;
		}

		else if (match_simple(stream.begin() + ii, 'n', 3, l_not, ln_keyword)) {
			tokens.add_token(token_type_e::Not, line_num);
			i += 3;
		}
		else if (match_simple(stream.begin() + ii, '!', 1, l_not_old)) {
			tokens.add_token(token_type_e::Exclamation_Mark, line_num);
			i += 1;
		}

		// +, -, *, /, ^, %

		else if (match_simple(stream.begin() + ii, '+', 1, a_sum)) {
			tokens.add_token(token_type_e::Plus, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '-', 1, a_sub)) {
			tokens.add_token(token_type_e::Dash, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '*', 1, a_prod)) {
			tokens.add_token(token_type_e::Asterisk, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '/', 1, a_div)) {
			tokens.add_token(token_type_e::Slash, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '^', 1, a_pow)) {
			tokens.add_token(token_type_e::Caret, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '%', 1, a_mod)) {
			tokens.add_token(token_type_e::Percentage, line_num);
			i += 1;
		}

		// (, ), {, }, [, ]

		else if (match_simple(stream.begin() + ii, '(', 1, paren_left)) {
			tokens.add_token(token_type_e::Parenthesis_Left, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, ')', 1, paren_right)) {
			tokens.add_token(token_type_e::Parenthesis_Right, line_num);
			i += 1;
		}
		else if (match_simple(
					 stream.begin() + ii, '{', 1, curly_bracket_left
				 )) {
			tokens.add_token(token_type_e::Curly_Bracket_Left, line_num);
			i += 1;
		}
		else if (match_simple(
					 stream.begin() + ii, '}', 1, curly_bracket_right
				 )) {
			tokens.add_token(token_type_e::Curly_Bracket_Right, line_num);
			i += 1;
		}
		else if (match_simple(
					 stream.begin() + ii, '[', 1, square_bracket_left
				 )) {
			tokens.add_token(token_type_e::Square_Bracket_Left, line_num);
			i += 1;
		}
		else if (match_simple(
					 stream.begin() + ii, ']', 1, square_bracket_right
				 )) {
			tokens.add_token(token_type_e::Square_Bracket_Right, line_num);
			i += 1;
		}

		// |, &

		else if (match_simple(stream.begin() + ii, '|', 1, b_or, b_or)) {
			tokens.add_token(token_type_e::Pipe, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '&', 1, b_and, b_and)) {
			tokens.add_token(token_type_e::Ampersand, line_num);
			i += 1;
		}

		// ; , ...

		else if (match_simple(stream.begin() + ii, ':', 1, colon)) {
			tokens.add_token(token_type_e::Colon, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, ';', 1, semicolon)) {
			tokens.add_token(token_type_e::Semicolon, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, ',', 1, comma)) {
			tokens.add_token(token_type_e::Comma, line_num);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '.', 3, dotdotdot)) {
			tokens.add_token(token_type_e::Dot3, line_num);
			i += 3;
		}

		// true, false

		else if (match_simple(
					 stream.begin() + ii, 't', 4, l_true, ln_keyword
				 )) {
			tokens.add_token(token_type_e::True, line_num);
			i += 4;
		}
		else if (match_simple(
					 stream.begin() + ii, 'f', 5, l_false, ln_keyword
				 )) {
			tokens.add_token(token_type_e::False, line_num);
			i += 5;
		}

		// assignation

		else if (match_simple(
					 stream.begin() + ii, 'l', 3, keyword_let, ln_keyword
				 )) {
			tokens.add_token(token_type_e::Keyword_Let, line_num);
			i += 3;
		}
		else if (match_simple(
					 stream.begin() + ii, 'c', 5, keyword_const, ln_keyword
				 )) {
			tokens.add_token(token_type_e::Keyword_Const, line_num);
			i += 5;
		}
		else if (match_simple(
					 stream.begin() + ii, 'd', 7, keyword_declare, ln_keyword
				 )) {
			tokens.add_token(token_type_e::Keyword_Declare, line_num);
			i += 7;
		}
		else if (match_simple(stream.begin() + ii, '=', 1, assignation)) {
			tokens.add_token(token_type_e::Equal, line_num);
			i += 1;
		}

		// if, else, while

		else if (match_simple(
					 stream.begin() + ii, 'i', 2, keyword_if, ln_keyword
				 )) {
			tokens.add_token(token_type_e::Keyword_If, line_num);
			i += 2;
		}
		else if (match_simple(
					 stream.begin() + ii, 'e', 4, keyword_else, ln_keyword
				 )) {
			tokens.add_token(token_type_e::Keyword_Else, line_num);
			i += 4;
		}
		else if (match_simple(
					 stream.begin() + ii, 'w', 5, keyword_while, ln_keyword
				 )) {
			tokens.add_token(token_type_e::Keyword_While, line_num);
			i += 5;
		}
		else if (match_simple(
					 stream.begin() + ii, 'f', 2, keyword_function, ln_keyword
				 )) {
			tokens.add_token(token_type_e::Keyword_Function, line_num);
			i += 2;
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
