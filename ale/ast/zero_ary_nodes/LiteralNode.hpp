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

#include <optional>
#include <ostream>
#include <memory>
#include <any>

#include <ale/ast/node_type_enum.hpp>
#include <ale/ast/ZeroAryNode.hpp>

namespace ale {
namespace ast {

/// Node containing a literal value.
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

	/// Sets an integer value to this node.
	template <typename type_t>
	void set_value(type_t&& v) noexcept
	{
		m_value = std::forward<type_t>(v);
	}

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Literal;
	}

	[[nodiscard]] const std::any& get_value() const noexcept
	{
		return m_value;
	}

	/* OTHERS */

	void print_tree_id(std::ostream& os) const override;

private:

	/// The value held in this node.
	std::any m_value;
};

/// Factory method to create a literal node.
[[nodiscard]] inline std::unique_ptr<LiteralNode> make_literal_node(std::any&& v
) noexcept
{
	auto n = std::make_unique<LiteralNode>();
	n->set_value(std::move(v));
	return n;
}

} // namespace ast
} // namespace ale
