/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *      https://github.com/LAL-project/linear-arrangement-library.git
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
 *     https://github.com/lluisalemanypuig/alelang
 *
 ********************************************************************/

#pragma once

// C++ includes
#include <memory>
#include <vector>

// ale includes
#include <ale/logger.hpp>
#include <ale/ast/node.hpp>
#include <ale/memory/memory.hpp>

namespace ale {

/**
 * @brief The program class.
 *
 * This class stores
 * - all the instructions contained in the program
 * - the internal state of the program (variables and their values).
 */
class program {
public:
	/// Constructor.
	program() noexcept;
	/// Default destructor.
	~program() noexcept {
		clear();
	}

	/// Deleted copy constructor.
	program(program& p) noexcept = delete;
	/// Default move constructor.
	program(program&& p) noexcept = default;

	/// Deleted copy assignment operator.
	program& operator= (program& p) noexcept = delete;
	/// Default move assignment operator.
	program& operator= (program&& p) noexcept = default;

	/* MODIFIERS */

	/// Clear the memory allocated by program.
	void clear() noexcept;

	/**
	 * @brief Adds an instruction to the program.
	 * @param n Input node.
	 * @post Ownership of @e n is taken by this class.
	 */
	void push_node(std::unique_ptr<AST::nodes::node> n) noexcept;

	/* GETTERS */

	/// Returns the memory of this program.
	std::shared_ptr<memory::memory> get_memory() noexcept { return m_memory; }

	/* OTHER */

	/// Execute this program.
	void run_program(stream& os) noexcept;

	/// Output a program in a string format to an output stream.
	void print_code(stream& os) const noexcept;

	/// Output a program in a tree (AST) format to an output stream.
	void print_tree(stream& os) const noexcept;

private:
	/// All the instructions in this program.
	std::vector<std::unique_ptr<AST::nodes::node>> m_instructions;
	/// This program's memory.
	std::shared_ptr<memory::memory> m_memory;
};

} // -- namespace ale
