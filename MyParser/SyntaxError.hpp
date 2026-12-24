#pragma once
#include<include.hpp>

struct SyntaxError {
	IString message;
	size_type line = 0;
	size_type column = 0;
	IString fragment;

	SyntaxError() = default;
	SyntaxError(size_type line, size_type column, const IString& message, const IString& fragment)
		: message(message), line(line), column(column), fragment(fragment) {}
};