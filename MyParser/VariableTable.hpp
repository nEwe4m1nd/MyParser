#pragma once
#include<include.hpp>


enum class VarType {
	TYPE_INTEGER,
	TYPE_REAL,
	TYPE_ERROR,
	TYPE_UNKNOWN
};


inline const char* varTypeToString(VarType type) {
	switch (type) {
	case VarType::TYPE_INTEGER:
		return "INTEGER";
	case VarType::TYPE_REAL:
		return "REAL";
	case VarType::TYPE_ERROR:
		return "ERROR";
	default:
		return "UNKNOWN";
	}
}


struct Variable {
	IString name;
	VarType type = VarType::TYPE_UNKNOWN;
	int line = 0;
	int column = 0;
};


class VariableTable {
private:
	IVector<Variable> variables;

public:

	bool exists(const IString& name) const {
		for (const Variable& variable : variables) {
			if (name == variable.name) {
				return true;
			}
		}
		return false;
	}

	bool addVariable(const IString& name, VarType type, int line, int column) {
		if (exists(name)) {
			return false;
		}
		variables.push_back(Variable({ name, type, line, column }));
		return true;
	}

	VarType getType(const IString& name) const {
		for (const Variable& variable : variables) {
			if (name == variable.name) {
				return variable.type;
			}
		}
		return VarType::TYPE_UNKNOWN;
	}

};