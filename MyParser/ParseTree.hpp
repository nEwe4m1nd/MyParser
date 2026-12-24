#pragma once
#include<include.hpp>
#include "Token.hpp"

struct TreeNode {
	IString label;
	Token token;
	bool isTerminal = false;
	IVector<TreeNode*> children;

	explicit TreeNode(const IString& nodeName) : label(nodeName) {}

	TreeNode(const IString& nodeName, const Token& tok) :
		label(nodeName), token(tok), isTerminal(true) {}

	~TreeNode() {
		for (size_type i = 0; i < children.size(); ++i) {
			delete children[i];
		}
	}


	TreeNode(const TreeNode&) = delete;
	TreeNode& operator=(const TreeNode&) = delete;

	void addChild(TreeNode* child) {
		if (child != nullptr) {
			children.push_back(child);
		}
	}
};


inline void printParseTree(std::ostream& os, const TreeNode* node,
	const IString& prefix = "", bool isLast = true) {
	if (node == nullptr) { return; }

	os << prefix;
	if (prefix.length() > 0) {
		os << (isLast ? "└── " : "├── ");
	}

	os << node->label;
	if (node->isTerminal) {
		os << " (Токен: " << tokenTypeToString(node->token.type)
			<< ", Лексема: '" << node->token.lexeme
			<< "', Строка: " << node->token.line
			<< ", Позиция: " << node->token.column
			<< ", Хэш-индекс: " << node->token.hashIndex
			<< ")";
	}

	os << "\n";
	IString childPrefix = prefix;
	if (prefix.length() > 0) {
		childPrefix += (isLast ? "    " : "│   ");
	}
	else {
		childPrefix = " ";
	}

	for (size_type i = 0; i < node->children.size(); ++i) {
		printParseTree(os, node->children[i], childPrefix, i == node->children.size() - 1);
	}
}
