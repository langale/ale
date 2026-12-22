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

#include <ale/ast/structure-nodes/function-node.hpp>

#include <memory>

#include <ale/ast/utils/node-type-to-string.hpp>

namespace ale {
namespace ast {

/* OTHERS */

void FunctionNode::clear() noexcept {
	/// TODO: clear the parameter nodes
	m_body->clear();
}

std::unique_ptr<Node> FunctionNode::clone() const
{
	auto seq = std::make_unique<FunctionNode>();
	seq->m_name = m_name;
	seq->m_return_type = m_return_type;
	/// TODO: set parameters of the function
	seq->set_body(get_body()->clone());
	return seq;
}

} // namespace ast
} // namespace ale
