#include "ItemDatabase.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstddef>

void ItemDatabase::initializeDefaultData() {

    items.clear();

    items.push_back({ "塑料瓶", "塑料", "饮料包装", false, Category::Recyclable });
    items.push_back({ "废纸箱", "纸板", "包装", false, Category::Recyclable });
    items.push_back({ "报纸", "纸", "阅读材料", false, Category::Recyclable });
    items.push_back({ "玻璃瓶", "玻璃", "饮料容器", false, Category::Recyclable });
    items.push_back({ "易拉罐", "铝", "饮料容器", false, Category::Recyclable });
    items.push_back({ "铁罐", "铁", "食品容器", false, Category::Recyclable });
    items.push_back({ "旧书本", "纸", "阅读材料", false, Category::Recyclable });
    items.push_back({ "废金属锅", "金属", "厨房用品", false, Category::Recyclable });

    items.push_back({ "废旧锂电池", "金属和化学物质", "电池", true, Category::Harmful });
    items.push_back({ "纽扣电池", "金属和化学物质", "电池", true, Category::Harmful });
    items.push_back({ "废荧光灯管", "玻璃和含汞材料", "照明用品", false, Category::Harmful });
    items.push_back({ "过期药品", "药物成分", "药品", false, Category::Harmful });
    items.push_back({ "废油漆", "化学材料", "装修用品", false, Category::Harmful });
    items.push_back({ "杀虫剂瓶", "塑料和化学残留", "杀虫剂包装", false, Category::Harmful });
    items.push_back({ "水银温度计", "玻璃和水银", "测温工具", false, Category::Harmful });

    items.push_back({ "剩饭剩菜", "食物", "食品废弃物", false, Category::Kitchen });
    items.push_back({ "苹果皮", "水果", "食品废弃物", false, Category::Kitchen });
    items.push_back({ "菜叶", "蔬菜", "食品废弃物", false, Category::Kitchen });
    items.push_back({ "鸡蛋壳", "蛋壳", "食品废弃物", false, Category::Kitchen });
    items.push_back({ "茶叶渣", "植物", "食品废弃物", false, Category::Kitchen });
    items.push_back({ "咖啡渣", "植物", "食品废弃物", false, Category::Kitchen });
    items.push_back({ "鱼骨头", "动物骨骼", "食品废弃物", false, Category::Kitchen });
    items.push_back({ "瓜子壳", "植物", "食品废弃物", false, Category::Kitchen });

    items.push_back({ "污染纸巾", "纸", "清洁用品", false, Category::Other });
    items.push_back({ "烟头", "烟草和纸", "吸烟废弃物", false, Category::Other });
    items.push_back({ "牙刷", "塑料和尼龙", "日用品废弃物", false, Category::Other });
    items.push_back({ "湿纸巾", "无纺布", "清洁用品", false, Category::Other });
    items.push_back({ "陶瓷碎片", "陶瓷", "日用品废弃物", false, Category::Other });
    items.push_back({ "尘土", "灰尘", "清扫废弃物", false, Category::Other });
    items.push_back({ "口香糖", "食品残渣", "食品残渣", false, Category::Other });
}

void ItemDatabase::showAll() const {

    std::cout << "\n========== 垃圾物品数据库 ==========\n";

    int number = 1;

    for (const Item& item : items) {

        std::cout << "\n编号：" << number++;
        std::cout << "\n物品名称：" << item.name;
        std::cout << "\n材料：" << item.material;
        std::cout << "\n用途：" << item.purpose;

        std::cout << "\n是否含电池："
            << (item.hasBattery ? "是" : "否");

        std::cout << "\n垃圾类别："
            << getCategoryName(item.category);

        std::cout << "\n-----------------------------------\n";
    }

    std::cout << "\n物品总数：" << items.size() << std::endl;
}

int ItemDatabase::getSize() const {

    return static_cast<int>(items.size());
}

void ItemDatabase::searchByName(const std::string& name) const {

    for (const Item& item : items) {

        if (item.name == name) {

            std::cout << "\n========== 查询结果 ==========\n";

            std::cout << "物品名称：" << item.name << std::endl;
            std::cout << "材料：" << item.material << std::endl;
            std::cout << "用途：" << item.purpose << std::endl;

            std::cout << "是否含电池："
                << (item.hasBattery ? "是" : "否")
                << std::endl;

            std::cout << "垃圾类别："
                << getCategoryName(item.category)
                << std::endl;

            return;
        }
    }

    std::cout << "\n数据库中没有找到该物品。\n";
}

bool ItemDatabase::addItem(const Item& item) {

    if (item.name.empty()) {
        return false;
    }

    for (const Item& existingItem : items) {

        if (existingItem.name == item.name) {
            return false;
        }
    }

    items.push_back(item);

    return true;
}

const Item& ItemDatabase::getItem(int index) const {

    return items.at(static_cast<std::size_t>(index));
}

bool ItemDatabase::saveToFile(const std::string& fileName) const {

    std::ofstream out(fileName);

    if (!out.is_open()) {
        return false;
    }

    for (const Item& item : items) {

        out << std::quoted(item.name) << ' '
            << std::quoted(item.material) << ' '
            << std::quoted(item.purpose) << ' '
            << item.hasBattery << ' '
            << static_cast<int>(item.category)
            << '\n';
    }

    return out.good();
}

bool ItemDatabase::loadFromFile(const std::string& fileName) {

    std::ifstream in(fileName);

    if (!in.is_open()) {
        return false;
    }

    std::vector<Item> loadedItems;

    while (true) {

        Item item{};

        int battery;
        int category;

        if (!(in >> std::quoted(item.name))) {

            if (in.eof()) {
                break;
            }

            return false;
        }

        if (!(in >> std::quoted(item.material)
            >> std::quoted(item.purpose)
            >> battery
            >> category)) {

            return false;
        }

        if (item.name.empty() ||
            (battery != 0 && battery != 1) ||
            category < 0 || category > 3) {

            return false;
        }

        item.hasBattery = (battery == 1);
        item.category = static_cast<Category>(category);

        loadedItems.push_back(item);
    }

    if (loadedItems.empty()) {
        return false;
    }

    items = loadedItems;

    return true;
}