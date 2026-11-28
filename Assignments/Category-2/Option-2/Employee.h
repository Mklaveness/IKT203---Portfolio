#ifndef KATEGORI2_EMPLOYEE_H
#define KATEGORI2_EMPLOYEE_H
#include <algorithm>
#include <string>
#include <utility>

enum EDepartment {
    IT,
    Finance,
    HR,
    Marketing,
    Sales
};

class TEmployee {
public:
    std::string getFirstName()
    {
        return firstName;
    }
    std::string getLastName()
    {
        return lastName;
    }
    EDepartment getDepartment()
    {
        return department;
    }
    //Constructor
    TEmployee(std::string firstName, std::string lastName) : firstName(std::move(firstName)), lastName(std::move(lastName)), department(department)
    {
        ID++;
    }
private:
    int ID = 0;
    std::string firstName;
    std::string lastName;
    EDepartment department;
};
#endif //KATEGORI2_EMPLOYEE_H
