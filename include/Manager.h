#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Student.h"

namespace ManagerConst {
    constexpr const char* DEFAULT_FILE_PATH = "../data/students.txt";
    constexpr const char* MENU_TITLE = "===== Student Management System =====";
    constexpr const char* EMPTY_DATA_PROMPT = "No student data!\n";
}

enum Role { ADMIN, USER };

class Manager{
private:
    std::vector<Student> students;
    std::string filename;

    std::string adminUser = "admin";
    std::string adminPwd = "lingyun";
    std::string guestUser = "user";
    std::string guestPwd = "123";

    Role currentRole; // 当前角色

    std::vector<Student>::iterator findStudentById(int id);
    std::vector<Student>::const_iterator findStudentById(int id) const;
public:
    Manager() : filename(ManagerConst::DEFAULT_FILE_PATH) { loadFromFile(); }
    Manager(const std::string& filename);

    bool login(); 
    bool isAdmin() const;

    void showMenu() const;
    void addStudent();
    void deleteStudent();
    void searchStudent() const;
    void modifyStudent();
    void showAllStudents() const;
    void saveToFile() const;
    void loadFromFile();
    bool isIdExist(int id) const;
    void sortByScore();
};
