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

#pragma once

#include <ale/ast/ZeroAryNode.hpp>

namespace ale {
namespace ast {

template <typename type_t>
concept is_literal_c =
	std::is_integral_v<type_t> or std::is_floating_point_v<type_t> or
	std::is_same_v<type_t, std::string>;

/// Node containing a literal value.
template <is_literal_c type_t>
class LiteralNode : public ZeroAryNode {
public:

	/// Constructor.
	LiteralNode() noexcept
		: ZeroAryNode()
	{ }
	/// Deleted copy constructor.
	LiteralNode(const LiteralNode&) noexcept = delete;
	/// Deleted move constructor.
	LiteralNode(LiteralNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	LiteralNode& operator= (const LiteralNode&) noexcept = delete;
	/// Deleted move assignment operator.
	LiteralNode& operator= (LiteralNode&&) noexcept = delete;
	/// Default destructor.
	~LiteralNode() noexcept override = default;

	/* MODIFIERS */

	void clear() noexcept override { }

	/* SETTERS */

	void set_value(type_t v) noexcept
	{
		m_value = std::move(v);
	}

	/* GETTERS */

	[[nodiscard]] type_t get_value() const noexcept
	{
		return m_value;
	}

	/* OTHERS */

	void
	print_tree_xml(std::ostream& os, const std::string& tab = "") const override
	{
		os << tab << "<node type=\"" << get_node_type() << "\" m_value=\""
		   << m_value << "\"></node>\n";
	}

protected:

	type_t m_value;
};

} // namespace ast
} // namespace ale
