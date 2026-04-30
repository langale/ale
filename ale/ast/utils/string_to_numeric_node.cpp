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

#if defined DEBUG
#include <cassert>
#endif
#include <string>

#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralUnsignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralSignedIntegerNode.hpp>
#include <ale/ast/zero_ary_nodes/literal_nodes/numeric_nodes/LiteralDecimalNode.hpp>
#include <ale/utils/string_to_numeric.hpp>

namespace ale {
namespace ast {

std::unique_ptr<LiteralUnsignedIntegerNode>
unsigned_integer_node_from_string(const std::string& s, const bits_e b)
{
#if defined DEBUG
	assert(s.find('.') == std::string::npos);
	assert(s.find('-') == std::string::npos);
#endif
	if (const auto r = utils::parse_value<uint64_t>(s); r.has_value()) {
		auto n = std::make_unique<LiteralUnsignedIntegerNode>();
		n->set_value(*r);
		n->set_num_bits(b);
		return n;
	}
	return nullptr;
}

std::unique_ptr<LiteralSignedIntegerNode>
signed_integer_node_from_string(const std::string& s, const bits_e b)
{
#if defined DEBUG
	assert(s.find('.') == std::string::npos);
	assert(s.find('-') != std::string::npos);
#endif
	if (const auto r = utils::parse_value<int64_t>(s); r.has_value()) {
		auto n = std::make_unique<LiteralSignedIntegerNode>();
		n->set_value(*r);
		n->set_num_bits(b);
		return n;
	}
	return nullptr;
}

std::unique_ptr<LiteralDecimalNode>
decimal_node_from_string(const std::string& s, const bits_e b)
{
#if defined DEBUG
	assert(s.find('.') != std::string::npos);
#endif
	if (const auto r = utils::parse_value<std::float64_t>(s); r.has_value()) {
		auto n = std::make_unique<LiteralDecimalNode>();
		n->set_value(*r);
		n->set_num_bits(b);
		return n;
	}
	return nullptr;
}

} // namespace ast
} // namespace ale
