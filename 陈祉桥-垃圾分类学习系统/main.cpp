#include <iostream>
#include <string>
#include <limits>
#include <random>
#include <vector>
#include <fstream>
#include <iomanip>

#include "Item.h"
#include "ItemDatabase.h"

struct WrongAnswer {
    Item item;
    int userAnswer;
};

bool readInt(const std::string& prompt, int& value) {

    std::cout << prompt;

    if (!(std::cin >> value)) {

        std::cout << "输入无效，请输入整数！\n";

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        return false;
    }

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    return true;
}

int getCategoryNumber(Category category) {

    switch (category) {

    case Category::Recyclable:
        return 1;

    case Category::Harmful:
        return 2;

    case Category::Kitchen:
        return 3;

    case Category::Other:
        return 4;

    default:
        return 0;
    }
}

std::string getAnswerName(int answer) {

    switch (answer) {

    case 1:
        return "可回收物";

    case 2:
        return "有害垃圾";

    case 3:
        return "厨余垃圾";

    case 4:
        return "其他垃圾";

    default:
        return "未知类别";
    }
}

void classifyItem(const Item& item) {

    std::cout << "\n========== 判断过程 ==========\n";

    if (item.name.empty()) {

        std::cout << "物品名称不能为空！\n";
        return;
    }

    if (item.hasBattery) {

        std::cout << "是否含有电池？是\n";
        std::cout << "判断结果：有害垃圾\n";
    }
    else {

        std::cout << "是否含有电池？否\n";

        if (item.purpose.empty()) {

            std::cout << "缺少用途信息，请补充后重新分类。\n";
            return;
        }

        if (item.purpose == "电池" ||
            item.purpose == "药品" ||
            item.purpose == "照明用品" ||
            item.purpose == "装修用品" ||
            item.purpose == "杀虫剂包装" ||
            item.purpose == "测温工具") {

            std::cout << "用途属于有害废弃物。\n";
            std::cout << "判断结果：有害垃圾\n";
        }
        else if (item.purpose == "食品废弃物") {

            std::cout << "用途属于食品废弃物。\n";
            std::cout << "判断结果：厨余垃圾\n";
        }
        else if (item.purpose == "清洁用品" ||
            item.purpose == "吸烟废弃物" ||
            item.purpose == "日用品废弃物" ||
            item.purpose == "清扫废弃物" ||
            item.purpose == "食品残渣") {

            std::cout << "用途属于其他垃圾。\n";
            std::cout << "判断结果：其他垃圾\n";
        }
        else if (item.material.empty()) {

            std::cout << "缺少材料信息，请补充后重新分类。\n";
        }
        else if (item.material == "塑料" ||
            item.material == "纸" ||
            item.material == "纸板" ||
            item.material == "玻璃" ||
            item.material == "铝" ||
            item.material == "铁" ||
            item.material == "金属") {

            std::cout << "材料属于可回收材料。\n";
            std::cout << "判断结果：可回收物\n";
        }
        else {

            std::cout << "现有规则未覆盖该物品。\n";
            std::cout << "暂时无法判断垃圾类别。\n";
        }
    }
}

void randomQuiz(
    const ItemDatabase& database,
    int& totalQuestions,
    int& correctQuestions,
    std::vector<WrongAnswer>& wrongAnswers
) {

    if (database.getSize() == 0) {

        std::cout << "物品数据库为空，无法出题！\n";
        return;
    }

    static std::mt19937 generator(std::random_device{}());

    std::uniform_int_distribution<int> distribution(
        0,
        database.getSize() - 1
    );

    const Item& question = database.getItem(distribution(generator));

    std::cout << "\n========== 随机练习 ==========\n";

    std::cout << "题目：请问「"
        << question.name
        << "」属于哪类垃圾？\n";

    std::cout << "1. 可回收物\n";
    std::cout << "2. 有害垃圾\n";
    std::cout << "3. 厨余垃圾\n";
    std::cout << "4. 其他垃圾\n";

    int answer;

    if (!readInt("请输入答案：", answer)) {
        return;
    }

    if (answer < 1 || answer > 4) {

        std::cout << "请输入1到4之间的数字！\n";
        return;
    }

    totalQuestions++;

    int correctAnswer = getCategoryNumber(question.category);

    if (answer == correctAnswer) {

        std::cout << "\n回答正确！\n";

        correctQuestions++;
    }
    else {

        std::cout << "\n回答错误！\n";

        std::cout << "你的答案："
            << getAnswerName(answer)
            << std::endl;

        std::cout << "正确答案："
            << getCategoryName(question.category)
            << std::endl;

        wrongAnswers.push_back({
            question,
            answer
            });

        std::cout << "已经加入错题记录。\n";
    }

    std::cout << "\n当前答题次数：" << totalQuestions;

    std::cout << "\n当前正确次数：" << correctQuestions;

    std::cout << "\n当前正确率："
        << correctQuestions * 100.0 / totalQuestions
        << "%\n";
}

void showWrongAnswers(const std::vector<WrongAnswer>& wrongAnswers) {

    std::cout << "\n========== 错题本 ==========\n";

    if (wrongAnswers.empty()) {

        std::cout << "目前没有错题，继续保持！\n";
        return;
    }

    for (int i = 0; i < static_cast<int>(wrongAnswers.size()); i++) {

        std::cout << "\n第 " << i + 1 << " 道错题\n";

        std::cout << "物品名称："
            << wrongAnswers[i].item.name
            << std::endl;

        std::cout << "你的答案："
            << getAnswerName(wrongAnswers[i].userAnswer)
            << std::endl;

        std::cout << "正确答案："
            << getCategoryName(wrongAnswers[i].item.category)
            << std::endl;

        std::cout << "-------------------------\n";
    }

    std::cout << "\n错题总数："
        << wrongAnswers.size()
        << std::endl;
}

void showStatistics(int totalQuestions, int correctQuestions) {

    std::cout << "\n========== 成绩统计 ==========\n";

    int wrongQuestions = totalQuestions - correctQuestions;

    std::cout << "总答题次数：" << totalQuestions << std::endl;
    std::cout << "答对次数：" << correctQuestions << std::endl;
    std::cout << "答错次数：" << wrongQuestions << std::endl;

    double accuracy = 0;

    if (totalQuestions > 0) {

        accuracy = correctQuestions * 100.0 / totalQuestions;
    }

    std::cout << "正确率：" << accuracy << "%" << std::endl;

    if (totalQuestions == 0) {

        std::cout << "你还没有进行过练习。\n";
    }
    else if (accuracy >= 90) {

        std::cout << "表现优秀！继续保持！\n";
    }
    else if (accuracy >= 60) {

        std::cout << "表现不错，还可以继续进步！\n";
    }
    else {

        std::cout << "继续加油，多复习错题！\n";
    }
}

bool saveRecords(
    const std::string& fileName,
    int totalQuestions,
    int correctQuestions,
    const std::vector<WrongAnswer>& wrongAnswers
) {

    std::ofstream out(fileName);

    if (!out.is_open()) {
        return false;
    }

    out << totalQuestions << ' '
        << correctQuestions << ' '
        << wrongAnswers.size() << '\n';

    for (const WrongAnswer& record : wrongAnswers) {

        out << std::quoted(record.item.name) << ' '
            << std::quoted(record.item.material) << ' '
            << std::quoted(record.item.purpose) << ' '
            << record.item.hasBattery << ' '
            << static_cast<int>(record.item.category) << ' '
            << record.userAnswer
            << '\n';
    }

    return out.good();
}

bool loadRecords(
    const std::string& fileName,
    int& totalQuestions,
    int& correctQuestions,
    std::vector<WrongAnswer>& wrongAnswers
) {

    std::ifstream in(fileName);

    if (!in.is_open()) {
        return false;
    }

    int loadedTotal;
    int loadedCorrect;
    std::size_t wrongCount;

    if (!(in >> loadedTotal >> loadedCorrect >> wrongCount)) {
        return false;
    }

    if (loadedTotal < 0 ||
        loadedCorrect < 0 ||
        loadedCorrect > loadedTotal ||
        wrongCount > static_cast<std::size_t>(loadedTotal - loadedCorrect)) {

        return false;
    }

    std::vector<WrongAnswer> loadedAnswers;

    for (std::size_t i = 0; i < wrongCount; i++) {

        WrongAnswer record{};

        int battery;
        int category;

        if (!(in >> std::quoted(record.item.name)
            >> std::quoted(record.item.material)
            >> std::quoted(record.item.purpose)
            >> battery
            >> category
            >> record.userAnswer)) {

            return false;
        }

        if (record.item.name.empty() ||
            (battery != 0 && battery != 1) ||
            category < 0 || category > 3 ||
            record.userAnswer < 1 || record.userAnswer > 4) {

            return false;
        }

        record.item.hasBattery = (battery == 1);
        record.item.category = static_cast<Category>(category);

        loadedAnswers.push_back(record);
    }

    totalQuestions = loadedTotal;
    correctQuestions = loadedCorrect;
    wrongAnswers = loadedAnswers;

    return true;
}

int main() {

    ItemDatabase database;

    if (database.loadFromFile("items.txt")) {

        std::cout << "物品库读取成功！\n";
    }
    else {

        database.initializeDefaultData();

        if (database.saveToFile("items.txt")) {
            std::cout << "已创建初始物品库！\n";
        }
        else {
            std::cout << "物品库保存失败！\n";
        }
    }

    int totalQuestions = 0;
    int correctQuestions = 0;

    std::vector<WrongAnswer> wrongAnswers;

    if (loadRecords(
        "records.txt",
        totalQuestions,
        correctQuestions,
        wrongAnswers
    )) {

        std::cout << "答题记录读取成功！\n";
    }

    int choice;

    while (true) {

        std::cout << "\n========== 垃圾分类学习系统 ==========\n";

        std::cout << "1. 查询物品\n";
        std::cout << "2. 添加物品\n";
        std::cout << "3. 查看全部物品\n";
        std::cout << "4. 根据属性进行分类\n";
        std::cout << "5. 随机练习\n";
        std::cout << "6. 查看错题\n";
        std::cout << "7. 成绩统计\n";
        std::cout << "0. 退出程序\n";

        if (!readInt("请输入选择：", choice)) {
            continue;
        }

        if (choice == 0) {

            bool itemsSaved = database.saveToFile("items.txt");

            bool recordsSaved = saveRecords(
                "records.txt",
                totalQuestions,
                correctQuestions,
                wrongAnswers
            );

            if (itemsSaved && recordsSaved) {
                std::cout << "所有数据保存成功！\n";
            }
            else {
                std::cout << "部分数据保存失败，请检查文件路径！\n";
            }

            std::cout << "程序已退出。\n";

            break;
        }

        else if (choice == 1) {

            std::string name;

            std::cout << "请输入物品名称：";
            std::getline(std::cin, name);

            database.searchByName(name);
        }

        else if (choice == 2) {

            Item newItem{};

            std::cout << "请输入物品名称：";
            std::getline(std::cin, newItem.name);

            std::cout << "请输入材料：";
            std::getline(std::cin, newItem.material);

            std::cout << "请输入用途：";
            std::getline(std::cin, newItem.purpose);

            int batteryChoice;

            if (!readInt("是否含有电池？（1是，0否）：", batteryChoice)) {
                continue;
            }

            if (batteryChoice != 0 && batteryChoice != 1) {

                std::cout << "请输入0或1！\n";
                continue;
            }

            newItem.hasBattery = (batteryChoice == 1);

            int categoryChoice;

            std::cout << "\n请选择垃圾类别：\n";
            std::cout << "1. 可回收物\n";
            std::cout << "2. 有害垃圾\n";
            std::cout << "3. 厨余垃圾\n";
            std::cout << "4. 其他垃圾\n";

            if (!readInt("请输入类别编号：", categoryChoice)) {
                continue;
            }

            switch (categoryChoice) {

            case 1:
                newItem.category = Category::Recyclable;
                break;

            case 2:
                newItem.category = Category::Harmful;
                break;

            case 3:
                newItem.category = Category::Kitchen;
                break;

            case 4:
                newItem.category = Category::Other;
                break;

            default:
                std::cout << "类别编号无效！\n";
                continue;
            }

            if (database.addItem(newItem)) {

                if (database.saveToFile("items.txt")) {
                    std::cout << "物品添加成功，保存成功！\n";
                }
                else {
                    std::cout << "物品已添加，但文件保存失败！\n";
                }
            }
            else {

                std::cout << "添加失败，物品名称为空或已经存在！\n";
            }
        }

        else if (choice == 3) {

            database.showAll();
        }

        else if (choice == 4) {

            Item item{};

            std::cout << "请输入物品名称：";
            std::getline(std::cin, item.name);

            std::cout << "请输入材料（未知可直接回车）：";
            std::getline(std::cin, item.material);

            std::cout << "请输入用途（未知可直接回车）：";
            std::getline(std::cin, item.purpose);

            int batteryChoice;

            if (!readInt("是否含有电池？（1是，0否）：", batteryChoice)) {
                continue;
            }

            if (batteryChoice != 0 && batteryChoice != 1) {

                std::cout << "请输入0或1！\n";
                continue;
            }

            item.hasBattery = (batteryChoice == 1);

            if (!item.hasBattery) {

                if (item.purpose.empty()) {

                    std::cout << "缺少用途信息，请补充：";
                    std::getline(std::cin, item.purpose);
                }

                if (item.material.empty()) {

                    std::cout << "缺少材料信息，请补充：";
                    std::getline(std::cin, item.material);
                }
            }

            classifyItem(item);
        }

        else if (choice == 5) {

            randomQuiz(
                database,
                totalQuestions,
                correctQuestions,
                wrongAnswers
            );

            if (!saveRecords(
                "records.txt",
                totalQuestions,
                correctQuestions,
                wrongAnswers
            )) {

                std::cout << "答题记录保存失败！\n";
            }
        }

        else if (choice == 6) {

            showWrongAnswers(wrongAnswers);
        }

        else if (choice == 7) {

            showStatistics(totalQuestions, correctQuestions);
        }

        else {

            std::cout << "选择无效，请重新输入！\n";
        }
    }

    return 0;
}