#include "../include/hashtable.h"
#include <gtest/gtest.h>

namespace {
    constexpr size_t basicCapacity = 5;
	constexpr size_t Extensioncapacity_ = basicCapacity * 2;
	constexpr size_t LargeAmount = 1000;
}

TEST(HashTableTest, At) {
    HashTable ht;
    Key key;
	Value value;

    EXPECT_THROW(ht.at(key), std::invalid_argument);

	ht.insert(key, value);
    
	EXPECT_EQ(ht.at(key), value);
}

TEST(HashTableTest, ConstAt) {
    const HashTable ht;
    Key key;
	Value value = {};

    EXPECT_THROW(ht.at(key), std::invalid_argument);

	const_cast<HashTable&>(ht).insert(key, value);
    
	EXPECT_EQ(const_cast<const HashTable&>(ht).at(key), value);
}

TEST(HashTableTest, Assign) {
    HashTable htA, htB;
    Key keyA = "keyA", keyB = "keyB";
    Value value;

    htA.insert(keyA, value);
    htA = htA;
    EXPECT_TRUE(htA.contains(keyA));

    htB.insert(keyB, value);
    htA = htB;
    EXPECT_FALSE(htA.contains(keyA));
    EXPECT_TRUE(htA.contains(keyB));
}

TEST(HashTableTest, MoveAndAssign) {
    HashTable htA, htB;
    Key keyA = "keyA", keyB = "keyB";
    Value value;

    htA.insert(keyA, value);
    htB = htA;
    htB.insert(keyB, value);
    htA = std::move(htB);

    EXPECT_TRUE(htA.contains(keyA));
    EXPECT_TRUE(htA.contains(keyB));
}

TEST(HashTableTest, Initialisation) {
    HashTable htSource;
    Key key;
    Value value;

    htSource.insert(key, value);

    HashTable htCopy = htSource;
    EXPECT_TRUE(htCopy.contains(key));

    HashTable htMove = std::move(htSource);
    EXPECT_TRUE(htMove.contains(key));
    EXPECT_FALSE(htSource.contains(key));
}

TEST(HashTableTest, Contains) {
    HashTable ht;
    Key key;
    Value value;

    EXPECT_FALSE(ht.contains(key));
    
    ht.insert(key, value);
    EXPECT_TRUE(ht.contains(key));
}

TEST(HashTableTest, Erase) {
    HashTable ht;
    Key key;
    Value value;
	
	ht.insert(key, value);
	EXPECT_TRUE(ht.erase(key));
	EXPECT_FALSE(ht.erase(key));
	EXPECT_TRUE(ht.isEmpty());
}

//Initiating of extension
TEST(HashTableTest, ExtendTest) {
    HashTable hashTable1;
    HashTable hashTable2;

    Value value;

    for(size_t i = 0; i < Extensioncapacity_; ++i) {
        Key key = "key" + std::to_string(i);
        hashTable2.insert(key, value);
    }

    Key key1 = "key0";
    hashTable1.insert(key1, value);

    EXPECT_NE(hashTable1, hashTable2);

    for(size_t i = 1; i < Extensioncapacity_; ++i) {
        Key key = "key" + std::to_string(i);
        hashTable2.erase(key);
    }

    EXPECT_EQ(hashTable1, hashTable2);
}

//Calling clear twice(HashTable on stack, other things - heap)
TEST(HashTableTest, Clear) {
    HashTable hashTable;
    Key key;
    Value value;

    hashTable.insert(key, value);
    EXPECT_FALSE(hashTable.isEmpty());

    hashTable.clear();
    hashTable.clear();
    EXPECT_TRUE(hashTable.isEmpty());
}

//Empty key
//Empty value
//Inserting same key twice
TEST(HashTableTest, Insert) {
    HashTable hashTable;
    Key key;
    Value value;

    EXPECT_TRUE(hashTable.insert(key, value));
    EXPECT_FALSE(hashTable.insert(key, value));
}

//Large amount of elements in table for swap
TEST(HashTableTest, Swap) {
    HashTable hashTable1;
    HashTable hashTable2;
    Value value;

	for(size_t i = 0; i < LargeAmount; ++i) {
		Key key = "key" + std::to_string(i);
		hashTable1.insert(key, value);
	}
    EXPECT_FALSE(hashTable1.isEmpty());

    hashTable1.swap(hashTable2);

    EXPECT_TRUE(hashTable1.isEmpty());
    for(size_t i = 0; i < LargeAmount; ++i) {
        Key key = "key" + std::to_string(i);
        EXPECT_TRUE(hashTable2.contains(key));
    }
}

//Empty table
TEST(HashTableTest, SwapWithEmpty) {
    HashTable hashTable1;
    HashTable hashTable2;
    Key key;
    Value value;

    hashTable1.insert(key, value);
    EXPECT_FALSE(hashTable1.isEmpty());

    hashTable1.swap(hashTable2);

    EXPECT_TRUE(hashTable1.isEmpty());
}

TEST(HashTableTest, EqualityOperator) {
    HashTable hashTable1;
    HashTable hashTable2;

    Key key = "keyS";
    Value value = { };
    hashTable1.insert(key, value);
    hashTable2.insert(key, value);

    EXPECT_TRUE(hashTable1 == hashTable2);

    for(size_t i = 0; i < LargeAmount; ++i) {
        Key key1 = "key" + std::to_string(i);
        hashTable2.insert(key1, value);
    }

    EXPECT_FALSE(hashTable1 == hashTable2);

    for(size_t i = 0; i < LargeAmount; ++i) {
        Key key1 = "key" + std::to_string(i);
        hashTable2.erase(key1);
    }

    EXPECT_TRUE(hashTable1 == hashTable2);
}

//Empty key
TEST(HashTableTest, OperatorSquareBrackets) {
    HashTable hashTable;
    Key key;
    Value value;

    Value existingValue = hashTable[key];

    EXPECT_EQ(existingValue, value);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);

    return RUN_ALL_TESTS();
}