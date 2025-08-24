#pragma once
#include <map>
#include <memory>
#include <string>

template<class Key, class Product>
class Factory {
public:
    Factory(const Factory& other) = delete;
    Factory(Factory&& other) = delete;
    ~Factory() = default;

    Factory& operator=(const Factory& other) = delete;
    Factory& operator=(Factory&& other) = delete;

    static Factory* getInstance() {
        static Factory<Key, Product> factory;
        return &factory;
    }

    std::unique_ptr<Product> createCommand(Key name) {
        Product* (*creator)();
        creator = creators.at(name);
        auto* product = creator();
        if(nullptr == product) {
            throw std::runtime_error("Unregistered product: " + name);
        }
        std::unique_ptr<Product> ptr(creator());
        return std::move(ptr);
    }
    
    bool registerCreator(const Key& name, Product* (*creator)()) {
        return creators.emplace(name, creator).second;
    }
private:
    std::map<Key, Product* (*)()> creators;

    Factory() = default;
};