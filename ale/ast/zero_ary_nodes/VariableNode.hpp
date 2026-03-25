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

#include <memory>
#include <string>

#include <ale/ast/utils/node_type_enum.hpp>
#include <ale/ast/ZeroAryNode.hpp>

namespace ale {
namespace ast {

/// Node containing the name of a variable.
class VariableNode : public ZeroAryNode {
public:

	/// Constructor.
	VariableNode() noexcept
		: ZeroAryNode()
	{ }
	/// Deleted copy constructor.
	VariableNode(const VariableNode&) noexcept = delete;
	/// Deleted move constructor.
	VariableNode(VariableNode&&) noexcept = delete;
	/// Deleted copy assignment operator.
	VariableNode& operator= (const VariableNode&) noexcept = delete;
	/// Deleted move assignment operator.
	VariableNode& operator= (VariableNode&&) noexcept = delete;
	/// Default destructor.
	~VariableNode() noexcept override = default;

	/* MODIFIERS */

	void clear() noexcept override { }

	/* SETTERS */

	/// Sets the variable name to this node.
	void set_variable_name(std::string&& v) noexcept
	{
		m_name = std::move(v);
		// TODO: write a check that ensures that the variable's name is not empty
	}
	/// Sets the variable name to this node.
	void set_variable_name(const std::string& v) noexcept
	{
		m_name = v;
		// TODO: write a check that ensures that the variable's name is not empty
	}

	/* GETTERS */

	/**
	 * @brief The name of this variable.
	 * @returns A constant reference to the std::string that contains the name
	 * of the variable.
	 */
	[[nodiscard]] const std::string& get_variable_name() const noexcept
	{
		return m_name;
	}
	/**
	 * @brief The name of this variable.
	 * @returns A non-constant reference to the std::string that contains the
	 * name of the variable.
	 */
	[[nodiscard]] std::string& get_variable_name() noexcept
	{
		return m_name;
	}

	[[nodiscard]] node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Variable;
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override
	{
		auto n = std::make_unique<VariableNode>();
		n->set_variable_name(m_name);
		return n;
	}

	/* OTHERS */

	void
	print_tree_xml(std::ostream& os, const std::string& tab = "") const override
	{
		os << tab << "<node type=\"" << get_node_type() << "\" m_name=\""
		   << m_name << "\"></node>\n";
	}

private:

	/// The name of this variable.
	std::string m_name;
};

/// Factory method to create a variable node.
[[nodiscard]] inline std::unique_ptr<VariableNode>
make_variable_node(std::string&& v) noexcept
{
	auto n = std::make_unique<VariableNode>();
	n->set_variable_name(std::move(v));
	return n;
}
/// Factory method to create a variable node.
[[nodiscard]] inline std::unique_ptr<VariableNode>
make_variable_node(const std::string& v) noexcept
{
	auto n = std::make_unique<VariableNode>();
	n->set_variable_name(v);
	return n;
}

} // namespace ast
} // namespace ale
