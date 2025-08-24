#include "../include/list.h"

#include <algorithm>
#include <cstdlib>

//Struct Value part
bool operator==(const Value& a, const Value& b) {
    if(a.age != b.age) {
        return false;
    }
    return a.weight == b.weight;
}

bool operator!=(const Value& a, const Value& b) {
    return !(a == b);
}

//List's functions, public
List::List(const List& other) {
    if(other.empty()) {
        return;
    }
    Node* temp = other.head_;
    while(nullptr != temp) {
        add(temp->key, temp->value);
        temp = temp->next;
    }
}

List::List(List&& other) noexcept : head_(other.head_) {
    other.head_ = nullptr;
}

List::~List() noexcept {
    clear();
}

void List::add(Key& key, const Value& value) {
    if(nullptr == head_) {
        head_ = new Node(value, key);
        return;
    }
    Node* tempNode = head_;
    while(nullptr != tempNode->next) {
        tempNode = tempNode->next;
    }
    tempNode->next = new Node(value, key);
}

void List::clear() {
    if(nullptr == head_) {
        return;
    }
    Node* tempNode = head_;
    while(nullptr != head_->next) {
        head_ = head_->next;
        delete tempNode;
        tempNode = head_;
    }
    delete head_;
    head_ = nullptr;
}

bool List::empty() const {
    return nullptr==head_;
}

Node* List::findByKey(const Key& key) {
    Node* tempNode = head_;
    if(nullptr == tempNode) {
        return nullptr;
    }
    while(nullptr != tempNode->next) {
        if(tempNode->key == key) {
            return tempNode;
        }
        tempNode = tempNode->next;
    }
    return tempNode->key==key?tempNode:nullptr;
}

Node* List::getHead() {
    return head_;
}

bool List::removeByKey(const Key& key) {
    if(nullptr == head_) {
        return false;
    }
    
    Node* tempNode = head_;
    if(head_->key == key) {
        head_ = head_->next;
        delete tempNode;
        return true;
    }

    while(nullptr != tempNode->next) {
        if(key == tempNode->next->key) {
            Node* node = tempNode->next;
            tempNode->next = tempNode->next->next;
            delete node;
            return true;
        }
        tempNode = tempNode->next;
    }

    return false;
}

List& List::operator=(const List& list) {
    if(this == &list) {
        return *this;
    }
    if(nullptr != head_) {
		clear();
    }
    Node* node = list.head_;
    while(nullptr != node) {
        add(node->key, node->value);
        node = node->next;
    }
	return *this;
}

List& List::operator=(List&& list) noexcept {
    if(this == &list) {
        return *this;
    }
    std::swap(head_, list.head_);
    return *this;
}
