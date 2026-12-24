#pragma once
#include<include.hpp>

struct SemanticError {
	size_type line = 0;
	size_type column = 0;
	IString message;
	IString fragment;

	SemanticError() = default;
	SemanticError(size_type line, size_type column, const IString& fragment, const IString& message)
		: line(line), column(column), message(message), fragment(fragment) {
	}
};