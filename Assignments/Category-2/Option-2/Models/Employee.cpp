#include "Employee.h"
#include <utility>
#include "MiscUtils/RandomNumber.h"
#include <cctype>

//LoadInnEmployees
#include "StructureReader.h"
#include "iostream"
#include "DataStructures/TArray.h"

std::string TEmployee::departmentToString(const EDepartment department)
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

void TEmployee::loadInnEmployees(TArray<TEmployee>* Arr, TLinkedList<TEmployee>& List, int& arraySize)
{
    //Uses ReadNamesFromFile to get each first and last name of each employee in the file, then adds them to the array and linkedlist
    ReadNamesFromFile([&](const int aIndex, const int aTotalCount, const std::string& aFirstName, const std::string& aLastName)  {

        //Creates a new array with the right amount of spaces
        if (aIndex == 0) {
            Arr->SetCapacity(aTotalCount);
        }

        //Checks if the file is finished  or something wrong has happened.
        if (aIndex >= aTotalCount) {
            return false;
        }
        //Creates a new employee
        TEmployee* currEmployee = new TEmployee(aFirstName, aLastName);
        //Adds the employee to the array and the linked List,
        Arr->Add(currEmployee);
        List.Append(currEmployee);
        arraySize++;

        //Tells the lamda function to make another iteration.
        return true;
    });
}


void TEmployee::print() const
{
    std::cout<<"---------------------"<<std::endl;
    std::cout<<"First name: "<<getFirstName()<<std::endl<<"Last name: "<<getLastName()<<std::endl;
    std::cout<<"Department: "<<departmentToString(getDepartment())<<std::endl;
    std::cout<<"---------------------"<<std::endl;
}
