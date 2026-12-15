#ifndef KATEGORI2_EMPLOYEE_H
#define KATEGORI2_EMPLOYEE_H
#include <string>

#include "DataStructure.h"
#include "DataStructures/TArray.hpp"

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

    std::string firstName;
    std::string lastName;
    EDepartment department;
public:
    TEmployee(std::string firstName, std::string lastName);

    static std::string DepartmentToString(EDepartment department);


    const std::string& GetFirstName() const{ return firstName; }
    const std::string& GetLastName() const { return lastName; }
    EDepartment GetDepartment() const { return department; }

    void Print() const;

    static void LoadInnEmployees(TArray<TEmployee>* Arr, TLinkedList<TEmployee>& List);
};



#endif //KATEGORI2_EMPLOYEE_H
