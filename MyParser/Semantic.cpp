#include "Semantic.hpp"

SemanticAnalyzer::SemanticAnalyzer(IVector<SemanticError>& errorList)
    : semanticErrors(errorList) {
}

void SemanticAnalyzer::reportError(const Token& token, const IString& message) {
    semanticErrors.push_back(SemanticError(token.line, token.column, token.lexeme, message));
}

static IString sizeToIString(size_type size) {
    if (size == 0) return IString("0");
    char buffer[32];
    size_type index = 0;
    while (size > 0) {
        buffer[index++] = static_cast<char>('0' + (size % 10));
        size /= 10;
    }
    IString result;
    while (index > 0) {
        result += IString(1, buffer[--index]);
    }
    return result;
}

void SemanticAnalyzer::onBegin(const Token& idToken) {
    if (idToken.type == TokenType::IDENTIFIER) {
        programStartName = idToken.lexeme;
        IString rpn = programStartName;
        rpn += " PROGRAM";
        rpnLines.push_back(rpn);
    }
}

void SemanticAnalyzer::onEnd(const Token& idToken) {
    if (idToken.type == TokenType::IDENTIFIER) {
        if (programStartName.length() > 0 && idToken.lexeme != programStartName) {
            IString message = "Имя программы в END не совпадает с именем в PROGRAM ('";
            message += programStartName;
            message += "').";
            reportError(idToken, message);
        }
        IString rpn = idToken.lexeme;
        rpn += " END";
        rpnLines.push_back(rpn);
    }
}

void SemanticAnalyzer::onVarDeclared(const Token& idToken, VarType type, IString& outRpn, size_type& count) {
    if (idToken.type == TokenType::IDENTIFIER && type != VarType::TYPE_UNKNOWN) {
        if (!variableTable.addVariable(idToken.lexeme, type, idToken.line, idToken.column)) {
            reportError(idToken, "Повторное объявление переменной");
        }
        outRpn += idToken.lexeme;
        outRpn += " ";
        ++count;
    }
}

void SemanticAnalyzer::onDescrFinished(VarType type, const IString& varsRpn, size_type count) {
    if (type != VarType::TYPE_UNKNOWN && count > 0) {
        IString rpn = varsRpn;
        rpn += sizeToIString(count);
        rpn += " ";
        rpn += varTypeToString(type);
        rpn += " VAR_DECL";
        rpnLines.push_back(rpn);
    }
}

void SemanticAnalyzer::onCallArg(const Token& idToken, IString& outRpn, size_type& count) {
    if (idToken.type == TokenType::IDENTIFIER) {
        if (!variableTable.exists(idToken.lexeme)) {
            reportError(idToken, "Передача необъявленной переменной в CALL");
        }
        outRpn += idToken.lexeme;
        outRpn += " ";
        ++count;
    }
}

void SemanticAnalyzer::onCallFinished(const Token& procToken, const IString& argsRpn, size_type count) {
    if (procToken.type == TokenType::IDENTIFIER) {
        IString rpn = procToken.lexeme;
        rpn += " ";
        rpn += argsRpn;
        rpn += sizeToIString(count);
        rpn += " CALL";
        rpnLines.push_back(rpn);
    }
}

void SemanticAnalyzer::onAssignment(const Token& leftIdToken, VarType exprType, const IString& exprRpn) {
    if (leftIdToken.type != TokenType::IDENTIFIER) return;

    VarType leftType = variableTable.getType(leftIdToken.lexeme);
    if (leftType == VarType::TYPE_UNKNOWN) {
        reportError(leftIdToken, "Использование необъявленной переменной");
        leftType = VarType::TYPE_ERROR;
    }

    if (leftType != VarType::TYPE_ERROR && exprType != VarType::TYPE_ERROR && leftType != exprType) {
        IString message = "Несовместимость типов при присваивании: переменная имеет тип ";
        message += varTypeToString(leftType);
        message += ", а выражение имеет тип ";
        message += varTypeToString(exprType);
        reportError(leftIdToken, message);
    }

    if (exprRpn.length() > 0) {
        IString fullRpn = leftIdToken.lexeme;
        fullRpn += " ";
        fullRpn += exprRpn;
        fullRpn += "=";
        rpnLines.push_back(fullRpn);
    }
}

VarType SemanticAnalyzer::checkSimpleExprToken(const Token& tok, IString& outRpn) {
    if (tok.type == TokenType::IDENTIFIER) {
        outRpn += tok.lexeme;
        outRpn += " ";
        VarType type = variableTable.getType(tok.lexeme);
        if (type == VarType::TYPE_UNKNOWN) {
            reportError(tok, "Использование необъявленной переменной");
            return VarType::TYPE_ERROR;
        }
        return type;
    }
    if (tok.type == TokenType::INTEGER_CONSTANT) {
        outRpn += tok.lexeme;
        outRpn += " ";
        return VarType::TYPE_INTEGER;
    }
    if (tok.type == TokenType::REAL_CONSTANT) {
        outRpn += tok.lexeme;
        outRpn += " ";
        return VarType::TYPE_REAL;
    }
    return VarType::TYPE_ERROR;
}

VarType SemanticAnalyzer::checkBinaryOp(VarType leftType, const Token& opToken, VarType rightType, IString& outRpn) {
    outRpn += opToken.lexeme;
    outRpn += " ";

    if (leftType == VarType::TYPE_ERROR || rightType == VarType::TYPE_ERROR) {
        return VarType::TYPE_ERROR;
    }
    if (leftType != rightType) {
        IString message = "Несовместимость типов в операции '";
        message += opToken.lexeme;
        message += "' (";
        message += varTypeToString(leftType);
        message += " и ";
        message += varTypeToString(rightType);
        message += ")";
        reportError(opToken, message);
        return VarType::TYPE_ERROR;
    }
    return leftType;
}
