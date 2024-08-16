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
#include <ale/detail/macros.hpp>

#include <ale/logger.hpp>

#include <ale/parser/result.hpp>
#include <ale/parser/boolean_expression.hpp>

#include <ale/ast/binary_nodes/declaration_node.hpp>
#include <ale/ast/binary_nodes/assignation_node.hpp>

#include <ale/ast/zero_ary_nodes/variable_node.hpp>

namespace ale {
namespace parser {

/* -------------------------------------------------------------------------- */

typedef AST::nodes::binary_node binary;
typedef AST::nodes::declaration_node declaration;
typedef AST::nodes::assignation_node assignation;

typedef AST::nodes::zero_ary_node zero_ary;
typedef AST::nodes::variable_node variable;

/* -------------------------------------------------------------------------- */

result parse_assignation
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::null(i); }
	const std::size_t start_i = i;

	// first, ensure we found an identifier.
	if (tokens.get_token_type(i) != lexer::token_type::identifier) {
		return result::null(start_i);
	}

	// construct the node now
	std::unique_ptr<assignation> assign = std::make_unique<assignation>();
	assign->link_memory(mem);

	// retrieve the name of the variable being declared later
	const std::size_t var_i = i;

	// Ensure that next comes an '=' operator. If it does not contain an '='
	// operator, this may not be an assignation. Returning an error state is
	// not Ok here.
	++i;
	if (tokens.get_token_type(i) != lexer::token_type::op_assignation) {
		return result::null(start_i);
	}

	{
	std::unique_ptr<variable> var =
		AST::nodes::make_variable_node(std::move(tokens.get_token(var_i)));
	var->link_memory(mem);
	assign->set_left_child(std::move(var));
	}

	++i;
	result value_to_assign = parse_boolean_expression(tokens, i, mem);
	if (value_to_assign.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::null(start_i, value_to_assign.match, true);
	}
	if (not value_to_assign.match) {
		error() << ERROR_LOCATION << '\n';
		error() << "    A Boolean expression could not be matched after operator '='.\n";
		return result::null(start_i, true, true);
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
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	if (i == tokens.get_num_tokens()) { return result::null(i); }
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
	if (not is_declaration) { return result::null(start_i); }

	// construct the node now
	std::unique_ptr<declaration> decl = std::make_unique<declaration>();
	decl->set_is_constant(is_constant);
	decl->link_memory(mem);

	// retrieve the name of the variable being declared
	++i;
	if (tokens.get_token_type(i) != lexer::token_type::identifier) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Expected identifier. Found: "
				<< lexer::token_type_to_string(tokens.get_token_type(i))
				<< ".\n";
		return result::null(start_i, true, true);
	}

	{
	std::unique_ptr<variable> var =
		AST::nodes::make_variable_node(std::move(tokens.get_token(i)));
	var->link_memory(mem);
	decl->set_left_child(std::move(var));
	}

	++i;
	if (not is_initializer) {

		// this is the case for 'declare'. Now we should not have a '='.
		if (tokens.get_token_type(i) == lexer::token_type::op_assignation) {
			error() << ERROR_LOCATION << '\n';
			error() << "    Declaration 'declare' should not contain a '=' operator.\n";
			return result::null(start_i, true, true);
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
		return result::null(start_i, true, true);
	}

	++i;
	result value_to_assign = parse_boolean_expression(tokens, i, mem);
	if (value_to_assign.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::null(start_i, value_to_assign.match, true);
	}
	if (not value_to_assign.match) {
		error() << ERROR_LOCATION << '\n';
		error() << "    A Boolean expression could not be matched after operator '='.\n";
		return result::null(start_i, true, true);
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

result assignation_declaration
(lexer::token_vector& tokens, std::size_t i, std::shared_ptr<memory::memory> mem)
noexcept
{
	if (i == tokens.get_num_tokens()){ return result::null(i); }
	const std::size_t start_i = i;

	{
	auto res = parse_declaration(tokens, i, mem);
	if (res.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::null(start_i, res.match, true);
	}
	if (res.match) {
#if defined DEBUG
		assert(res.node != nullptr);
#endif
		return res;
	}
	}

	{
	auto res = parse_assignation(tokens, i, mem);
	if (res.error) {
		error() << ERROR_LOCATION << '\n';
		error() << "    Something went wrong.\n";
		return result::null(start_i, res.match, true);
	}
	if (res.match) {
#if defined DEBUG
		assert(res.node != nullptr);
#endif
		return res;
	}
	}

	return result::null(i);
}

} // -- namespace parser
} // -- namespace ale
