#pragma once
#include<iostream>
#include<string>

namespace StudentConst {
    constexpr int DEFAULT_ID = 0;
    constexpr const char* DEFAULT_NAME = "";
    constexpr int DEFAULT_AGE = 0;
    constexpr double DEFAULT_SCORE = 0.0;
}

class Student{
private:
    int m_id;
    std::string m_name;
    int m_age;
    double m_score;

public:
    Student();

    Student(int id, const std::string &name, int age, double score);

    //getter
    int getId() const;
    std::string getName() const;
    int getAge() const;
    double getScore() const;

    //setter
    void setName(const std::string& name);
    void setAge(int age);
    void setScore(double score);

    void showInfo() const;

};