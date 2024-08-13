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

// C++ includes
#include <optional>

// ale includes
#include <ale/logger.hpp>

#include <ale/program.hpp>
#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>

#include <ale/parser/result.hpp>
#include <ale/parser/parser.hpp>

#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/assignation_declaration.hpp>

#include <ale/ast/n_ary_nodes/subscope_modifier_node.hpp>

namespace ale {
namespace parser {

typedef AST::nodes::n_ary_node n_ary;
typedef AST::nodes::subscope_modifier_node subscope_modifier;

result parse_instruction
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	const std::size_t start_i = i;

	// ignore semicolons
	if (tokens.get_token_type(i) == lexer::token_type::delimiter_semicolon) {
		return result::null(i + 1);
	}

	{
	result res = assignation_declaration(tokens, i, mem);
	if (res.match) {
		if (res.node == nullptr) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Assignation/Declaration was matched, but no valid node was returned.\n";
			return result::null(start_i, true);
		}
		i = res.next;

		if (tokens.get_token_type(i) != lexer::token_type::delimiter_semicolon) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Assignation/Declaration is not terminated with a ';'.\n";
			return result::null(i + 1, true);
		}

		return {
			.node = std::move(res.node),
			.next = i + 1,
			.match = true,
			.is_parenthesized = false
		};
	}
	}

	{
	result res = parse_boolean_expression(tokens, i, mem);
	if (res.match) {
		if (res.node == nullptr) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Boolean expression was matched, but no valid node was returned.\n";
			return result::null(start_i, true);
		}
		i = res.next;

		if (tokens.get_token_type(i) != lexer::token_type::delimiter_semicolon) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Boolean expression not terminated with a ';'.\n";
			return result::null(i + 1, true);
		}

		return {
			.node = std::move(res.node),
			.next = i + 1,
			.match = true,
			.is_parenthesized = false
		};
	}
	}

	return result::null(start_i);
}

result parse_program
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory>& mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::null(i); }

	const std::size_t start_i = i;

	if (tokens.get_token_type(i) == lexer::token_type::curly_bracket_left) {
		++i;

		std::unique_ptr<subscope_modifier> n = std::make_unique<subscope_modifier>();
		while (i < tokens.get_num_tokens() and tokens.get_token_type(i) != lexer::token_type::curly_bracket_right) {

			result res = parse_program(tokens, i, mem);
			if (not res.match) {
				return result::null(start_i);
			}
			else if (res.node == nullptr) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Something went wrong.\n";
				return result::null(start_i, true);
			}

			n->push_node(std::move(res.node), true);
			i = res.next;
		}

		if (tokens.get_token_type(i) != lexer::token_type::curly_bracket_right) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Unmatched left curly bracket '{'.\n";
			return result::null(start_i, true);
		}

		n->link_memory(mem);
		++i;
		return {
			.node = std::move(n),
			.next = i,
			.match = true,
			.is_parenthesized = false
		};
	}

	result res = parse_instruction(tokens, i, mem);
	if (res.match) {
		if (res.node == nullptr) {
			error() << ERROR_LOCATION << '\n';
			error() << "   Something went wrong when parsing an instruction.\n";
			return result::null(start_i, true);
		}
		return res;
	}

	return result::null(start_i);
}

std::optional<program> parse_program(lexer::token_vector& tokens) noexcept {
	program p;
	auto mem = p.get_memory();

	std::size_t i = 0;
	bool stop = false;
	do {
		result res = parse_program(tokens, i, mem);
		if (res.match) {
			if (res.node == nullptr) {
				error() << ERROR_LOCATION << '\n';
				error() << "   Something went wrong when parsing the program.\n";
				stop = true;
			}
			else {
				p.push_node(std::move(res.node));
			}
		}
		i = res.next;
	}
	while (not stop and i < tokens.get_num_tokens());

	return stop ? std::optional<program>{} : std::optional{std::move(p)};
}

} // -- namespace parser
} // -- namespace ale
