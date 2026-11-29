#include "Employee.h"
#include <utility>
#include "MiscUtils/RandomNumber.h"

std::string departmentToString(const EDepartment department)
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

//Constructor
TEmployee::TEmployee(std::string firstName, std::string lastName) : firstName(std::move(firstName)), lastName(std::move(lastName))
{
    //Assigns random department for each employee.
    department = static_cast<EDepartment>(getRandomNumber(0, DepartmentCount-1));
}