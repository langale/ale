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

#include <ale/lexer/lexer.hpp>

#include <regex>

#include <ale/Logger.hpp>

namespace ale {
namespace lexer {

inline void skip_blank_spaces(const std::string& s, size_t& i) noexcept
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
)
{
	return std::regex_search(begin, begin + 1, start)
			   ? std::regex_search(begin, end, match, full_exp)
			   : false;
}

[[nodiscard]] inline bool match_simple(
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

[[nodiscard]] inline bool match_simple(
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

bool tokenize(TokenVector& tokens)
{
	const std::string& stream = tokens.get_all_chars();

	static const std::regex lit_number(R"(\d+(\.\d+)?)");
	static const std::regex s_lit_number(R"(\d)");
	static const std::regex lit_string(R"("[^"]*")");
	static const std::regex s_lit_string(R"(")");

	static const std::regex let_keyword(R"(let)");
	static const std::regex const_keyword(R"(const)");
	static const std::regex declare_keyword(R"(declare)");

	static const std::regex if_keyword(R"(if)");
	static const std::regex else_keyword(R"(else)");
	static const std::regex while_keyword(R"(while)");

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

	size_t i = 0;
	while (i < stream.length()) {
		skip_blank_spaces(stream, i);
		if (i == stream.length()) {
			break;
		}

		std::smatch m;

		const auto ii = static_cast<std::string::difference_type>(i);

		// ==, !=, <=, <, >=, >

		if (match_simple(stream.begin() + ii, '=', 2, compare_eq)) {
			output() << "Matched operator ==.\n";
			tokens.add_token({}, token_type_e::Op_Equal);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '!', 2, compare_ne)) {
			output() << "Matched operator !=.\n";
			tokens.add_token({}, token_type_e::Op_Not_Equal);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '<', 2, compare_le)) {
			output() << "Matched operator <=.\n";
			tokens.add_token({}, token_type_e::Op_Less_Equal);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '<', 1, compare_lt)) {
			output() << "Matched operator <.\n";
			tokens.add_token({}, token_type_e::Op_Less_Than);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '>', 2, compare_ge)) {
			output() << "Matched operator >=.\n";
			tokens.add_token({}, token_type_e::Op_Greater_Equal);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '>', 1, compare_gt)) {
			output() << "Matched operator >.\n";
			tokens.add_token({}, token_type_e::Op_Greater_Than);
			i += 1;
		}

		// or, ||, and, &&, not, !

		else if (match_simple(stream.begin() + ii, 'o', 2, l_or, ln_keyword)) {
			output() << "Matched logical or.\n";
			tokens.add_token({}, token_type_e::Op_Log_Or);
			i += 2;
		}
		else if (match_simple(stream.begin() + ii, '|', 2, l_or_old, b_or)) {
			output() << "Matched logical or.\n";
			tokens.add_token({}, token_type_e::Op_Log_Or);
			i += 2;
		}

		else if (match_simple(stream.begin() + ii, 'a', 3, l_and, ln_keyword)) {
			output() << "Matched logical and.\n";
			tokens.add_token({}, token_type_e::Op_Log_And);
			i += 3;
		}
		else if (match_simple(stream.begin() + ii, '&', 2, l_and_old)) {
			output() << "Matched logical and.\n";
			tokens.add_token({}, token_type_e::Op_Log_And);
			i += 2;
		}

		else if (match_simple(stream.begin() + ii, 'n', 3, l_not, ln_keyword)) {
			output() << "Matched logical not.\n";
			tokens.add_token({}, token_type_e::Op_Log_Not);
			i += 3;
		}
		else if (match_simple(stream.begin() + ii, '!', 1, l_not_old)) {
			output() << "Matched logical not.\n";
			tokens.add_token({}, token_type_e::Op_Log_Not);
			i += 1;
		}

		// +, -, *, /, ^, %

		else if (match_simple(stream.begin() + ii, '+', 1, a_sum)) {
			output() << "Matched operator +.\n";
			tokens.add_token({}, token_type_e::Op_Plus);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '-', 1, a_sub)) {
			output() << "Matched operator -.\n";
			tokens.add_token({}, token_type_e::Op_Minus);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '*', 1, a_prod)) {
			output() << "Matched operator *.\n";
			tokens.add_token({}, token_type_e::Op_Asterisk);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '/', 1, a_div)) {
			output() << "Matched operator /.\n";
			tokens.add_token({}, token_type_e::Op_Slash);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '^', 1, a_pow)) {
			output() << "Matched operator ^.\n";
			tokens.add_token({}, token_type_e::Op_Circumflex);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '%', 1, a_mod)) {
			output() << "Matched operator %.\n";
			tokens.add_token({}, token_type_e::Op_Percentage);
			i += 1;
		}

		// (, ), {, }

		else if (match_simple(stream.begin() + ii, '(', 1, paren_left)) {
			output() << "Matched parenthesis (.\n";
			tokens.add_token({}, token_type_e::Parenthesis_Left);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, ')', 1, paren_right)) {
			output() << "Matched parenthesis ).\n";
			tokens.add_token({}, token_type_e::Parenthesis_Right);
			i += 1;
		}
		else if (match_simple(
					 stream.begin() + ii, '{', 1, curly_bracket_left
				 )) {
			output() << "Matched curly bracket {.\n";
			tokens.add_token({}, token_type_e::Curly_Bracket_Left);
			i += 1;
		}
		else if (match_simple(
					 stream.begin() + ii, '}', 1, curly_bracket_right
				 )) {
			output() << "Matched curly bracket }.\n";
			tokens.add_token({}, token_type_e::Curly_Bracket_Right);
			i += 1;
		}

		// |, &

		else if (match_simple(stream.begin() + ii, '|', 1, b_or, b_or)) {
			output() << "Matched bitwise or.\n";
			tokens.add_token({}, token_type_e::Op_Bitwise_Or);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '&', 1, b_and, b_and)) {
			output() << "Matched bitwise and.\n";
			tokens.add_token({}, token_type_e::Op_Bitwise_And);
			i += 1;
		}

		// ; , ...

		else if (match_simple(stream.begin() + ii, ';', 1, semicolon)) {
			output() << "Matched terminator ;.\n";
			tokens.add_token({}, token_type_e::Delimiter_Semicolon);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, ',', 1, comma)) {
			output() << "Matched delimiter ,.\n";
			tokens.add_token({}, token_type_e::Delimiter_Comma);
			i += 1;
		}
		else if (match_simple(stream.begin() + ii, '.', 3, dotdotdot)) {
			output() << "Matched '...'.\n";
			tokens.add_token({}, token_type_e::Sequence_Dotdotdot);
			i += 3;
		}

		// true, false

		else if (match_simple(
					 stream.begin() + ii, 't', 4, l_true, ln_keyword
				 )) {
			output() << "Matched literal true.\n";
			tokens.add_token({}, token_type_e::True);
			i += 4;
		}
		else if (match_simple(
					 stream.begin() + ii, 'f', 5, l_false, ln_keyword
				 )) {
			output() << "Matched literal false.\n";
			tokens.add_token({}, token_type_e::False);
			i += 5;
		}

		// assignation

		else if (match_simple(
					 stream.begin() + ii, 'l', 3, let_keyword, ln_keyword
				 )) {
			output() << "Matched 'let' declaration.\n";
			tokens.add_token({}, token_type_e::Keyword_Let);
			i += 3;
		}
		else if (match_simple(
					 stream.begin() + ii, 'c', 5, const_keyword, ln_keyword
				 )) {
			output() << "Matched 'const' declaration.\n";
			tokens.add_token({}, token_type_e::Keyword_Const);
			i += 5;
		}
		else if (match_simple(
					 stream.begin() + ii, 'd', 7, declare_keyword, ln_keyword
				 )) {
			output() << "Matched 'declare' declaration.\n";
			tokens.add_token({}, token_type_e::Keyword_Declare);
			i += 7;
		}
		else if (match_simple(stream.begin() + ii, '=', 1, assignation)) {
			output() << "Matched operator assignation.\n";
			tokens.add_token({}, token_type_e::Op_Assignation);
			i += 1;
		}

		// if, else, while

		else if (match_simple(
					 stream.begin() + ii, 'i', 2, if_keyword, ln_keyword
				 )) {
			output() << "Matched 'if' conditional.\n";
			tokens.add_token({}, token_type_e::Keyword_If);
			i += 2;
		}
		else if (match_simple(
					 stream.begin() + ii, 'e', 4, else_keyword, ln_keyword
				 )) {
			output() << "Matched 'else' conditional.\n";
			tokens.add_token({}, token_type_e::Keyword_Else);
			i += 4;
		}
		else if (match_simple(
					 stream.begin() + ii, 'w', 5, while_keyword, ln_keyword
				 )) {
			output() << "Matched 'while' loop.\n";
			tokens.add_token({}, token_type_e::Keyword_While);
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
			tokens.add_token(std::move(str), token_type_e::Literal_Number);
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
			tokens.add_token(std::move(str), token_type_e::Literal_String);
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
				tokens.add_token({}, token_type_e::Underscore);
			}
			else {
				output() << "Matched identifier '" << str << "'.\n";
				if (str.back() == '_') {
					output() << "    Add identifier '"
							 << str.substr(0, str.length() - 1) << "'.\n";
					tokens.add_token(
						str.substr(0, str.length() - 1),
						token_type_e::Identifier
					);
					output() << "    Add an underscore '_' token.\n";
					tokens.add_token({}, token_type_e::Underscore);
				}
				else {
					tokens.add_token(std::move(str), token_type_e::Identifier);
				}
			}
		}

		else {
			error() << ERROR_LOCATION << '\n';
			error() << "    No regular expression matched\n";
			error() << "    At character (" << i << "): " << stream[i] << '\n';
			error() << "    At line: " << tokens[LineNum{i}] << '\n';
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
