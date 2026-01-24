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

#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>

#include <ale/parser/result.hpp>
#include <ale/parser/parser.hpp>

#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/assignation_declaration.hpp>
#include <ale/parser/if_else_statement.hpp>
#include <ale/parser/while_loop_statement.hpp>

#include <ale/ast/n_ary_nodes/subscope_modifier_node.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef lexer::_token_type toktype;
typedef lexer::_token token;

/* -------------------------------------------------------------------------- */

typedef ast::n_ary_node n_ary;
typedef ast::subscope_modifier_node subscope_modifier;

/* -------------------------------------------------------------------------- */

result parse_elements(lexer::token_vector& tokens, std::size_t i) noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	// ignore semicolons
	if (tokens[toktype{i}] == lexer::token_type::delimiter_semicolon) {
		return result::make_null(i + 1, true);
	}

	if (tokens[toktype{i}] == lexer::token_type::curly_bracket_left) {
		++i;

		result prog = parse_program(tokens, i);
		if (prog.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong.\n";
			return result::make_null(start_i, prog.match, true);
		}
		if (not prog.match) {
			error() << ERROR_LOCATION << '\n';
			error(
			) << "    We required another program in Ale within the block.\n";
			return result::make_match_error(start_i);
		}

		i = prog.next;
		if (tokens[toktype{i}] != lexer::token_type::curly_bracket_right) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Unmatched left curly bracket '{'.\n";
			return result::make_match_error(start_i);
		}

		++i;
		return {
			.node = std::move(prog.node),
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	{
		result res = parse_assignation_declaration(tokens, i);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong while parsing a variable "
					   "declaration/assignation.\n";
			return result::make_null(start_i, res.match, true);
		}
		if (res.match) {
			i = res.next;
			if (tokens[toktype{i}] != lexer::token_type::delimiter_semicolon) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Assignation/Declaration is not terminated with "
						   "a ';'.\n";
				return result::make_match_error(start_i);
			}

			return {
				.node = std::move(res.node),
				.next = i + 1,
				.match = true,
				.error = false,
				.is_parenthesized = false
			};
		}
	}

	{
		result res = parse_boolean_expression(tokens, i);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong while parsing a boolean "
					   "expression.\n";
			return result::make_null(start_i, res.match, true);
		}
		if (res.match) {

			i = res.next;
			if (tokens[toktype{i}] != lexer::token_type::delimiter_semicolon) {
				error() << ERROR_LOCATION << '\n';
				error(
				) << "    Boolean expression not terminated with a ';'.\n";
				return result::make_match_error(start_i);
			}

			return {
				.node = std::move(res.node),
				.next = i + 1,
				.match = true,
				.error = false,
				.is_parenthesized = false
			};
		}
	}

	{
		result res = parse_if_else_statement(tokens, i);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong while parsing an if-else "
					   "statement.\n";
			return result::make_null(start_i, res.match, true);
		}
		if (res.match) {

			i = res.next;
			return {
				.node = std::move(res.node),
				.next = i,
				.match = true,
				.error = false,
				.is_parenthesized = false
			};
		}
	}

	{
		result res = parse_while_loop_statement(tokens, i);
		if (res.error) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Something went wrong while parsing a while loop.\n";
			return result::make_null(start_i, res.match, true);
		}
		if (res.match) {

			i = res.next;
			return {
				.node = std::move(res.node),
				.next = i,
				.match = true,
				.error = false,
				.is_parenthesized = false
			};
		}
	}

	return result::make_null(start_i);
}

result parse_program(lexer::token_vector& tokens, std::size_t i) noexcept
{
	const std::size_t start_i = i;
	if (i == tokens.size<token>()) {
		return result::make_null(start_i);
	}

	std::unique_ptr<subscope_modifier> n =
		std::make_unique<subscope_modifier>();

	bool matched = false;
	do {
		result res = parse_elements(tokens, i);

		if (res.error) {
			return result::make_null(start_i, matched, true);
		}
		if (not res.match) {
			break;
		}

		if (res.node != nullptr) {
			// Even though there was no error, and there was a match, the node
			// returned can still be null. This can happen:
			// - when matching an empty scope.
			n->push_node(std::move(res.node), true);
		}
		i = res.next;
	}
	while (i < tokens.size<token>());

	if (n->get_num_children() == 0) {
		return {
			.node = nullptr,
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	return {
		.node = std::move(n),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

std::optional<std::vector<std::unique_ptr<ast::node>>>
parse_program(lexer::token_vector& tokens) noexcept
{
	std::vector<std::unique_ptr<ast::node>> instructions;

	result res = parse_program(tokens, 0);
	if (res.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    The program could not be parsed.\n";
		return {};
	}

	if (res.match and res.node != nullptr) {
		// Even though there is a match for an Ale program, a null node can
		// still be returned. For example, when parsing an empty file.

		ast::subscope_modifier_node * const n =
			dynamic_cast<ast::subscope_modifier_node *>(res.node.get());

		std::vector<std::unique_ptr<ast::node>>&& children =
			n->retrieve_children();
		for (std::unique_ptr<ast::node>& v : children) {
			instructions.push_back(std::move(v));
		}
	}

	return {std::move(instructions)};
}

} // namespace parser
} // namespace ale
