
#include <iostream>
#include <ostream>

#include "../../../Common/DataStructures/TLinkedList.hpp"
#include "Models/Employee.h"

int RunApp(int argc, char* argv[]) {
	std::cout << "Runs 2"<<std::endl;
	int arraySize = 0;
	TLinkedList<TEmployee> employeeList(true);
	TEmployee** employeeArray = nullptr;

	loadInnEmployees(employeeArray, employeeList, arraySize);


	return 0;
}
