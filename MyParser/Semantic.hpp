#pragma once
#include "Token.hpp"
#include "SemanticError.hpp"
#include "VariableTable.hpp"

class SemanticAnalyzer {
private:
    IVector<SemanticError>& semanticErrors;
    VariableTable variableTable;
    IVector<IString> rpnLines;
    IString programStartName;

    void reportError(const Token& token, const IString& message);

public:
    explicit SemanticAnalyzer(IVector<SemanticError>& errorList);

    void onBegin(const Token& idToken);
    void onEnd(const Token& idToken);

    void onVarDeclared(const Token& idToken, VarType type, IString& outRpn, size_type& count);
    void onDescrFinished(VarType type, const IString& varsRpn, size_type count);

    void onCallArg(const Token& idToken, IString& outRpn, size_type& count);
    void onCallFinished(const Token& procToken, const IString& argsRpn, size_type count);

    void onAssignment(const Token& leftIdToken, VarType exprType, const IString& exprRpn);

    VarType checkSimpleExprToken(const Token& tok, IString& outRpn);
    VarType checkBinaryOp(VarType leftType, const Token& opToken, VarType rightType, IString& outRpn);

    const IVector<IString>& getRPN() const { return rpnLines; }
};
