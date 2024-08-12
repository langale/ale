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

// C++ includes
#include <string>
#include <ranges>

// ale includes
#include <ale/logger.hpp>

#include <ale/ast/n_ary_node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/* MODIFIERS */

void n_ary_node::clear() noexcept {
	for (std::unique_ptr<node>& n : m_children) {
		n->clear();
	}
	m_children.clear();
}

void n_ary_node::push_node(std::unique_ptr<node> v, bool prevent_uproot) noexcept {
	if (v->get_node_type() != get_node_type()) {
		m_children.push_back(std::move(v));
		return;
	}

	const bool is_ok_pair =
		get_node_type() == node_type::Arithmetic_Addition or
		get_node_type() == node_type::Arithmetic_Multiplication or
		get_node_type() == node_type::Logical_And;

	n_ary_node *vv = dynamic_cast<n_ary_node *>(v.get());
	if (not prevent_uproot or is_ok_pair) {
		for (std::unique_ptr<node>& n : vv->m_children) {
			m_children.push_back(std::move(n));
		}
		return;
	}

	m_children.push_back(std::move(v));
}

/* OTHERS */

void n_ary_node::print_code(stream& os, const std::string& tab)
const noexcept
{
	auto output_node = [&](const std::unique_ptr<node>& v) {
		if (not v->is_terminal_node()) {
			os << '(';
			v->print_code(os);
			os << ')';
		}
		else {
			v->print_code(os);
		}
	};

	output() << tab;
	for (const std::unique_ptr<node>& v: m_children | std::views::take(1)) {
		output_node(v);
	}
	for (const std::unique_ptr<node>& v: m_children | std::views::drop(1)) {
		output() << ' ' << get_operation_string() << ' ';
		output_node(v);
	}
}

void n_ary_node::print_tree(stream& os, const std::string& tab)
const noexcept
{
	os << tab << "'n-ary node (" << m_children.size() << ")\\n";
	print_tree_id(os);
	os << '\'';
	os << '\n';

	const std::string new_tab = tab + " ";
	for (const std::unique_ptr<node>& n : m_children) {
		n->print_tree(os, new_tab);
	}
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
