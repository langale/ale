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

#include <ale/lexer/lexer.hpp>

// C++ includes
#include <regex>

// ale includes
#include <ale/logger.hpp>

namespace ale {
namespace lexer {

/* -------------------------------------------------------------------------- */

typedef lexer::_line_num linenum;

/* -------------------------------------------------------------------------- */

inline void skip_blank_spaces(const std::string& s, std::size_t& i) noexcept
{
	while (i < s.length() and (s[i] == ' ' or s[i] == '\t' or s[i] == '\\')) {
		i += s[i] == '\\';
		++i;
	}
}

[[nodiscard]] inline bool match(
	const std::string::const_iterator begin,
	const std::string::const_iterator end,
	const std::regex& start,
	const std::regex& full_exp,
	std::smatch& match
) noexcept
{
	return std::regex_search(begin, begin + 1, start)
			   ? std::regex_search(begin, end, match, full_exp)
			   : false;
}

[[nodiscard]] inline bool match_simple(
	const std::string::const_iterator begin,
	const char start,
	const std::size_t size,
	const std::regex& full_exp
) noexcept
{
	const auto dsize = static_cast<std::string::difference_type>(size);
	return *begin == start ? std::regex_search(begin, begin + dsize, full_exp)
						   : false;
}

[[nodiscard]] inline bool match_simple(
	const std::string::const_iterator begin,
	const char start,
	const std::size_t size,
	const std::regex& full_exp,
	const std::regex& forbidden_next_char
) noexcept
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

bool tokenize(token_vector& tokens) noexcept
{
	const std::string& stream = tokens.get_all_chars();

	static const std::regex lit_number(R"(\d+(\.\d+)?)");
	static const std::regex s_lit_number(R"(\d)");
	static const std::regex lit_string(R"("[^"]*")");
	static const std::regex s_lit_string(R"(")");

	static const std::regex _let(R"(let)");
	static const std::regex _const(R"(const)");
	static const std::regex _declare(R"(declare)");

	static const std::regex _if(R"(if)");
	static const std::regex _else(R"(else)");
	static const std::regex _while(R"(while)");

	static const std::regex _ln(R"([_a-zA-Z0-9])");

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

	static const std::regex compare_eq(R"(==)");
	static const std::regex compare_ne(R"(!=)");
	static const std::regex compare_le(R"(<=)");
	static const std::regex compare_lt(R"(<)");
	static const std::regex compare_ge(R"(>=)");
	static const std::regex compare_gt(R"(>)");

	static const std::regex assignation(R"(=)");

	static const std::regex semicolon(R"(;)");
	static const std::regex comma(R"(,)");
	static const std::regex dotdotdot(R"(...)");

	std::size_t i = 0;
	while (i < stream.length()) {
		skip_blank_spaces(stream, i);
		if (i == stream.length()) {
			break;
		}

		std::smatch m;

		const std::string::difference_type ii =
			static_cast<std::string::difference_type>(i);

		// ==, !=, <=, <, >=, >

		if (match_simple(stream.begin() + ii, '=', 2, compare_eq)) {
			output() << "Matched operator ==.\n";
			tokens.add_token({}, token_type::op_equal);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '!', 2, compare_ne)) {
			output() << "Matched operator !=.\n";
			tokens.add_token({}, token_type::op_not_equal);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '<', 2, compare_le)) {
			output() << "Matched operator <=.\n";
			tokens.add_token({}, token_type::op_less_equal);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '<', 1, compare_lt)) {
			output() << "Matched operator <.\n";
			tokens.add_token({}, token_type::op_less_than);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '>', 2, compare_ge)) {
			output() << "Matched operator >=.\n";
			tokens.add_token({}, token_type::op_greater_equal);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '>', 1, compare_gt)) {
			output() << "Matched operator >.\n";
			tokens.add_token({}, token_type::op_greater_than);
			i += 1;
		}

		// or, ||, and, &&, not, !

		else if (match_simple(stream.begin() + ii, 'o', 2, l_or, _ln)) {
			output() << "Matched logical or.\n";
			tokens.add_token({}, token_type::op_log_or);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '|', 2, l_or_old, b_or)) {
			output() << "Matched logical or.\n";
			tokens.add_token({}, token_type::op_log_or);
			i += 2;
		}

		else if (match_simple(stream.begin() + ii, 'a', 3, l_and, _ln)) {
			output() << "Matched logical and.\n";
			tokens.add_token({}, token_type::op_log_and);
			i += 3;
		}
		else if (match_simple(stream.begin() + ii, '&', 2, l_and_old)) {
			output() << "Matched logical and.\n";
			tokens.add_token({}, token_type::op_log_and);
			i += 2;
		}

		else if (match_simple(stream.begin() + ii, 'n', 3, l_not, _ln)) {
			output() << "Matched logical not.\n";
			tokens.add_token({}, token_type::op_log_not);
			i += 3;
		}
		else if (match_simple(stream.begin() + ii, '!', 1, l_not_old)) {
			output() << "Matched logical not.\n";
			tokens.add_token({}, token_type::op_log_not);
			i += 1;
		}

		// +, -, *, /, ^, %

		else if (match_simple(stream.begin() + ii, '+', 1, a_sum)) {
			output() << "Matched operator +.\n";
			tokens.add_token({}, token_type::op_plus);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '-', 1, a_sub)) {
			output() << "Matched operator -.\n";
			tokens.add_token({}, token_type::op_minus);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '*', 1, a_prod)) {
			output() << "Matched operator *.\n";
			tokens.add_token({}, token_type::op_asterisk);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '/', 1, a_div)) {
			output() << "Matched operator /.\n";
			tokens.add_token({}, token_type::op_slash);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '^', 1, a_pow)) {
			output() << "Matched operator ^.\n";
			tokens.add_token({}, token_type::op_circumflex);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '%', 1, a_mod)) {
			output() << "Matched operator %.\n";
			tokens.add_token({}, token_type::op_percentage);
			i += 1;
		}

		// (, ), {, }

		else if (match_simple(stream.begin() + ii, '(', 1, paren_left)) {
			output() << "Matched parenthesis (.\n";
			tokens.add_token({}, token_type::parenthesis_left);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, ')', 1, paren_right)) {
			output() << "Matched parenthesis ).\n";
			tokens.add_token({}, token_type::parenthesis_right);
			i += 1;
		}
		else if (match_simple(
					 stream.begin() + ii, '{', 1, curly_bracket_left
				 )) {
			output() << "Matched curly bracket {.\n";
			tokens.add_token({}, token_type::curly_bracket_left);
			i += 1;
		}
		else if (match_simple(
					 stream.begin() + ii, '}', 1, curly_bracket_right
				 )) {
			output() << "Matched curly bracket }.\n";
			tokens.add_token({}, token_type::curly_bracket_right);
			i += 1;
		}

		// |, &

		else if (match_simple(stream.begin() + ii, '|', 1, b_or, b_or)) {
			output() << "Matched bitwise or.\n";
			tokens.add_token({}, token_type::op_bitwise_or);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '&', 1, b_and, b_and)) {
			output() << "Matched bitwise and.\n";
			tokens.add_token({}, token_type::op_bitwise_and);
			i += 1;
		}

		// ; , ...

		else if (match_simple(stream.begin() + ii, ';', 1, semicolon)) {
			output() << "Matched terminator ;.\n";
			tokens.add_token({}, token_type::delimiter_semicolon);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, ',', 1, comma)) {
			output() << "Matched delimiter ,.\n";
			tokens.add_token({}, token_type::delimiter_comma);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '.', 3, dotdotdot)) {
			output() << "Matched '...'.\n";
			tokens.add_token({}, token_type::sequence_dotdotdot);
			i += 3;
		}

		// true, false

		else if (match_simple(stream.begin() + ii, 't', 4, l_true, _ln)) {
			output() << "Matched literal true.\n";
			tokens.add_token({}, token_type::True);
			i += 4;
		}
		else if (match_simple(stream.begin() + ii, 'f', 5, l_false, _ln)) {
			output() << "Matched literal false.\n";
			tokens.add_token({}, token_type::False);
			i += 5;
		}

		// assignation

		else if (match_simple(stream.begin() + ii, 'l', 3, _let, _ln)) {
			output() << "Matched 'let' declaration.\n";
			tokens.add_token({}, token_type::keyword_let);
			i += 3;
		}
		else if (match_simple(stream.begin() + ii, 'c', 5, _const, _ln)) {
			output() << "Matched 'const' declaration.\n";
			tokens.add_token({}, token_type::keyword_const);
			i += 5;
		}
		else if (match_simple(stream.begin() + ii, 'd', 7, _declare, _ln)) {
			output() << "Matched 'declare' declaration.\n";
			tokens.add_token({}, token_type::keyword_declare);
			i += 7;
		}
		else if (match_simple(stream.begin() + ii, '=', 1, assignation)) {
			output() << "Matched operator assignation.\n";
			tokens.add_token({}, token_type::op_assignation);
			i += 1;
		}

		// if, else, while

		else if (match_simple(stream.begin() + ii, 'i', 2, _if, _ln)) {
			output() << "Matched 'if' conditional.\n";
			tokens.add_token({}, token_type::keyword_if);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, 'e', 4, _else, _ln)) {
			output() << "Matched 'else' conditional.\n";
			tokens.add_token({}, token_type::keyword_else);
			i += 4;
		}
		else if (match_simple(stream.begin() + ii, 'w', 5, _while, _ln)) {
			output() << "Matched 'while' loop.\n";
			tokens.add_token({}, token_type::keyword_while);
			i += 5;
		}

		// identifier, number

		else if (match(
					 stream.begin() + ii,
					 stream.end(),
					 s_lit_number,
					 lit_number,
					 m
				 )) {
			output() << "Matched literal number '";
			std::string str = m.str();
			output() << str << "'.\n";
			i += str.length();
			tokens.add_token(std::move(str), token_type::literal_number);
		}
		else if (match(
					 stream.begin() + ii,
					 stream.end(),
					 s_lit_string,
					 lit_string,
					 m
				 )) {
			output() << "Matched literal string '";
			std::string str = m.str();
			output() << str << "'.\n";
			i += str.length();
			tokens.add_token(std::move(str), token_type::literal_string);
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
				output() << "Matched '_'.\n";
				tokens.add_token({}, token_type::underscore);
			}
			else {
				output() << "Matched identifier '" << str << "'.\n";
				if (str.back() == '_') {
					output() << "    Add identifier '"
							 << str.substr(0, str.length() - 1) << "'.\n";
					tokens.add_token(
						str.substr(0, str.length() - 1), token_type::identifier
					);
					output() << "    Add an underscore '_' token.\n";
					tokens.add_token({}, token_type::underscore);
				}
				else {
					tokens.add_token(std::move(str), token_type::identifier);
				}
			}
		}

		else {
			error() << ERROR_LOCATION << '\n';
			error() << "    No regular expression matched\n";
			error() << "    At character (" << i << "): " << stream[i] << '\n';
			error() << "    At line: " << tokens[linenum{i}] << '\n';
			error() << "    The next 20 characters: "
					<< stream.substr(i, i + 20) << '\n';
			return false;
		}

		output() << "    -> i= " << i << '\n';
	}

	return true;
}

} // namespace lexer
} // namespace ale
