#pragma once

#include <string>

enum class Category {
    Recyclable,
    Harmful,
    Kitchen,
    Other
};

struct Item {
    std::string name;
    std::string material;
    std::string purpose;
    bool hasBattery;
    Category category;
};

std::string getCategoryName(Category category);