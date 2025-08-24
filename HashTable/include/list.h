#pragma once

#include <string>

using Key = std::string;

struct Value {
    unsigned age = 0;
    unsigned weight = 0;

    // Equality operator
    friend bool operator==(const Value& a, const Value& b);

    // Inequality operator
    friend bool operator!=(const Value& a, const Value& b);
};

struct Node {
    Value value;
    Key key;
    Node* next = nullptr;

    Node(const Value& value, Key key) : value(value), key(std::move(key)) { }
};

class List {
public:
    // Constructor for the List class.
    List() = default;

    // Copy constructor
    List(const List& other);

    // Move constructor
    List(List&& other) noexcept;

    // Deallocates all nodes in the list to prevent memory leaks.
    ~List() noexcept;

    // Adds a new node with the specified key and value to the end of the list.
    void add(Key& key, const Value& value);

    // Clears whole list starting from head_
    void clear();

    // Checks if list empty
    bool empty() const;

    // Searches for a node with the specified key in the list.
    // Returns a pointer to the node if found, or nullptr if not found.
    Node* findByKey(const Key& key);

    // Returns head_ Node of List
    Node* getHead();

    // Removes a node with the specified key from the list.
    bool removeByKey(const Key& key);

	// Assignment constructor
	List& operator=(const List& list);

	// Move constructor
	List& operator=(List&& list) noexcept;
private:
    // Pointer to a top element of List
    Node* head_ = nullptr;
};

