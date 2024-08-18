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
#include <string>

// ale includes
#include <ale/logger.hpp>

#include <ale/ast/n_ary_node.hpp>

namespace ale {
namespace AST {
namespace nodes {

/* MODIFIERS */

void n_ary_node::clear() noexcept {
	for (std::unique_ptr<node>& n : m_children) {
#if defined DEBUG
		assert(n != nullptr);
#endif
		n->clear();
	}
	m_children.clear();
}

void n_ary_node::push_node(std::unique_ptr<node> v, bool prevent_uproot) noexcept {
#if defined DEBUG
	assert(v != nullptr);
#endif

	if (v->get_node_type() != get_node_type()) {
		m_children.push_back(std::move(v));
		return;
	}

	const bool is_ok_pair =
		get_node_type() == node_type::arithmetic_addition or
		get_node_type() == node_type::arithmetic_multiplication or
		get_node_type() == node_type::logical_and;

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

void n_ary_node::print_tree(stream& os, const std::string& tab)
const noexcept
{
	os << tab << "'n-ary node (" << m_children.size() << ")\\n";
	print_tree_id(os);
	os << '\'';
	os << '\n';

	const std::string new_tab = tab + " ";
	for (const std::unique_ptr<node>& n : m_children) {
#if defined DEBUG
		assert(n != nullptr);
#endif
		n->print_tree(os, new_tab);
	}
}

// -------------------------------------------------------------------------- //

/* GETTERS */

/// Did we reach the end of the iteration?
bool n_ary_node_iterator::end() const noexcept {
	return m_current_child == m_node.get_num_children();
}

/// Returns the current child and moves the iteration forward.
const std::unique_ptr<node>& n_ary_node_iterator::next_child() noexcept {
	return m_node.get_child(m_current_child++);
}

} // -- namespace nodes
} // -- namespace AST
} // -- namespace ale
