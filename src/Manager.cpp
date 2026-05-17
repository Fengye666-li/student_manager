#include "Manager.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
// 新增：处理输入失败的头文件
#include <limits>

// 改动：构造函数复用默认构造逻辑
Manager::Manager(const std::string& filename): filename(filename) {
    loadFromFile();
}

// 新增：辅助函数实现（查找学生），避免重复遍历vector
std::vector<Student>::iterator Manager::findStudentById(int id) {
    return std::find_if(students.begin(), students.end(),
                        [id](const Student& s) { return s.getId() == id; });
}

std::vector<Student>::const_iterator Manager::findStudentById(int id) const {
    return std::find_if(students.cbegin(), students.cend(),
                        [id](const Student& s) { return s.getId() == id; });
}

bool Manager::login()
{
    int errorCount = 0;
    std::string user, pwd;

    std::cout << "\n===== 系统登录 =====\n";

    while (errorCount < 3) {
        std::cout << "请输入账号：";
        std::cin >> user;
        std::cout << "请输入密码：";
        std::cin >> pwd;

        // 管理员
        if (user == adminUser && pwd == adminPwd) {
            currentRole = ADMIN;
            std::cout << "✅ 登录成功！管理员\n";
            return true;
        }
        // 普通用户
        else if (user == guestUser && pwd == guestPwd) {
            currentRole = USER;
            std::cout << "✅ 登录成功！普通用户\n";
            return true;
        }
        // 错误
        else {
            errorCount++;
            std::cout << "❌ 错误！剩余次数：" << 3 - errorCount << "\n";
        }
    }

    std::cout << "⚠️ 次数过多，退出\n";
    return false;
}

bool Manager::isAdmin() const {
    return currentRole == ADMIN;
}

// 改动：菜单格式化，使用常量，提升可读性
void Manager::showMenu() const {
    std::cout << "\n" << ManagerConst::MENU_TITLE << "\n";
    std::cout << "3. Search Student\n";
    std::cout << "5. Show All Students\n";
    std::cout << "6. Sort By Score\n";

    if (isAdmin()) {
        std::cout << "\n";
        std::cout << "1. Add Student\n";
        std::cout << "2. Delete Student\n";
        std::cout << "4. Modify Student\n";
    }

    std::cout << "0. Exit\n";
    std::cout << "\nChoose: ";
}

// 改动：复用findStudentById，减少重复代码
bool Manager::isIdExist(int id) const {
    return findStudentById(id) != students.cend();
}

// 优化：输入容错（防止非数字输入）、参数校验
void Manager::addStudent() {
    int id;
    std::string name;
    int age;
    double score;

    if (!isAdmin()) {
        std::cout << "❌ 无权限\n";
        return;
    }
    std::cout << "Input ID (integer): ";

    while (!(std::cin >> id)) {
        std::cin.clear(); // 清除错误标志
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // 忽略错误输入
        std::cerr << "Error: ID must be integer! Re-enter: ";
    }

    if (isIdExist(id)) {
        std::cout << "ID " << id << " already exists!\n";
        return;
    }

    std::cout << "Input Name: ";
    std::cin >> name;

    std::cout << "Input Age (0-150): ";
    while (!(std::cin >> age) || age < 0 || age > 150) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "Error: Age must be 0-150! Re-enter: ";
    }

    std::cout << "Input Score (0.0-100.0): ";
    while (!(std::cin >> score) || score < 0.0 || score > 100.0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "Error: Score must be 0.0-100.0! Re-enter: ";
    }

    students.emplace_back(id, name, age, score);
    std::cout << "Student added successfully!\n";

    saveToFile();
}

void Manager::deleteStudent() {
    int id;
    if (!isAdmin()) {
        std::cout << "❌ 无权限\n";
        return;
    }
    std::cout << "Input ID to delete: ";
    while (!(std::cin >> id)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "Error: ID must be integer! Re-enter: ";
    }

    auto it = findStudentById(id);
    if (it != students.end()) {
        students.erase(it);
        std::cout << "Student ID " << id << " deleted successfully!\n";
        saveToFile();
    } else {
        std::cout << "Student ID " << id << " not found!\n";
    }
}

// 优化：支持模糊查询（名字包含）、输入容错、多结果展示
void Manager::searchStudent() const {
    int choice;
    std::cout << "1. Search By ID\n";
    std::cout << "2. Search By Name (fuzzy match)\n";
    std::cout << "Choose: ";

    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "Error: Choose 1 or 2! Re-enter: ";
    }

    bool found = false;
    if (choice == 1) {
        int id;
        std::cout << "Input ID: ";
        while (!(std::cin >> id)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Error: ID must be integer! Re-enter: ";
        }

        auto it = findStudentById(id);
        if (it != students.cend()) {
            it->showInfo();
            found = true;
        }
    } else if (choice == 2) {
        std::string name;
        std::cout << "Input Name (partial match): ";
        std::cin >> name;

        // 新增：模糊查询（名字包含输入字符串）
        for (const auto& student : students) {
            if (student.getName().find(name) != std::string::npos) {
                student.showInfo();
                found = true;
            }
        }
    }

    if (!found) {
        std::cout << "Student not found!\n";
    }
}

void Manager::modifyStudent() {
    int id;
    if (!isAdmin()) {
        std::cout << "❌ 无权限\n";
        return;
    }
    std::cout << "Input ID to modify: ";
    while (!(std::cin >> id)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "Error: ID must be integer! Re-enter: ";
    }

    auto it = findStudentById(id);
    if (it != students.end()) {
        std::string name;
        int age;
        double score;

        std::cout << "New Name: ";
        std::cin >> name;

        std::cout << "New Age (0-150): ";
        while (!(std::cin >> age) || age < 0 || age > 150) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Error: Age must be 0-150! Re-enter: ";
        }

        std::cout << "New Score (0.0-100.0): ";
        while (!(std::cin >> score) || score < 0.0 || score > 100.0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Error: Score must be 0.0-100.0! Re-enter: ";
        }

        it->setName(name);
        it->setAge(age);
        it->setScore(score);
        std::cout << "Student ID " << id << " modified successfully!\n";
    } else {
        std::cout << "Student ID " << id << " not found!\n";
    }
}

void Manager::showAllStudents() const {
    if (students.empty()) {
        std::cout << ManagerConst::EMPTY_DATA_PROMPT;
        return;
    }

    std::cout << "\n========== Student List ==========\n";
    // 新增：表头，对齐字段
    std::cout << std::left
              << std::setw(8) << "ID"
              << std::setw(12) << "| Name"
              << std::setw(8) << "| Age"
              << std::setw(12) << "| Score"
              << "\n----------------------------------\n";
    for (const auto& student : students) {
        student.showInfo();
    }
}

// 优化：文件写入失败提示更详细、追加模式改为覆盖（符合业务逻辑）
void Manager::saveToFile() const {
    std::ofstream ofs(filename, std::ios::trunc); // 明确覆盖模式，避免重复数据
    if (!ofs.is_open()) {
        std::cerr << "Failed to open file: " << filename << " (check path/permissions)\n";
        return;
    }

    for (const auto& student : students) {
        ofs << student.getId() << " "
            << student.getName() << " "
            << student.getAge() << " "
            << std::fixed << std::setprecision(1) << student.getScore() << "\n";
    }

    ofs.close();
    std::cout << "Data saved to " << filename << " successfully! Total: " << students.size() << " students\n";
}

// 优化：文件读取容错、错误提示
void Manager::loadFromFile() {
    std::ifstream ifs(filename);
    if (!ifs.is_open()) {
        std::cerr << "Warning: File " << filename << " not found, create new file when saving\n";
        return;
    }

    students.clear();
    int id;
    std::string name;
    int age;
    double score;
    int lineNum = 0;

    while (ifs >> id >> name >> age >> score) {
        lineNum++;
        // 新增：读取时校验数据合法性
        if (age < 0 || age > 150 || score < 0.0 || score > 100.0) {
            std::cerr << "Warning: Invalid data at line " << lineNum << ", skip this student\n";
            continue;
        }
        students.emplace_back(id, name, age, score);
    }

    // 新增：检查读取失败原因（是否是数据格式错误）
    if (!ifs.eof()) {
        std::cerr << "Warning: File " << filename << " has invalid data format (line " << lineNum + 1 << ")\n";
    }

    ifs.close();
    std::cout << "Loaded " << students.size() << " valid students from " << filename << "\n";
}

// 保持原有逻辑，仅增加注释
void Manager::sortByScore() {
    // 降序排序，分数高的在前
    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b) {
                  return a.getScore() > b.getScore();
              });
    std::cout << "Students sorted by score (descending) successfully!\n";
}