#pragma once

#include "Item.h"
#include <vector>
#include <string>

class ItemDatabase {

private:
    std::vector<Item> items;

public:
    void initializeDefaultData();

    void showAll() const;

    int getSize() const;

    void searchByName(const std::string& name) const;

    bool addItem(const Item& item);

    const Item& getItem(int index) const;

    bool loadFromFile(const std::string& fileName);

    bool saveToFile(const std::string& fileName) const;

};