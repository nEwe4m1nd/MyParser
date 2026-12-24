#pragma once
#include"Token.hpp"

struct HashEntry {
    TokenType type = TokenType::UNKNOWN;
    IString lexeme;
    size_type index = 0;
    bool is_occupied = false;
};


inline size_type hashFunction(const IString& lexeme, size_type table_size) {
    size_type hash_number = 0;
	for (size_type i = 0; i < lexeme.length(); ++i) {
		hash_number = (hash_number * 31 % table_size + static_cast<unsigned char>(lexeme[i])) % table_size;
	}
    return hash_number;
}


class HashTable {
private:

	size_type size = 1024;
	IVector<HashEntry> hashTable;

public:

	explicit HashTable() : hashTable(size) {} // Default size of 1024
	~HashTable() {}

	int push(Token& token) {
		size_type index = hashFunction(token.lexeme, size);

		if(!hashTable[index].is_occupied) {
			hashTable[index].type = token.type;
			hashTable[index].lexeme = token.lexeme;
			hashTable[index].index = index;
			token.hashIndex = index;
			hashTable[index].is_occupied = true;
			return 0; // Successfully inserted the token
		}
		if (hashTable[index].lexeme == token.lexeme) {
			token.hashIndex = index;
			return 1; // Token already exists, no need to insert
		}

		size_type flag = index;
		index = (index + 1) % size;
		while (index != flag) {
			if (!hashTable[index].is_occupied) {
				hashTable[index].type = token.type;
				hashTable[index].lexeme = token.lexeme;
				hashTable[index].index = index;
				token.hashIndex = index; // Update the token's index to the new position
				hashTable[index].is_occupied = true;
				return 0; // Found an empty slot and inserted the token
			}
			if (hashTable[index].lexeme == token.lexeme) {
				token.hashIndex = index;
				return 1; // Token already exists, no need to insert
			}
			index = (index + 1) % size;
		}

		//return -1; // ERROR: Table is full // was incorrectly returning -1, now we will handle this case by resizing the table
		hashTableRecount();
		return push(token); // Retry insertion after resizing
	}


	void printToFile(std::ostream& os) const {
		os << "Тип лексемы | Лексема | Индекс в хеш-таблице\n";
		for (size_type i = 0; i < size; ++i) {
			if (hashTable[i].is_occupied) {
				os << tokenTypeToString(hashTable[i].type) << " | "
					<< hashTable[i].lexeme << " | "
					<< hashTable[i].index << "\n";
			}
		}
	}


private:
	void hashTableRecount() {
		size_type newSize = size << 1; // Double the size
		IVector<HashEntry> newHashTable(newSize);
		for (HashEntry& entry : hashTable) {
			if (entry.is_occupied) {
				size_type newIndex = hashFunction(entry.lexeme, newSize);
				while (newHashTable[newIndex].is_occupied) {
					newIndex = (newIndex + 1) % newSize; // Linear probing
				}
				newHashTable[newIndex] = entry;
			}
		}
		hashTable.swap(newHashTable);
		size = newSize;
	}
};