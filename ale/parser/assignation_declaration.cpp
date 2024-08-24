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
#if defined DEBUG
#include <cassert>
#endif

// ale includes
#include <ale/logger.hpp>

#include <ale/lexer/token_type.hpp>
#include <ale/lexer/token_vector.hpp>

#include <ale/parser/result.hpp>
#include <ale/parser/arithmetic_expression.hpp>
#include <ale/parser/boolean_expression.hpp>
#include <ale/parser/variable_sequence.hpp>
#include <ale/parser/variables.hpp>

#include <ale/ast/n_ary_nodes/comma_separated_group_node.hpp>
#include <ale/ast/n_ary_nodes/subscripted_variable_node.hpp>

#include <ale/ast/binary_nodes/declaration_node.hpp>
#include <ale/ast/binary_nodes/assignation_node.hpp>

#include <ale/ast/zero_ary_nodes/variable_node.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef ast::n_ary_node n_ary;
typedef ast::comma_separated_group_node comma_separated_group;
typedef ast::subscripted_variable_node subscripted_variable;

typedef ast::binary_node binary;
typedef ast::declaration_node declaration;
typedef ast::assignation_node assignation;

typedef ast::zero_ary_node zero_ary;
typedef ast::variable_node variable;

/* -------------------------------------------------------------------------- */

#define UNEXPECTED_END_OF_INPUT(msg)				\
	if (i == tokens.get_num_tokens()) {				\
		error() << ERROR_LOCATION << '\n';			\
		error() << "    " << msg << '\n';			\
		return result::make_match_error(start_i);	\
	}

result parse_variable_sequence__or__subscripted_variable__or__variable
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }
	const std::size_t start_i = i;

#if defined DEBUG
	assert(tokens.get_token_type(i) == lexer::token_type::identifier);
#endif

	result res = parse_variable_sequence(tokens, i, mem, lexer::token_type::delimiter_comma);
	if (res.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_match_error(start_i);
	}
	if (res.match) {
		// a variable sequence was matched: Ok!
		return {
			.node = std::move(res.node),
			.next = res.next,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	res = parse_subscripted_variable(tokens, i, mem);
	if (res.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_match_error(start_i);
	}
	if (res.match) {
		// a subscripted variable was matched: Ok!
		return {
			.node = std::move(res.node),
			.next = res.next,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	return parse_variable(tokens, i, mem);
}

result parse_assignation
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }
	const std::size_t start_i = i;

	// first, ensure we found an identifier.
	if (tokens.get_token_type(i) != lexer::token_type::identifier) {
		return result::make_null(start_i);
	}

	// construct the node now
	std::unique_ptr<assignation> assign = std::make_unique<assignation>();
	assign->link_memory(mem);

	// to recover the variable name in case we cannot continue matching
	const std::size_t var_index = i;

	result var = parse_variable_sequence__or__subscripted_variable__or__variable(tokens, i, mem);
	if (var.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, var.match, true);
	}
	if (not var.match) {
		return result::make_null(start_i);
	}

	i = var.next;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after identifier.");

	// check that the next tokens are part of an assignation
	if (tokens.get_token_type(i) != lexer::token_type::delimiter_comma and
		tokens.get_token_type(i) != lexer::token_type::op_assignation
	)
	{
		if (var.node->get_node_type() == ast::node_type::subscripted_variable) {
			subscripted_variable *n = dynamic_cast<subscripted_variable *>(var.node.get());
			tokens.get_token(var_index) = std::move(n->get_variable_name());
		}
		else if (var.node->get_node_type() == ast::node_type::variable) {
			variable *n = dynamic_cast<variable *>(var.node.get());
			tokens.get_token(var_index) = std::move(n->get_name());
		}

		return result::make_null(start_i);
	}

	if (tokens.get_token_type(i) == lexer::token_type::delimiter_comma) {
		std::unique_ptr<comma_separated_group> group = std::make_unique<comma_separated_group>();
		group->push_node(std::move(var.node), true);

		while (i < tokens.get_num_tokens() and tokens.get_token_type(i) == lexer::token_type::delimiter_comma) {
			++i;
			UNEXPECTED_END_OF_INPUT("Unexpected end of program after comma delimiter.");

			if (tokens.get_token_type(i) != lexer::token_type::identifier) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Expected identifier. Found: "
						<< lexer::token_type_to_string(tokens.get_token_type(i))
						<< ".\n";
				return result::make_match_error(start_i);
			}

			var = parse_variable_sequence__or__subscripted_variable__or__variable(tokens, i, mem);
			if (var.error) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Something went wrong.\n";
				return result::make_null(start_i, var.match, true);
			}
			if (not var.match) {
				error() << ERROR_LOCATION << '\n';
				error() << "    A subscripted variable or a variable was expected.\n";
				return result::make_match_error(start_i);
			}

			group->push_node(std::move(var.node), true);

			i = var.next;
			UNEXPECTED_END_OF_INPUT("Unexpected end of program after identifier.");
		}

		assign->set_left_child(std::move(group));
	}
	else {
		assign->set_left_child(std::move(var.node));
	}

	// Ensure that next comes an '=' operator. If it does not contain an '='
	// operator, this may not be an assignation. Returning an error state is
	// not Ok here.
	if (tokens.get_token_type(i) != lexer::token_type::op_assignation) {
		return result::make_null(start_i);
	}

	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after assignation operator.");

	result value_to_assign = parse_boolean_expression(tokens, i, mem);
	if (value_to_assign.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, value_to_assign.match, true);
	}
	if (not value_to_assign.match) {
		error() << ERROR_LOCATION << '\n';
		error() << "    A Boolean expression could not be matched after operator '='.\n";
		return result::make_match_error(start_i);
	}

#if defined DEBUG
	assert(value_to_assign.node != nullptr);
#endif

	assign->set_right_child(std::move(value_to_assign.node));

	i = value_to_assign.next;
	return {
		.node = std::move(assign),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

result parse_declaration
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::make_null(i); }
	const std::size_t start_i = i;

	const bool is_declaration =
		tokens.get_token_type(i) == lexer::token_type::keyword_const or
		tokens.get_token_type(i) == lexer::token_type::keyword_let or
		tokens.get_token_type(i) == lexer::token_type::keyword_declare;

	const bool is_initializer =
		tokens.get_token_type(i) == lexer::token_type::keyword_const or
		tokens.get_token_type(i) == lexer::token_type::keyword_let;

	const bool is_constant =
		tokens.get_token_type(i) == lexer::token_type::keyword_const;

	// this is not a declaration of a variable
	if (not is_declaration) { return result::make_null(start_i); }

	++i;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program at 'const/let/declare' keyword.");

	if (tokens.get_token_type(i) != lexer::token_type::identifier) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected identifier. Found: "
				<< lexer::token_type_to_string(tokens.get_token_type(i))
				<< ".\n";
		return result::make_match_error(start_i);
	}

	result varseq_or_var = parse_variable_sequence__or__subscripted_variable__or__variable(tokens, i, mem);
	if (varseq_or_var.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_match_error(start_i);
	}
	if (not varseq_or_var.match) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected either a subscripted variable or a variable.\n";
		return result::make_null(start_i, true, true);
	}
	i = varseq_or_var.next;
	UNEXPECTED_END_OF_INPUT("Unexpected end of program after identifier.");

	// construct the node now
	std::unique_ptr<declaration> decl = std::make_unique<declaration>();
	decl->set_is_constant(is_constant);
	decl->link_memory(mem);

	if (tokens.get_token_type(i) == lexer::token_type::delimiter_comma) {
		std::unique_ptr<comma_separated_group> group = std::make_unique<comma_separated_group>();
		group->push_node(std::move(varseq_or_var.node), true);

		while (tokens.get_token_type(i) == lexer::token_type::delimiter_comma) {
			++i;
			UNEXPECTED_END_OF_INPUT("Unexpected end of program after comma delimiter.");

			if (tokens.get_token_type(i) != lexer::token_type::identifier) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Expected identifier. Found: "
						<< lexer::token_type_to_string(tokens.get_token_type(i))
						<< ".\n";
				return result::make_match_error(start_i);
			}

			varseq_or_var = parse_variable_sequence__or__subscripted_variable__or__variable(tokens, i, mem);
			if (varseq_or_var.error) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Something went wrong.\n";
				return result::make_match_error(start_i);
			}
			if (not varseq_or_var.match) {
				error() << ERROR_LOCATION << '\n';
				error() << "    Expected either a subscripted variable or a variable.\n";
				return result::make_null(start_i, true, true);
			}
			i = varseq_or_var.next;
			UNEXPECTED_END_OF_INPUT("Unexpected end of program after identifier.");

			group->push_node(std::move(varseq_or_var.node), true);
		}

		decl->set_left_child(std::move(group));
	}
	else {
		decl->set_left_child(std::move(varseq_or_var.node));
	}

	if (not is_initializer) {

		// this is the case for 'declare'. Now we should not have a '='.
		if (tokens.get_token_type(i) == lexer::token_type::op_assignation) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Declaration 'declare' should not contain a '=' operator.\n";
			return result::make_match_error(start_i);
		}

		return {
			.node = std::move(decl),
			.next = i,
			.match = true,
			.error = false,
			.is_parenthesized = false
		};
	}

	// ensure that next comes an '=' operator

	if (tokens.get_token_type(i) != lexer::token_type::op_assignation) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Declaration does not contain a '=' operator.\n";
		error() << "    Found, instead, a: "
				<< lexer::token_type_to_string(tokens.get_token_type(i))
				<< ".\n";
		return result::make_match_error(start_i);
	}

	++i;
	result value_to_assign = parse_boolean_expression(tokens, i, mem);
	if (value_to_assign.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, value_to_assign.match, true);
	}
	if (not value_to_assign.match) {
		error() << ERROR_LOCATION << '\n';
		error() << "    A Boolean expression could not be matched after operator '='.\n";
		return result::make_match_error(start_i);
	}

#if defined DEBUG
	assert(value_to_assign.node != nullptr);
#endif

	decl->set_right_child(std::move(value_to_assign.node));

	i = value_to_assign.next;
	return {
		.node = std::move(decl),
		.next = i,
		.match = true,
		.error = false,
		.is_parenthesized = false
	};
}

result parse_assignation_declaration
(lexer::token_vector& tokens, std::size_t i, const std::shared_ptr<memory::memory>& mem)
noexcept
{
	if (i == tokens.get_num_tokens()){ return result::make_null(i); }
	const std::size_t start_i = i;

	{
	result res = parse_declaration(tokens, i, mem);
	if (res.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res.match, true);
	}
	if (res.match) {
#if defined DEBUG
		assert(res.node != nullptr);
#endif
		return res;
	}
	}

	{
	result res = parse_assignation(tokens, i, mem);
	if (res.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::make_null(start_i, res.match, true);
	}
	if (res.match) {
#if defined DEBUG
		assert(res.node != nullptr);
#endif
		return res;
	}
	}

	return result::make_null(i);
}

} // -- namespace parser
} // -- namespace ale
