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

#include <ostream>

#include <ale/ast/NAryNode.hpp>

namespace ale {
namespace ast {

/**
 * @brief Subscripted variable node.
 *
 * This implements the operation of subcripting a variable such as 'x_{1}'.
 */
class SubscriptedVariableNode : public NAryNode {
public:

	/// Constructor.
	SubscriptedVariableNode() noexcept
		: NAryNode()
	{ }
	/// Deleted copy constructor.
	SubscriptedVariableNode(const SubscriptedVariableNode&) noexcept = delete;
	/// Deleted move constructor.
	SubscriptedVariableNode(SubscriptedVariableNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	SubscriptedVariableNode&
	operator= (const SubscriptedVariableNode&) noexcept = delete;
	/// Deleted move assignment operator.
	SubscriptedVariableNode&
	operator= (SubscriptedVariableNode&&) noexcept = delete;
	/// Default destructor.
	~SubscriptedVariableNode() noexcept override = default;

	/* SETTERS */

	/// Sets the name of the variable of this subscripted variable.
	void set_variable_name(std::string&& s) noexcept
	{
		m_variable_name = std::move(s);
	}
	/// Sets the name of the variable of this subscripted variable.
	void set_variable_name(const std::string& s)
	{
		m_variable_name = s;
	}

	void set_indices_order(std::vector<size_t>&& idxs) noexcept
	{
		m_indices_order = std::move(idxs);
	}
	void set_indices_order(const std::vector<size_t>& idxs)
	{
		m_indices_order = idxs;
	}
	void set_default_indices_order()
	{
		const auto n = m_children.size();
		m_indices_order.resize(n);
		for (size_t i = 0; i < n; ++i) {
			m_indices_order[i] = n - i - 1;
		}
	}

	/* GETTERS */

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Subscripted_Variable;
	}

	[[nodiscard]] const std::string& get_variable_name() const noexcept
	{
		return m_variable_name;
	}
	[[nodiscard]] const std::vector<size_t>& get_indices_order() const noexcept
	{
		return m_indices_order;
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto variable = std::make_unique<SubscriptedVariableNode>();
		for (const auto& child : m_children) {
			variable->push_node(child->clone(), false);
		}
		variable->m_variable_name = get_variable_name();
		return variable;
	}

	/* OTHERS */

	void print_tree_xml(
		std::ostream& os, const std::string& tab = ""
	) const override;

private:

	/// The name of the variable of this subscripted variable.
	std::string m_variable_name;

	/// The order of the subscripts.
	std::vector<size_t> m_indices_order;
};

} // namespace ast
} // namespace ale
