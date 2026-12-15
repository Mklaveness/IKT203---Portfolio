#pragma once
#include "../Models/Employee.h"
#include "EmployeeCompare.hpp"
#include "MiscUtils.h"
void BinarySearchEmployees(TLinkedList<TEmployee>* masterList, bool& isSorted);
void LinearSearchEmployees(TArray<TEmployee>* masterArray);


