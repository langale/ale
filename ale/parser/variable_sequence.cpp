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

// ale includes
#include <ale/logger.hpp>

#include <ale/parser/result.hpp>
#include <ale/parser/parser.hpp>
#include <ale/parser/variables.hpp>

#include <ale/ast/n_ary_nodes/subscripted_variable_node.hpp>

#include <ale/ast/binary_nodes/variable_sequence_node.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef ast::n_ary_node n_ary;
typedef ast::subscripted_variable_node subscripted_variable;

typedef ast::binary_node binary;
typedef ast::variable_sequence_node variable_sequence;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(msg)				\
	if (i == tokens.get_num_tokens()) {				\
		error() << ERROR_LOCATION << '\n';			\
		error() << "    " << msg << '\n';			\
		return result::make_match_error(start_i);	\
	}

result parse_variable_sequence
(
	lexer::token_vector& tokens,
	std::size_t i,
	std::shared_ptr<memory::memory> mem,
	const lexer::token_type op
)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }
	const std::size_t start_i = i;

#if defined DEBUG
	assert(tokens.get_token_type(i) == lexer::token_type::identifier);
#endif

	/* ---------------------------------------------------------------------- */
	// parse subscripted variable

	const std::size_t first_var_index = i;

	result first_variable = parse_subscripted_variable(tokens, i, mem);
	if (first_variable.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_match_error(start_i);
	}
	if (not first_variable.match) {
		// If this does not start with a subscripted variable, then this is not
		// a variable sequence.
		return result::make_null(start_i);
	}

	i = first_variable.next;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after subscripted variable.\n");

	/* ---------------------------------------------------------------------- */
	// parse ',' '...' ','

	if (tokens.get_token_type(i) != op) {
		// This is not a variable sequence if it is not separated by 'op'.
		subscripted_variable *n = dynamic_cast<subscripted_variable *>(first_variable.node.get());
		tokens.get_token(first_var_index) = std::move(n->get_variable_name());
		return result::make_null(start_i);
	}
	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after '" << lexer::token_type_to_string(op) << "'.\n");

	if (tokens.get_token_type(i) != lexer::token_type::sequence_dotdotdot) {
		// This is not a variable sequence if it does not have a '...'.
		// The first variable has to be restored.
		subscripted_variable *n = dynamic_cast<subscripted_variable *>(first_variable.node.get());
		tokens.get_token(first_var_index) = std::move(n->get_variable_name());
		return result::make_null(start_i);
	}
	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after '...'.\n");

	if (tokens.get_token_type(i) != op) {
		// This is not a variable sequence if it is not separated by 'op'.
		subscripted_variable *n = dynamic_cast<subscripted_variable *>(first_variable.node.get());
		tokens.get_token(first_var_index) = std::move(n->get_variable_name());
		return result::make_null(start_i);
	}
	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after '" << lexer::token_type_to_string(op) << "'.\n");

	/* ---------------------------------------------------------------------- */

	result second_variable = parse_subscripted_variable(tokens, i, mem);
	if (second_variable.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_match_error(start_i);
	}
	if (not second_variable.match) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected another subscripted variable after\n"
				<< "        " << lexer::token_type_to_string(lexer::token_type::sequence_dotdotdot)
				<< "        " << lexer::token_type_to_string(op);
		return result::make_match_error(start_i);
	}
	i = second_variable.next;

#if defined DEBUG
	assert(first_variable.node->get_node_type() == ast::node_type::subscripted_variable);
	assert(second_variable.node->get_node_type() == ast::node_type::subscripted_variable);
#endif

	subscripted_variable *first = dynamic_cast<subscripted_variable *>(first_variable.node.get());
	subscripted_variable *second = dynamic_cast<subscripted_variable *>(second_variable.node.get());

	if (first->get_variable_name() != second->get_variable_name()) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Variable names in variable sequence differ\n";
		error() << "    First variable:  " << first->get_variable_name() << '\n';
		error() << "    Second variable: " << second->get_variable_name() << '\n';
		return result::make_match_error(start_i);
	}

	std::unique_ptr<variable_sequence> var_seq = std::make_unique<variable_sequence>();
	var_seq->set_left_child(std::move(first_variable.node));
	var_seq->set_right_child(std::move(second_variable.node));

	return {
		.node = std::move(var_seq),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

} // -- namespace parser
} // -- namespace ale
