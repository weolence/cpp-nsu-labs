#include "../include/hashtable.h"

#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <functional>
#include <stdexcept>

#include "../include/list.h"

namespace {
	constexpr size_t basicCapacity = 3;
	constexpr double extensionSize = 0.75;
}

//Public section
HashTable::HashTable() : array_(new List[basicCapacity]), capacity_(basicCapacity) { }

HashTable::HashTable(const HashTable& other) : array_(new List[other.capacity_]), capacity_(other.capacity_) {
	for(size_t i = 0; i < other.capacity_; ++i) {
		Node* temp = other.array_[i].getHead();
		while(nullptr != temp) {
			insert(temp->key, temp->value);
			temp = temp->next;
		}
	}
}

HashTable::HashTable(HashTable&& other) noexcept : array_(other.array_), capacity_(other.capacity_), size_(other.size_) {
	other.array_ = nullptr;
	other.size_ = other.capacity_ = 0;
}

HashTable::~HashTable() noexcept {
	delete []array_;
}

Value& HashTable::at(const Key& key) {
	Node* node = array_[getHash(key)].findByKey(key);
	if(nullptr == node) {
		throw std::invalid_argument("value not found");
	}
	return node->value;
}

const Value& HashTable::at(const Key& key) const {
	Node* node = array_[getHash(key)].findByKey(key);
	if(nullptr == node) {
		throw std::invalid_argument("value not found");
	}
	return node->value;
}

void HashTable::clear() {
	if(nullptr == array_) {
		return;
	}
	for(size_t i = 0; i < capacity_; ++i) {
		array_[i].clear();
	}
	size_ = 0;
}

bool HashTable::contains(const Key& key) const {
	if(nullptr == array_) {
		return false; // Because of Move Initialisation
	}
	const size_t hash = getHash(key);
	return nullptr!=array_[hash].findByKey(key);
}

bool HashTable::erase(const Key& key) {
	if(isEmpty() || nullptr == array_) {
		return false;
	}
	const size_t hash = getHash(key);
	size_--;
	return array_[hash].removeByKey(key);
}

bool HashTable::insert(Key& key, Value& value) {
	if(nullptr == array_) {
		return false;
	}
	if(contains(key)) {
		return false;
	}
	if(static_cast<double>(size_) / static_cast<double>(capacity_) >= extensionSize) {
		extend();
	}
	const size_t hash = getHash(key);
	array_[hash].add(key, value);
	size_++;
	return true;
}

bool HashTable::isEmpty() const {
	return size_==0;
}

void HashTable::swap(HashTable& table) noexcept {
	std::swap(array_, table.array_);
	std::swap(capacity_, table.capacity_);
	std::swap(size_, table.size_);
}

bool operator==(const HashTable& a, const HashTable& b) {
	if(a.size_ != b.size_) {
		return false;
	}
	if(nullptr == a.array_ || nullptr == b.array_) {
		return false;
	}
	for(size_t i = 0; i < a.capacity_; ++i) {
		Node* tempNode = a.array_[i].getHead();
		if(nullptr == tempNode) {
			continue;
		}
		while(nullptr != tempNode) {
			if(!b.contains(tempNode->key)) {
				return false;
			}
			tempNode = tempNode->next;
		}
	}
	return true;
}

bool operator!=(const HashTable& a, const HashTable& b) {
	return !(a==b);
}

HashTable& HashTable::operator=(const HashTable& other) {
	if(this == &other) {
		return *this;
	}
	delete []array_;
	capacity_ = other.capacity_;
	size_ = 0;
	array_ = new List[capacity_];
	for(size_t i = 0; i < capacity_; ++i) {
		Node* temp = other.array_[i].getHead();
		while(nullptr != temp) {
			insert(temp->key, temp->value);
			temp = temp->next;
		}
	}
	return *this;
}

HashTable& HashTable::operator=(HashTable&& other) noexcept {
	if(this == &other) {
		return *this;
	}
	std::swap(array_, other.array_);
	std::swap(capacity_, other.capacity_);
	std::swap(size_, other.size_);
	return *this;
}

Value& HashTable::operator[](Key& key) {
	Node* temp = array_[getHash(key)].findByKey(key);
	if(nullptr != temp) {
		return temp->value;
	}
	if(nullptr == array_) {
		array_ = new List[basicCapacity];
		capacity_ = basicCapacity;
		size_ = 0;
	}
	const size_t hash = getHash(key);
	array_[hash].add(key, Value{});
	size_++;
	temp = array_[hash].findByKey(key);
	return temp->value;
}

//Private section
void HashTable::extend() {
	const size_t oldcapacity_ = capacity_;
	capacity_ = getPrime();
	List* oldarray_ = array_;
	array_ = new List[capacity_];
	size_ = 0;

	for(size_t i = 0; i < oldcapacity_; ++i) {
		Node* tempNode = oldarray_[i].getHead();
		while(nullptr != tempNode) {
			insert(tempNode->key, tempNode->value);
			tempNode = tempNode->next;
		}
	}
	
	delete []oldarray_;
}

size_t HashTable::getHash(const Key& key) const {
	return std::hash<Key>{}(key) % capacity_;
}

size_t HashTable::getPrime() const {
	size_t newcapacity_ = 0;
	for(size_t i = capacity_ + 1; true; ++i) {
		size_t counter = 0;
		auto tSqrt = static_cast<size_t>(sqrt(static_cast<double>(i)));
		for(size_t j = 1; j < tSqrt + 1; ++j) {
			if(counter >= 2) {
				break;
			}
			if(!(i % j)) {
				counter++;
			}
		}
		if(counter == 1) {
			newcapacity_ = i;
			break;
		}
	}
	return newcapacity_;
}
