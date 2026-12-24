#include <iostream>
#include <fstream>
#include "Lexer.hpp"
#include "Parser.hpp"
#include "Semantic.hpp"

int main() {
    HashTable hashTable;
    IVector<LexError> lexErrors;
    IVector<SyntaxError> syntaxErrors;
    IVector<SemanticError> semanticErrors;
    IVector<Token> tokens;
    SemanticAnalyzer semantic(semanticErrors);

    Lexer lexer("input.txt", hashTable, lexErrors);
    if (!lexer.isOpen()) {
        std::cerr << "Error: Could not open input.txt\n";
        return 1;
    }

    Parser parser(lexer, syntaxErrors, tokens, semantic);
    TreeNode* parseTree = parser.parse();

    while (tokens.size() == 0 || tokens[tokens.size() - 1].type != TokenType::END_OF_FILE) {
        tokens.push_back(lexer.getNextToken());
    }

    std::ofstream outFile("output.txt");
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not create output.txt\n";
        delete parseTree;
        return 1;
    }

    outFile << "=== ХЕШ-ТАБЛИЦА ЛЕКСЕМ ===\n";
    hashTable.printToFile(outFile);
    outFile << "\n";

    outFile << "=== ЛЕКСИЧЕСКИЕ ОШИБКИ ===\n";
    if (lexErrors.size() == 0) {
        outFile << "No errors found.\n";
    }
    else {
        for (size_type i = 0; i < lexErrors.size(); ++i) {
            outFile << "Строка " << lexErrors[i].line
                << ", позиция " << lexErrors[i].column
                << ": " << lexErrors[i].message
                << " (фрагмент: '" << lexErrors[i].fragment << "')\n";
        }
    }
    outFile << "\n";

    outFile << "=== ПОСЛЕДОВАТЕЛЬНОСТЬ ТОКЕНОВ ===\n";
    for (size_type i = 0; i < tokens.size(); ++i) {
        outFile << "[" << tokens[i].line << ":" << tokens[i].column << "] "
            << tokenTypeToString(tokens[i].type) << " -> '"
            << tokens[i].lexeme << "' (индекс в хеш-таблице: "
            << tokens[i].hashIndex << ")\n";
    }
    outFile << "\n";

    outFile << "=== СИНТАКСИЧЕСКИЕ ОШИБКИ ===\n";
    if (syntaxErrors.size() == 0) {
        outFile << "No errors found.\n";
    }
    else {
        for (size_type i = 0; i < syntaxErrors.size(); ++i) {
            outFile << "Строка " << syntaxErrors[i].line
                << ", позиция " << syntaxErrors[i].column
                << ": " << syntaxErrors[i].message
                << " (фрагмент: '" << syntaxErrors[i].fragment << "')\n";
        }
    }
    outFile << "\n";

    outFile << "=== ДЕРЕВО РАЗБОРА ===\n";
    printParseTree(outFile, parseTree);
    outFile << "\n";

    outFile << "=== СЕМАНТИЧЕСКИЕ ОШИБКИ ===\n";
    if (semanticErrors.size() == 0) {
        outFile << "No errors found.\n";
    }
    else {
        for (size_type i = 0; i < semanticErrors.size(); ++i) {
            outFile << "Строка " << semanticErrors[i].line
                << ", позиция " << semanticErrors[i].column
                << ": " << semanticErrors[i].message
                << " (фрагмент: '" << semanticErrors[i].fragment << "')\n";
        }
    }
    outFile << "\n";

    outFile << "=== ПОСТФИКСНАЯ ЗАПИСЬ (ОПЗ) ===\n";
    const IVector<IString>& rpn = semantic.getRPN();
    for (size_type i = 0; i < rpn.size(); ++i) {
        outFile << rpn[i] << "\n";
    }

    delete parseTree;

    outFile.close();
    std::cout << "Analysis complete! Results saved to output.txt\n";
    return 0;
}
