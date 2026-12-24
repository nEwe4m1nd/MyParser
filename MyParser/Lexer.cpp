#include"Lexer.hpp"


Lexer::Lexer(const char* filename, HashTable& table, IVector<LexError>& errorList)
    : file(filename), hashTable(table), errors(errorList) {
}

Lexer::~Lexer() {
    if (file.is_open()) {
        file.close();
    }
}


int Lexer::peekChar() {
    return file.peek();
}


char Lexer::getChar() {
	int symbol = file.get();
	if (symbol == '\n') {
		currentLine++;
		currentColumn = 1;
	}
	else if (symbol != EOF) {
		currentColumn++;
	}
	return static_cast<char>(symbol);
}


bool Lexer::isAlpha(int ch) const noexcept {
	return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}


bool Lexer::isDigit(int ch) const noexcept {
	return (ch >= '0' && ch <= '9');
}


bool Lexer::isSpace(int ch) const noexcept {
	return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

bool Lexer::isOperator(int ch) const noexcept {
	return ch == '+' || ch == '-' || ch == '=';
}

bool Lexer::isDelimiter(int ch) const noexcept {
	return ch == ',' || ch == '(' || ch == ')';
}

bool Lexer::isSeparator(int ch) const noexcept {
	return ch == EOF ||isSpace(ch) || isOperator(ch) || isDelimiter(ch);
}


TokenType Lexer::checkKeyword(const IString& word) const {
	if (word == "PROGRAM") { return TokenType::KW_PROGRAM; }
	if (word == "END") { return TokenType::KW_END; }
	if (word == "INTEGER") { return TokenType::KW_INTEGER; }
	if (word == "REAL") { return TokenType::KW_REAL; }
	if (word == "CALL") { return TokenType::KW_CALL; }
	return TokenType::IDENTIFIER;
}	


TokenType Lexer::getOperatorOrDelimiterTokenType(int ch) const noexcept {
	switch (ch) {
	case '=': return TokenType::OP_ASSIGN;
	case '+': return TokenType::OP_PLUS;
	case '-': return TokenType::OP_MINUS;
	case ',': return TokenType::DELIMETER_COMMA;
	case '(': return TokenType::DELIMETER_LPAREN;
	case ')': return TokenType::DELIMETER_RPAREN;
	default:  return TokenType::UNKNOWN;
	}
}

Token Lexer::getNextToken() {
	State state = State::START;
	IString buffer;
	IString errorMessage;
	size_type startLine = currentLine;
	size_type startColumn = currentColumn;

	while (true) {
		
		int ch = peekChar();

		switch (state)
		{
		case Lexer::State::START:

			if (ch == EOF) {
				return Token{ TokenType::END_OF_FILE, IString("END_OF_FILE"), currentLine, currentColumn };
			}
			if (isSpace(ch)) {
				getChar();
				break;
			}

			startLine = currentLine;
			startColumn = currentColumn;

			if (isAlpha(ch)) {
				buffer += IString(1, getChar());
				state = State::IN_WORD;
			}
			else if (ch == '0') {
				buffer += IString(1, getChar());
				state = State::IN_ZERO;
			}
			else if (isDigit(ch)) {
				buffer += IString(1, getChar());
				state = State::IN_INTEGER;
			}
			else if (isOperator(ch) || isDelimiter(ch)) {
				char op = getChar();
				Token token{ getOperatorOrDelimiterTokenType(op), IString(1, op), startLine, startColumn, 0 };
				hashTable.push(token);
				return token;
			}
			else {
				errorMessage = "Invalid character";
				state = State::IN_ERROR;
			}
			break;

		case Lexer::State::IN_WORD:

			if (isAlpha(ch)) {
				buffer += IString(1, getChar());
			}
			else if (isSeparator(ch)) {
				TokenType type = checkKeyword(buffer);
				Token token{ type, buffer, startLine, startColumn, 0 };
				hashTable.push(token);
				return token;
			}
			else {
				errorMessage = "Invalid character in identifier";
				state = State::IN_ERROR;
			}
			break;

		case Lexer::State::IN_ZERO:
			if (isSeparator(ch)) {
				Token token{ TokenType::INTEGER_CONSTANT, buffer, startLine, startColumn, 0 };
				hashTable.push(token);
				return token;
			}
			else if (ch == '.') {
				buffer += IString(1, getChar());
				state = State::IN_REAL_DOT;
			}
			else {
				errorMessage = "Leading zero is not allowed in integer constant";
				state = State::IN_ERROR;
			}
			break;

		case Lexer::State::IN_INTEGER:

			if (isDigit(ch)) {
				buffer += IString(1, getChar());
			}
			else if (ch == '.') {
				buffer += IString(1, getChar());
				state = State::IN_REAL_DOT;
			}
			else if (isSeparator(ch)) {
				Token token{ TokenType::INTEGER_CONSTANT, buffer, startLine, startColumn, 0 };
				hashTable.push(token);
				return token;
			}
			else {
				errorMessage = "Invalid character in integer constant";
				state = State::IN_ERROR;
			}
			break;

		case Lexer::State::IN_REAL_DOT:
			if (isDigit(ch)) {
				buffer += IString(1, getChar());
				state = State::IN_REAL;
			}
			else {
				errorMessage = "Awaiting digit after decimal point";
				state = State::IN_ERROR;
			}
			break;

		case Lexer::State::IN_REAL:
			if (isDigit(ch)) {
				buffer += IString(1, getChar());
			}
			else if (isSeparator(ch)) {
				Token token{ TokenType::REAL_CONSTANT, buffer, startLine, startColumn, 0 };
				hashTable.push(token);
				return token;
			}
			else {
				errorMessage = "Incorrect format for real constant";
				state = State::IN_ERROR;
			}
			break;

		case Lexer::State::IN_ERROR:
			if (!isSeparator(ch)) {
				buffer += IString(1, getChar());
			}
			else {
				LexError error{ startLine, startColumn, buffer, errorMessage };
				errors.push_back(error);
				buffer = IString();
				errorMessage = IString();
				state = State::START;
			}
			break;
			
		}

	}
}