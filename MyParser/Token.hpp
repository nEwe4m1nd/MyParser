#pragma once
#include<include.hpp>

enum class TokenType {
	//KEWORDS
	KW_PROGRAM,
	KW_END,
	KW_INTEGER,
	KW_REAL,
	KW_CALL,

	//IDENTIFIERS
	IDENTIFIER,
	INTEGER_CONSTANT,
	REAL_CONSTANT,

	//OPERATORS
	OP_ASSIGN,
	OP_PLUS,
	OP_MINUS,

	//DELIMITERS
	DELIMETER_COMMA,
	DELIMETER_LPAREN,
	DELIMETER_RPAREN,

	//OTHERS
	UNKNOWN,
	END_OF_FILE
};

struct Token
{
	TokenType type = TokenType::UNKNOWN;
	IString lexeme;
	size_type line = 0;
	size_type column = 0;
	size_type hashIndex = 0;
};

inline const char* tokenTypeToString(TokenType type) {
	switch (type) {
	case TokenType::KW_PROGRAM:
	case TokenType::KW_END:
	case TokenType::KW_INTEGER:
	case TokenType::KW_REAL:
	case TokenType::KW_CALL:
		return "KEYWORD";

	case TokenType::IDENTIFIER:
		return "IDENTIFIER";

	case TokenType::INTEGER_CONSTANT:
		return "INT_CONST";

	case TokenType::REAL_CONSTANT:
		return "REAL_CONST";

	case TokenType::OP_ASSIGN:
	case TokenType::OP_PLUS:
	case TokenType::OP_MINUS:
		return "OPERATOR";

	case TokenType::DELIMETER_COMMA:
	case TokenType::DELIMETER_LPAREN:
	case TokenType::DELIMETER_RPAREN:
		return "DELIMITER";

	case TokenType::END_OF_FILE:
		return "END_OF_FILE";

	default:
		return "UNKNOWN";
	}
}