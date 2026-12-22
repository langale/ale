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

#include <ale/ast/node.hpp>
#include <ale/ast/n-ary-node.hpp>
#include <ale/ast/ternary-node.hpp>
#include <ale/ast/binary-node.hpp>
#include <ale/ast/structure-nodes/sequence-node.hpp>
#include <ale/ast/unary-node.hpp>
#include <ale/ast/utils/node-is-type.hpp>

namespace ale {
namespace parser {

void calculate_sequence_depths(ast::Node& n, const size_t d) noexcept
{
	const auto n_type = n.get_node_type();
	if (ast::is_node_n_ary(n_type)) {
		auto& n_ary = static_cast<ast::NAryNode&>(n);
		for (auto& child : n_ary.get_children()) {
			calculate_sequence_depths(*child.get(), d);
		}
		return;
	}

	if (ast::is_node_ternary(n_type)) {
		auto& ternary = static_cast<ast::TernaryNode&>(n);
		calculate_sequence_depths(*ternary.get_first_child().get(), d);
		calculate_sequence_depths(*ternary.get_second_child().get(), d);
		calculate_sequence_depths(*ternary.get_third_child().get(), d);
		return;
	}

	if (ast::is_node_binary(n_type)) {
		if (n_type == ast::node_type_e::Sequence) {
			auto& seq = static_cast<ast::SequenceNode&>(n);
			seq.set_depth(d);
			calculate_sequence_depths(*seq.get_left_child().get(), d + 1);
			calculate_sequence_depths(*seq.get_right_child().get(), d + 1);
		}
		else {
			auto& binary = static_cast<ast::BinaryNode&>(n);
			calculate_sequence_depths(*binary.get_left_child().get(), d);
			calculate_sequence_depths(*binary.get_right_child().get(), d);
		}
		return;
	}

	if (ast::is_node_unary(n_type)) {
		auto& unary = static_cast<ast::UnaryNode&>(n);
		calculate_sequence_depths(*unary.get_child().get(), d);
		return;
	}
}

} // namespace parser
} // namespace ale
