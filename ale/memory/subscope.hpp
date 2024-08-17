/*********************************************************************
 *
 * ALE language -- an interpreted programming language
 * Copyright (C) 2024 Lluís Alemany Puig
 *
 * This file is part of the implementation of ALE. The full code is
 * available at:
 *
 *     https://github.com/lluisalemanypuig/alelang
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

// C++ includes
#include <optional>
#include <string>
#include <map>
#include <any>

namespace ale {
namespace memory {

/// Data associated to each variable name.
struct variable_value {
	/// The actual value that the variable holds.
	std::any value;
	/// Whether or not the variable is declared with 'const'.
	bool is_constant;
};

/**
 * @brief Subscope class.
 *
 * This implements a simple association of variable names (std::string) to their
 * value (@ref ale::memory::variable_value). Variables can be constant or
 * mutable.
 */
class subscope {
public:
	/* MODIFIERS */

	/**
	 * @brief Adds a new non-constant variable to this subscope.
	 * @param s Variable name.
	 * @param a Value of the variable.
	 */
	void declare_variable(std::string&& s, std::any&& a) noexcept;

	/**
	 * @brief Adds a new constant variable to this subscope.
	 * @param s Variable name.
	 * @param a Value of the variable.
	 */
	void declare_constant_variable(std::string&& s, std::any&& a) noexcept;

	/**
	 * @brief Sets the value of a (non-constant) variable in this subscope.
	 * @param s Variable name.
	 * @param a Value of the variable.
	 */
	void set_variable_value(const std::string& s, std::any&& a) noexcept;

	/* GETTERS */

	/**
	 * @brief Gets the value of a non-constant variable.
	 * @param s The name of the variable to look for.
	 * @returns The value of the variable if it exists.
	 */
	std::optional<variable_value> get_variable(const std::string& s) const noexcept;

	/// Does variable @e s exist?
	bool variable_exists(const std::string& s) const noexcept {
		return find(s) != m_variables.end();
	}

private:

	/// Useful typedef.
	typedef std::map<std::string, variable_value> Collection;

	/// Find a variable @e s.
	Collection::const_iterator find(const std::string& s) const noexcept {
		return m_variables.find(s);
	}
	/// Find a variable @e s.
	Collection::iterator find(const std::string& s) noexcept {
		return m_variables.find(s);
	}

private:
	/// The collection of non-constant variables in this subscope.
	Collection m_variables;
};

} // -- namespace memory
} // -- namespace ale
