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

#include <ale/ast/NAryNode.hpp>

#if defined DEBUG
#include <cassert>
#endif
#include <memory>
#include <string>

#include <ale/logger/macros.hpp>
#include <ale/ast/utils/node_is_type.hpp>
#include <ale/ast/utils/node_type_to_string.hpp>

namespace ale {
namespace ast {

/* MODIFIERS */

void NAryNode::clear() noexcept
{
	for (std::unique_ptr<Node>& n : m_children) {
#if defined DEBUG
		assert(n != nullptr);
#endif
		n->clear();
	}
	m_children.clear();
}

std::unique_ptr<Node> NAryNode::pop_front_node() noexcept
{
#if defined DEBUG
	assert(m_children.size() > 0);
#endif
	auto n = std::move(m_children.front());
	m_children.erase(m_children.begin());
	return n;
}

std::unique_ptr<Node> NAryNode::pop_back_node() noexcept
{
#if defined DEBUG
	assert(m_children.size() > 0);
#endif
	auto n = std::move(m_children.back());
	m_children.pop_back();
	return n;
}

void NAryNode::push_node(std::unique_ptr<Node> v, const bool uproot) noexcept
{
	const auto this_type = get_node_type();
	const auto v_type = v->get_node_type();

#if defined DEBUG
	assert(v != nullptr);
	ALE_PRINT_LOC2(logger::println, "In n-ary node of type '{}'.", this_type);
	ALE_PRINT_LOC2(logger::println, "Push new node of type '{}'.", v_type);
#endif

	if (v_type != this_type) {
		ALE_PRINT_LOC(logger::println, "New node is now a child of this.");
		m_children.push_back(std::move(v));
		return;
	}

#if defined DEBUG
	assert(is_node_n_ary(v_type));
#endif

	const bool is_ok_pair =
		this_type == node_type_e::Arithmetic_Addition or
		this_type == node_type_e::Arithmetic_Multiplication or
		this_type == node_type_e::Logical_Or or
		this_type == node_type_e::Logical_And;

	if (uproot or is_ok_pair) {
		ALE_PRINT_LOC(logger::println, "Uproot new node into this.");
		auto *vv = static_cast<NAryNode *>(v.get());
		for (std::unique_ptr<Node>& n : vv->m_children) {
			m_children.push_back(std::move(n));
		}
		return;
	}

	m_children.push_back(std::move(v));
}

/* OTHERS */

void NAryNode::print_tree_xml(std::ostream& os, const std::string& tab) const
{
	os << tab << "<node type=\"" << get_node_type() << "\">\n";

	const std::string new_tab = tab + "    ";
	for (const std::unique_ptr<Node>& n : m_children) {
#if defined DEBUG
		assert(n != nullptr);
#endif
		n->print_tree_xml(os, new_tab);
	}

	os << tab << "</node>\n";
}

} // namespace ast
} // namespace ale
