#include <iostream>
#include <limits> // 新增：处理输入容错
#include "Manager.h"

int main() {
    // 改动：使用默认构造函数，简化代码
    Manager manager;

    if(!manager.login())
    {
        return 1;
    }

    int choice;
    std::cout << "=== Welcome to Student Management System ===\n";

    while (true) {
        manager.showMenu();

        while (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Error: Please enter a number (0-6)! Re-enter: ";
        }

        switch (choice) {
        case 1: manager.addStudent(); break;
        case 2: manager.deleteStudent(); break;
        case 3: manager.searchStudent(); break;
        case 4: manager.modifyStudent(); break;
        case 5: manager.showAllStudents(); break;
        case 6: manager.sortByScore(); break;
        case 0:
            std::cout << "\nThank you for using! Bye!\n";
            return 0;
        default:
            std::cerr << "Error: Invalid choice! Please choose 0-7\n";
        }

        // 新增：暂停一下，让用户看清操作结果
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
    }

    return 0;
}