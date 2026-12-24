#pragma once
#include "ParseTree.hpp"
#include "SyntaxError.hpp"
#include "Lexer.hpp"
#include "Semantic.hpp"

class Parser {
private:
	Lexer& lexer;
	SemanticAnalyzer& semantic;
	IVector<Token>& tokenHistory;
	IVector<SyntaxError>& errors;

	Token currentTokem;
	Token nextToken;
	bool hasNextToken = false;

private:
	const Token& currentToken() const;
	const Token& peekNextToken(size_type offset = 1);
	bool isAtEnd() const;
	void advance();

	TreeNode* match(TokenType expectedType, const IString& errorMessage);

	void reportError(const Token& token, const IString& message);
	void synchronize();

	TreeNode* parseProgram();
	TreeNode* parseBegin();
	TreeNode* parseEnd();
	TreeNode* parseDescriptions();
	TreeNode* parseDescr();
	TreeNode* parseOperators();
	TreeNode* parseType();
	TreeNode* parseVarList(bool isDeclaration, VarType declType, IString& outRpn, size_type& count);
	TreeNode* parseOp();
	TreeNode* parseExpression(VarType& outType, IString& outRpn);
	TreeNode* parseSimpleExpression(VarType& outType, IString& outRpn);

public:
	Parser(Lexer& lexer, IVector<SyntaxError>& errorList, IVector<Token>& history, SemanticAnalyzer& semantic);

	TreeNode* parse();
};
