#pragma once
#include "../Models/Employee.h"
#include "EmployeeCompare.hpp"
#include "MiscUtils.h"

//Big O if the list is sorted:
//Time complexity is first O(n), when it copies the list to the new array.
//Then it is O(log(n) + k) where log(n) is binary search and k is the amount of employees with the same name.
//Space is O(n) because it copies the whole list to a new array.
void BinarySearchEmployees(TLinkedList<TEmployee>* masterList, bool& isSorted);


void LinearSearchEmployees(TArray<TEmployee>* masterArray);


