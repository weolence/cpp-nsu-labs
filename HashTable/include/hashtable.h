#pragma once

#include "list.h"

class HashTable {
public:
    // Constructor for the HashTable class.
    HashTable();

    // Copy constructor
    HashTable(const HashTable& other);

    // Move constructor
    HashTable(HashTable&& other) noexcept;

    // Destructor for the HashTable class.
    // Deallocates the memory used for the Vector containing the hash table entries.
    ~HashTable() noexcept;

    // Checks if there's a value with that key
    Value& at(const Key& key);
    const Value& at(const Key& key) const;

    // Clears container without deleting memory of HashTable's vector field
    void clear();

    // checks if the hash table contains a node with the specified key.
    bool contains(const Key& key) const;

    // Removes the node with the specified key from the hash table.
    // Returns false if not found.
    bool erase(const Key& key);

    // Inserts a new key-value pair into the hash table.
    // Returns false if the key already exists.
    bool insert(Key& key, Value& value);

    // Returns a bool value about table condition
    bool isEmpty() const;

    // Swaps the contents of this hash table with another hash table.
    void swap(HashTable& table) noexcept;

    // Equality operator for comparing two hash tables.
    friend bool operator==(const HashTable& a, const HashTable& b);

    // Inequality operator for comparing two hash tables.
    friend bool operator!=(const HashTable& a, const HashTable& b);

    // Assignment operator for copying the contents of another HashTable.
    HashTable& operator=(const HashTable& other);

    // Move assignment operator for transferring ownership of another HashTable.
    HashTable& operator=(HashTable&& other) noexcept;

    // Accessor operator to retrieve a value associated with a given key.
    // If the key does not exist, it adds a new entry with a default value.
    Value& operator[](Key& key);
    
private:
    List* array_ = nullptr;
    size_t capacity_ = 0;
    size_t size_ = 0;

    // Creates a new HashTable with a capacity_ that is the next prime number.
    // Returns a pointer to the new HashTable.
    void extend();

    // Computes the hash index for a given key using a simple hash function.
    // Returns the computed hash index.
    size_t getHash(const Key& key) const;

	size_t getPrime() const;
};

