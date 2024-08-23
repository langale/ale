TEMPLATE = lib

VERSION_MAJOR = 99.99
VERSION_BUILD = 99
VERSION = $${VERSION_MAJOR}.$${VERSION_BUILD}

CONFIG += c++20
CONFIG -= app_bundle
CONFIG -= qt
QT -= core gui

QMAKE_CXXFLAGS +=			\
	-Wall					\
	-Wextra					\ # reasonable and standard
	-Wshadow				\ # warn if a variable declaration shadows one from
							\ # a parent context
	-Wnon-virtual-dtor		\ # warn if a class with virtual functions has
							\ # non-virtual destructors
	-Wold-style-cast		\ # warn for c-style casts
	-Wcast-align			\ # warn for potential performance problem casts
	-Wunused				\ # warn on anything being unused
	-Woverloaded-virtual	\ # warn if a virtual is overloaded (not overridden)
	-Wpedantic				\ # warn if non-standard C++ is used
	-Wconversion			\ # warn on type conversions that may lose data
	-Wsign-conversion		\ # warn on sign conversions
	-Wnull-dereference		\ # warn if a null dereference is detected
	-Wdouble-promotion		\ # warn if float is implicitly promoted to double
	-Wformat=2				\ # warn on security issues around functions that
							\ # format output
	-Wduplicated-cond		\ # warn if if-then-else chan has duplicated conditions
	-Wduplicated-branches	\ # warn if if-then-else have duplicated code
	-Wlogical-op			\ # warn about logical operations being used where
							\ # bitwise were probably prefered
	-Wuseless-cast			\ # warn if you perform a cast to the same type
	-Wrestrict

QMAKE_CXXFLAGS_DEBUG += -DDEBUG -D_GLIBCXX_DEBUG -Og
QMAKE_CXXFLAGS_RELEASE -= -O2
QMAKE_CXXFLAGS_RELEASE += -UDEBUG -DNDEBUG -fstrict-aliasing -O3

QMAKE_LFLAGS += -fPIC -O3 -Wl,-O3
QMAKE_LFLAGS_RELEASE += -DNDEBUG -UDEBUG
QMAKE_LFLAGS_DEBUG += -DDEBUG -D_GLIBCXX_DEBUG

equals(ADDRESS_SANITIZER, "YES") {
	# not to be used in combination with valgrind
	QMAKE_CXXFLAGS += -fsanitize=address
	LIBS += -lasan
}

INCLUDEPATH += ..

SOURCES += \
	ast/binary_node.cpp \
	ast/binary_nodes/assignation_node.cpp \
	ast/binary_nodes/declaration_node.cpp \
	ast/binary_nodes/variable_sequence_node.cpp \
	ast/binary_nodes/while_loop_node.cpp \
	ast/n_ary_node.cpp \
	ast/n_ary_nodes/arithmetic/arithmetic_addition_node.cpp \
	ast/n_ary_nodes/arithmetic/arithmetic_division_node.cpp \
	ast/n_ary_nodes/arithmetic/arithmetic_exponentiation_node.cpp \
	ast/n_ary_nodes/arithmetic/arithmetic_modulus_node.cpp \
	ast/n_ary_nodes/arithmetic/arithmetic_multiplication_node.cpp \
	ast/n_ary_nodes/arithmetic/arithmetic_subtraction_node.cpp \
	ast/n_ary_nodes/arithmetic_node.cpp \
	ast/n_ary_nodes/comma_separated_group_node.cpp \
	ast/n_ary_nodes/comparison/comparison_equal_node.cpp \
	ast/n_ary_nodes/comparison/comparison_greater_equal_node.cpp \
	ast/n_ary_nodes/comparison/comparison_greater_than_node.cpp \
	ast/n_ary_nodes/comparison/comparison_less_equal_node.cpp \
	ast/n_ary_nodes/comparison/comparison_less_than_node.cpp \
	ast/n_ary_nodes/comparison/comparison_not_equal_node.cpp \
	ast/n_ary_nodes/comparison_node.cpp \
	ast/n_ary_nodes/logical/logical_and_node.cpp \
	ast/n_ary_nodes/logical/logical_or_node.cpp \
	ast/n_ary_nodes/logical_node.cpp \
	ast/n_ary_nodes/subscope_modifier_node.cpp \
	ast/n_ary_nodes/subscripted_variable_node.cpp \
	ast/ternary_node.cpp \
	ast/ternary_nodes/if_else_node.cpp \
	ast/unary_node.cpp \
	ast/unary_nodes/negation_node.cpp \
	ast/unary_nodes/negative_node.cpp \
	ast/unary_nodes/positive_node.cpp \
	ast/zero_ary_node.cpp \
	ast/zero_ary_nodes/false_node.cpp \
	ast/zero_ary_nodes/literal_node.cpp \
	ast/zero_ary_nodes/true_node.cpp \
	ast/zero_ary_nodes/variable_node.cpp \
	lexer/lexer.cpp \
	lexer/read_file.cpp \
	memory/memory.cpp \
	memory/scope.cpp \
	memory/subscope.cpp \
	parser/arithmetic_expression.cpp \
	parser/assignation_declaration.cpp \
	parser/boolean_expression.cpp \
	parser/if_else_statement.cpp \
	parser/parser.cpp \
	parser/variable_sequence.cpp \
	parser/variables.cpp \
	parser/while_loop_statement.cpp \
	program.cpp

HEADERS += \
	ast/binary_node.hpp \
	ast/binary_nodes/assignation_node.hpp \
	ast/binary_nodes/declaration_node.hpp \
	ast/binary_nodes/variable_sequence_node.hpp \
	ast/binary_nodes/while_loop_node.hpp \
	ast/n_ary_node.hpp \
	ast/n_ary_nodes/arithmetic/arithmetic_addition_node.hpp \
	ast/n_ary_nodes/arithmetic/arithmetic_division_node.hpp \
	ast/n_ary_nodes/arithmetic/arithmetic_exponentiation_node.hpp \
	ast/n_ary_nodes/arithmetic/arithmetic_modulus_node.hpp \
	ast/n_ary_nodes/arithmetic/arithmetic_multiplication_node.hpp \
	ast/n_ary_nodes/arithmetic/arithmetic_subtraction_node.hpp \
	ast/n_ary_nodes/arithmetic_node.hpp \
	ast/n_ary_nodes/comma_separated_group_node.hpp \
	ast/n_ary_nodes/comparison/comparison_greater_than_node.hpp \
	ast/n_ary_nodes/comparison/comparison_less_equal_node.hpp \
	ast/n_ary_nodes/comparison/comparison_less_than_node.hpp \
	ast/n_ary_nodes/comparison/comparison_equal_node.hpp \
	ast/n_ary_nodes/comparison/comparison_greater_equal_node.hpp \
	ast/n_ary_nodes/comparison/comparison_not_equal_node.hpp \
	ast/n_ary_nodes/comparison_node.hpp \
	ast/n_ary_nodes/logical/logical_and_node.hpp \
	ast/n_ary_nodes/logical/logical_or_node.hpp \
	ast/n_ary_nodes/logical_node.hpp \
	ast/n_ary_nodes/subscope_modifier_node.hpp \
	ast/n_ary_nodes/subscripted_variable_node.hpp \
	ast/node.hpp \
	ast/node_type.hpp \
	ast/ternary_node.hpp \
	ast/ternary_nodes/if_else_node.hpp \
	ast/unary_node.hpp \
	ast/unary_nodes/negation_node.hpp \
	ast/unary_nodes/negative_node.hpp \
	ast/unary_nodes/positive_node.hpp \
	ast/zero_ary_node.hpp \
	ast/zero_ary_nodes/false_node.hpp \
	ast/zero_ary_nodes/literal_node.hpp \
	ast/zero_ary_nodes/true_node.hpp \
	ast/zero_ary_nodes/variable_node.hpp \
	detail/any_output.hpp \
	detail/any_type.hpp \
	detail/macros.hpp \
	lexer/lexer.hpp \
	lexer/token_type.hpp \
	lexer/token_vector.hpp \
	logger.hpp \
	memory/memory.hpp \
	memory/scope.hpp \
	memory/subscope.hpp \
	parser/arithmetic_expression.hpp \
	parser/assignation_declaration.hpp \
	parser/boolean_expression.hpp \
	parser/if_else_statement.hpp \
	parser/parser.hpp \
	parser/result.hpp \
	parser/variable_sequence.hpp \
	parser/variables.hpp \
	parser/while_loop_statement.hpp \
	program.hpp
