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

#include <vector>

#include <ale/ast/hybrid-node.hpp>

namespace ale {
namespace ast {

class FunctionNode : public HybridNode {
public:

	constexpr FunctionNode() noexcept
		: HybridNode()
	{ }
	FunctionNode(const FunctionNode&) noexcept = delete;
	FunctionNode(FunctionNode&&) noexcept = delete;
	FunctionNode& operator= (const FunctionNode&) noexcept = delete;
	FunctionNode& operator= (FunctionNode&&) noexcept = delete;
	~FunctionNode() noexcept override = default;

	void clear() noexcept;

	/* SETTERS */

	void set_name(std::string&& name) noexcept
	{
		m_name = std::move(name);
	}
	void set_return_type(std::string&& type) noexcept
	{
		m_return_type = std::move(type);
	}

	void set_body(std::unique_ptr<Node> b) noexcept
	{
		m_body = std::move(b);
	}

	/* GETTERS */

	[[nodiscard]] constexpr node_type_e get_node_type() const noexcept override
	{
		return node_type_e::Function;
	}

	[[nodiscard]] const std::string& get_name() const noexcept
	{
		return m_name;
	}
	[[nodiscard]] const std::string& get_return_type() const noexcept
	{
		return m_return_type;
	}

	[[nodiscard]] const std::unique_ptr<Node>& get_body() const noexcept
	{
		return m_body;
	}

	[[nodiscard]] std::unique_ptr<Node> clone() const override;

private:

	/// The function's name
	std::string m_name;
	/// The function's return type
	std::string m_return_type;

	/// The function's parameters.
	/// TODO: replace 'char' with actual type
	std::vector<char> m_parameters;

	/// The body of the function
	std::unique_ptr<Node> m_body;
};

} // namespace ast
} // namespace ale
