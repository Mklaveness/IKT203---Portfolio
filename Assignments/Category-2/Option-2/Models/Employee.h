#ifndef KATEGORI2_EMPLOYEE_H
#define KATEGORI2_EMPLOYEE_H
#include <string>

//LoadInnEmployees
#include "../../Common/DataStructures/TLinkedList.hpp"
#include "DataStructures/TArray.h"

enum EDepartment {
    IT,
    Finance,
    HR,
    Marketing,
    Sales,

    //Always last, keeps count of how many departments there is.
    DepartmentCount
};


class TEmployee {
public:
    //Constructor
    TEmployee(std::string firstName, std::string lastName);

    //Turn the enum value to a string
    static std::string departmentToString(EDepartment department);


    const std::string& getFirstName() const{ return firstName; }
    const std::string& getLastName() const { return lastName; }
    EDepartment getDepartment() const { return department; }

    void print() const;

private:
    std::string firstName;
    std::string lastName;
    EDepartment department;
};


void loadInnEmployees(TArray<TEmployee>* Arr, TLinkedList<TEmployee>& List, int& arraySize);

#endif //KATEGORI2_EMPLOYEE_H
