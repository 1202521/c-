#include "Item.h"

std::string getCategoryName(Category category) {

    switch (category) {

    case Category::Recyclable:
        return "可回收物";

    case Category::Harmful:
        return "有害垃圾";

    case Category::Kitchen:
        return "厨余垃圾";

    case Category::Other:
        return "其他垃圾";

    default:
        return "未知类别";
    }
}