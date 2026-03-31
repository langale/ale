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

#include <ale/ast/zero_ary_nodes/literal_nodes/LiteralNumericNode.hpp>

namespace ale {
namespace ast {

class LiteralDecimalNode : public LiteralNumericNode<double> {
public:

	/// Constructor.
	LiteralDecimalNode() noexcept
		: LiteralNumericNode<double>()
	{ }
	/// Deleted copy constructor.
	LiteralDecimalNode(const LiteralDecimalNode&) noexcept = delete;
	/// Deleted move constructor.
	LiteralDecimalNode(LiteralDecimalNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	LiteralDecimalNode& operator= (const LiteralDecimalNode&) noexcept = delete;
	/// Deleted move assignment operator.
	LiteralDecimalNode& operator= (LiteralDecimalNode&&) noexcept = delete;
	/// Default destructor.
	~LiteralDecimalNode() noexcept override = default;

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Literal_Decimal;
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto literal = std::make_unique<LiteralDecimalNode>();
		literal->set_value(m_value);
		return literal;
	}

	/* OTHERS */

	void print_tree_xml(
		std::ostream& os, const std::string& tab = ""
	) const override;
};

} // namespace ast
} // namespace ale
