#include <include.hpp>
#include "Parser.hpp"

Parser::Parser(Lexer& lexer, IVector<SyntaxError>& errorList, IVector<Token>& history, SemanticAnalyzer& sem)
	: lexer(lexer), errors(errorList), tokenHistory(history), semantic(sem) {
	currentTokem = lexer.getNextToken();
	tokenHistory.push_back(currentTokem);
}

const Token& Parser::currentToken() const {
	return currentTokem;
}

const Token& Parser::peekNextToken(size_type offset) {
	if (!hasNextToken) {
		nextToken = lexer.getNextToken();
		tokenHistory.push_back(nextToken);
		hasNextToken = true;
	}
	return nextToken;
}

bool Parser::isAtEnd() const {
	return currentToken().type == TokenType::END_OF_FILE;
}

void Parser::advance() {
	if (isAtEnd()) {
		return;
	}
	if (hasNextToken) {
		currentTokem = nextToken;
		hasNextToken = false;
	}
	else {
		currentTokem = lexer.getNextToken();
		tokenHistory.push_back(currentTokem);
	}
}

void Parser::reportError(const Token& token, const IString& message) {
	errors.push_back(SyntaxError(token.line, token.column, message, token.lexeme));
}

TreeNode* Parser::parse() {
	TreeNode* root = parseProgram();
	if (!isAtEnd()) {
		reportError(currentToken(), "Непредвиденные токены после окончания программы.");
	}
	return root;
}

TreeNode* Parser::match(TokenType expectedType, const IString& errorMessage) {
	if (currentToken().type == expectedType) {
		TreeNode* token = new TreeNode(tokenTypeToString(expectedType), currentToken());
		advance();
		return token;
	}
	IString message = "Непредвиденный токен: ";
	message += tokenTypeToString(currentToken().type);
	message += ". Ожидается: ";
	message += tokenTypeToString(expectedType);
	reportError(currentToken(), message);
	return nullptr;
}

void Parser::synchronize() {
	while (!isAtEnd()) {
		TokenType type = currentToken().type;
		if (type == TokenType::KW_INTEGER ||
			type == TokenType::KW_REAL ||
			type == TokenType::KW_END ||
			type == TokenType::KW_CALL) {
			return;
		}
		if (type == TokenType::IDENTIFIER && peekNextToken().type == TokenType::OP_ASSIGN) {
			return;
		}
		advance();
	}
}

TreeNode* Parser::parseProgram() {
	TreeNode* programNode = new TreeNode("Program");
	programNode->addChild(parseBegin());
	programNode->addChild(parseDescriptions());
	programNode->addChild(parseOperators());
	programNode->addChild(parseEnd());
	return programNode;
}

TreeNode* Parser::parseBegin() {
	TreeNode* beginNode = new TreeNode("Begin");
	beginNode->addChild(match(TokenType::KW_PROGRAM, "'PROGRAM'"));

	Token idTok = currentToken();
	TreeNode* idNode = match(TokenType::IDENTIFIER, "Program identifier");
	if (idNode != nullptr) {
		semantic.onBegin(idTok);
	}
	beginNode->addChild(idNode);
	return beginNode;
}

TreeNode* Parser::parseEnd() {
	TreeNode* endNode = new TreeNode("End");
	endNode->addChild(match(TokenType::KW_END, "'END'"));

	Token idTok = currentToken();
	TreeNode* idNode = match(TokenType::IDENTIFIER, "Program identifier");
	if (idNode != nullptr) {
		semantic.onEnd(idTok);
	}
	endNode->addChild(idNode);
	return endNode;
}

TreeNode* Parser::parseDescriptions() {
	TreeNode* descriptionsNode = new TreeNode("Descriptions");
	if (currentToken().type != TokenType::KW_INTEGER &&
		currentToken().type != TokenType::KW_REAL) {

		IString message = "Непредвиденный токен: ";
		message += tokenTypeToString(currentToken().type);
		message += ". Ожидается: 'INTEGER' or 'REAL'.";
		reportError(currentToken(), message);

		synchronize();

		if (currentToken().type != TokenType::KW_INTEGER &&
			currentToken().type != TokenType::KW_REAL) {
			return descriptionsNode;
		}
	}

	descriptionsNode->addChild(parseDescr());

	if (currentToken().type == TokenType::KW_INTEGER ||
		currentToken().type == TokenType::KW_REAL) {
		descriptionsNode->addChild(parseDescriptions());
	}

	return descriptionsNode;
}

TreeNode* Parser::parseDescr() {
	TreeNode* descrNode = new TreeNode("Descr");
	size_type errorCountBefore = errors.size();

	VarType varType = VarType::TYPE_UNKNOWN;
	if (currentToken().type == TokenType::KW_INTEGER) varType = VarType::TYPE_INTEGER;
	else if (currentToken().type == TokenType::KW_REAL) varType = VarType::TYPE_REAL;

	descrNode->addChild(parseType());

	IString varsRpn;
	size_type varCount = 0;
	descrNode->addChild(parseVarList(true, varType, varsRpn, varCount));
	semantic.onDescrFinished(varType, varsRpn, varCount);

	if (errors.size() > errorCountBefore) {
		synchronize();
	}

	return descrNode;
}

TreeNode* Parser::parseType() {
	TreeNode* typeNode = new TreeNode("Type");
	if (currentToken().type == TokenType::KW_INTEGER) {
		typeNode->addChild(match(TokenType::KW_INTEGER, "'INTEGER'"));
	}
	else if (currentToken().type == TokenType::KW_REAL) {
		typeNode->addChild(match(TokenType::KW_REAL, "'REAL'"));
	}
	else {
		IString message = "Непредвиденный токен: ";
		message += tokenTypeToString(currentToken().type);
		message += ". Ожидается: 'INTEGER' or 'REAL'.";
		reportError(currentToken(), message);
		synchronize();
	}
	return typeNode;
}

TreeNode* Parser::parseVarList(bool isDeclaration, VarType declType, IString& outRpn, size_type& count) {
	TreeNode* varListNode = new TreeNode("VarList");

	Token idTok = currentToken();
	TreeNode* idNode = match(TokenType::IDENTIFIER, "Variable identifier");
	if (idNode != nullptr) {
		if (isDeclaration) {
			semantic.onVarDeclared(idTok, declType, outRpn, count);
		}
		else {
			semantic.onCallArg(idTok, outRpn, count);
		}
	}
	varListNode->addChild(idNode);

	if (currentToken().type == TokenType::DELIMETER_COMMA) {
		varListNode->addChild(match(TokenType::DELIMETER_COMMA, "','"));
		varListNode->addChild(parseVarList(isDeclaration, declType, outRpn, count));
	}
	return varListNode;
}

TreeNode* Parser::parseOperators() {
	TreeNode* operatorsNode = new TreeNode("Operators");

	if (currentToken().type != TokenType::KW_CALL &&
		currentToken().type != TokenType::IDENTIFIER) {
		IString message = "Непредвиденный токен: ";
		message += tokenTypeToString(currentToken().type);
		message += ". Ожидается: 'CALL' or an identifier.";
		reportError(currentToken(), message);
		synchronize();

		if (currentToken().type != TokenType::KW_CALL &&
			currentToken().type != TokenType::IDENTIFIER) {
			return operatorsNode;
		}
	}

	operatorsNode->addChild(parseOp());

	if (currentToken().type == TokenType::KW_CALL ||
		(currentToken().type == TokenType::IDENTIFIER && peekNextToken().type == TokenType::OP_ASSIGN)) {
		operatorsNode->addChild(parseOperators());
	}

	return operatorsNode;
}

TreeNode* Parser::parseOp() {
	TreeNode* opNode = new TreeNode("Op");
	size_type errorCountBefore = errors.size();

	if (currentToken().type == TokenType::KW_CALL) {
		opNode->addChild(match(TokenType::KW_CALL, "'CALL'"));

		Token procTok = currentToken();
		TreeNode* procNode = match(TokenType::IDENTIFIER, "Procedure identifier");
		opNode->addChild(procNode);

		opNode->addChild(match(TokenType::DELIMETER_LPAREN, "'('"));

		IString argsRpn;
		size_type argCount = 0;
		opNode->addChild(parseVarList(false, VarType::TYPE_UNKNOWN, argsRpn, argCount));

		opNode->addChild(match(TokenType::DELIMETER_RPAREN, "')'"));

		if (procNode != nullptr) {
			semantic.onCallFinished(procTok, argsRpn, argCount);
		}
	}
	else if (currentToken().type == TokenType::IDENTIFIER) {
		Token leftTok = currentToken();
		opNode->addChild(match(TokenType::IDENTIFIER, "Variable identifier"));
		opNode->addChild(match(TokenType::OP_ASSIGN, "'='"));

		VarType exprType = VarType::TYPE_ERROR;
		IString exprRpn;
		opNode->addChild(parseExpression(exprType, exprRpn));
		semantic.onAssignment(leftTok, exprType, exprRpn);
	}
	else {
		IString message = "Непредвиденный токен: ";
		message += tokenTypeToString(currentToken().type);
		message += ". Ожидается: 'CALL' or an identifier.";
		reportError(currentToken(), message);
		synchronize();
	}

	if (errors.size() > errorCountBefore) {
		synchronize();
	}

	return opNode;
}

TreeNode* Parser::parseExpression(VarType& outType, IString& outRpn) {
	TreeNode* expressionNode = new TreeNode("Expression");

	VarType leftType = VarType::TYPE_ERROR;
	IString leftRpn;
	expressionNode->addChild(parseSimpleExpression(leftType, leftRpn));
	outRpn += leftRpn;

	if (currentToken().type == TokenType::OP_PLUS || currentToken().type == TokenType::OP_MINUS) {
		Token opTok = currentToken();
		expressionNode->addChild(match(opTok.type, opTok.type == TokenType::OP_PLUS ? "'+'" : "'-'"));

		VarType rightType = VarType::TYPE_ERROR;
		IString rightRpn;
		expressionNode->addChild(parseExpression(rightType, rightRpn));
		outRpn += rightRpn;

		outType = semantic.checkBinaryOp(leftType, opTok, rightType, outRpn);
	}
	else {
		outType = leftType;
	}

	return expressionNode;
}

TreeNode* Parser::parseSimpleExpression(VarType& outType, IString& outRpn) {
	TreeNode* simpleExpressionNode = new TreeNode("SimpleExpression");

	if (currentToken().type == TokenType::IDENTIFIER ||
		currentToken().type == TokenType::INTEGER_CONSTANT ||
		currentToken().type == TokenType::REAL_CONSTANT) {
		Token tok = currentToken();
		outType = semantic.checkSimpleExprToken(tok, outRpn);
		simpleExpressionNode->addChild(match(tok.type, "Operand"));
	}
	else if (currentToken().type == TokenType::DELIMETER_LPAREN) {
		simpleExpressionNode->addChild(match(TokenType::DELIMETER_LPAREN, "'('"));
		simpleExpressionNode->addChild(parseExpression(outType, outRpn));
		simpleExpressionNode->addChild(match(TokenType::DELIMETER_RPAREN, "')'"));
	}
	else {
		IString message = "Непредвиденный токен: ";
		message += tokenTypeToString(currentToken().type);
		message += ". Ожидается: identifier, integer constant, real constant или '('.";
		reportError(currentToken(), message);
		synchronize();
		outType = VarType::TYPE_ERROR;
	}

	return simpleExpressionNode;
}
