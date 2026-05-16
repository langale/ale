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

#include <cstdint>

namespace ale {
namespace parser {

enum class rule_e : std::uint8_t {
	Parse_Variable_Literal_Subscripted,
	Parse_Variable_Literal,

	Parse_Sequence,
	Parse_Sequence_Nested_Simple,
	Parse_Sequence_Nested_Recursive,
	Parse_Sequence_Nested,

	Parse_Compound_Sequence_Types,
	Parse_Compound_Single_Variable,
	Parse_Compound_Multiple_Variable,
	Parse_Compound_Multiple_Expressions_Boolean,

	Parse_Comma_List_Expressions_Boolean,
	Parse_Comma_List_Variables,

	Parse_Expression_Arithmetic_7,
	Parse_Expression_Arithmetic_6,
	Parse_Expression_Arithmetic_5,
	Parse_Expression_Arithmetic_4,
	Parse_Expression_Arithmetic_3,
	Parse_Expression_Arithmetic_2,
	Parse_Expression_Arithmetic_1,
	Parse_Expression_Arithmetic,

	Parse_Expression_Boolean_6,
	Parse_Expression_Boolean_5,
	Parse_Expression_Boolean_4,
	Parse_Expression_Boolean_3,
	Parse_Expression_Boolean_2,
	Parse_Expression_Boolean_1,
	Parse_Expression_Boolean,

	Parse_If_Statement,

	Parse_While_Statement,

	Parse_Declaration,
	Parse_Assignation,

	Parse_Instruction_Block,
	Parse_Element,
	Parse_Function,
	Parse_Program,

	None
};

} // namespace parser
} // namespace ale
