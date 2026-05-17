#include "Student.h"
#include <iomanip>

Student::Student()
    :m_id(StudentConst::DEFAULT_ID)
    ,m_name(StudentConst::DEFAULT_NAME)
    ,m_age(StudentConst::DEFAULT_AGE)
    ,m_score(StudentConst::DEFAULT_SCORE)
{}

Student::Student(int id,const std::string& name,int age,double score):m_id(id),m_name(name),m_age(age),m_score(score)
{
    if (age < 0 || age > 150) {
        m_age = StudentConst::DEFAULT_AGE;
        std::cerr << "Warning: Invalid age, set to default(" << StudentConst::DEFAULT_AGE << ")\n";
    }
    if (score < 0.0 || score > 100.0) {
        m_score = StudentConst::DEFAULT_SCORE;
        std::cerr << "Warning: Invalid score, set to default(" << StudentConst::DEFAULT_SCORE << ")\n";
    }
}

int Student::getId() const 
{
    return m_id;
}

std::string Student::getName() const
{
    return m_name;
}

int Student::getAge() const
{
    return m_age;
}

double Student::getScore() const
{
    return m_score;
}

void Student::setName(const std::string& name)
{
    m_name = name;
}

void Student::setAge(int age)
{
    if (age >= 0 && age <= 100) {
        m_age = age;
    } else {
        std::cerr << "Error: Age must be 0-100, keep original value(" << m_age << ")\n";
    }
}

void Student::setScore(double score)
{
    if (score >= 0.0 && score <= 100.0) {
        m_score = score;
    } else {
        std::cerr << "Error: Score must be 0.0-100.0, keep original value(" << m_score << ")\n";
    }
}

void Student::showInfo() const
{
    std::cout << std::left
              << std::setw(8) << "ID: " << m_id
              << std::setw(12) << " | Name: " << m_name
              << std::setw(8) << " | Age: " << m_age
              << std::setw(12) << " | Score: " << std::fixed << std::setprecision(1) << m_score
              << std::endl;
}