#ifndef KATEGORI2_EMPLOYEE_H
#define KATEGORI2_EMPLOYEE_H
#include <algorithm>
#include <string>
#include <utility>
#include "MiscUtils/RandomNumber.h"

enum EDepartment {
    IT,
    Finance,
    HR,
    Marketing,
    Sales,

    //Always last, keeps count of how many departments there is.
    DepartmentCount
};

inline std::string departmentToString(const EDepartment department)
{
    switch (department) {
        case IT: return "IT";
            case Finance: return "Finance";
            case HR: return "HR";
            case Marketing: return "Marketing";
            case Sales: return "Sales";
        default: return "Not a department!";
    }
}

class TEmployee {
public:
    const std::string& getFirstName()
    {
        return firstName;
    }
    const std::string& getLastName()
    {
        return lastName;
    }
    EDepartment getDepartment() const
    {
        return department;
    }
    //Constructor
    TEmployee(std::string firstName, std::string lastName) : firstName(std::move(firstName)), lastName(std::move(lastName))
    {
        //Assigns random department for each employee.
        department = static_cast<EDepartment>(getRandomNumber(0, DepartmentCount-1));
    }

private:
    std::string firstName;
    std::string lastName;
    EDepartment department;
};
#endif //KATEGORI2_EMPLOYEE_H
