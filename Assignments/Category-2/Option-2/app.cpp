#include <iostream>
#include <ostream>
#include <string>
#include "Models/Employee.h"
#include "Employee/EmployeeCompare.hpp"
#include "MiscUtils.h"
#include "DataStructure.h"
#include "Employee/EmployeeSearch.hpp"

static void PrintMenu()
{
	std::cout << std::endl;
	std::cout << "Category 2:" << std::endl;
	std::cout << "1: Show all employees from the linked list" << std::endl;
	std::cout << "2: Sort the linked list by name with Merge sort (sorts on Last name then First name)" << std::endl;
	std::cout << "3: Show all employees from the array" << std::endl;
	std::cout << "4: Sort the array by department with Quick sort (sorts on Department then Last name then First name)" << std::endl;
	std::cout << "5: Search for employee with Binary Search (can return multiple employees)" << std::endl;
	std::cout << "6: Search for employee with Linear search (Additional)" << std::endl;
	std::cout << "7: Exit" << std::endl;
	std::cout << "Choice: "<<std::endl;
}

int RunApp(int argc, char* argv[]) {
	TLinkedList<TEmployee> masterList(true);
	TArray<TEmployee> masterArray(1, false);

	TEmployee::LoadInnEmployees(&masterArray, masterList);

	bool run = true, isSorted = false;
	int choice = 0;

	while (run) {
		PrintMenu();
		std::cin >> choice;
		if (std::cin.eof()) {break;}
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(100, '\n');
			choice = 0;
		}
		switch (choice) {
			case 1:
				std::cout<<"Prints the linked list"<<std::endl;
				for (TNode<TEmployee>* n = masterList.GetHead()->GetNext(); n != masterList.GetTail(); n = n->GetNext()) {
					n->GetData()->Print();
				}
				break;
			case 2:
				TMergeSort<TEmployee>::Sort(masterList, FCompareEmployeeNames);
				std::cout<<"Sorted by merge Sort"<<std::endl;
				isSorted = true;
				break;
			case 3:
				std::cout<<"Prints the array"<<std::endl;
				for (int i= 0; i < masterArray.GetSize(); i++) {
					masterArray.GetData(i)->Print();
				}
				break;
			case 4:
				TQuickSort<TEmployee>::Sort(masterArray.GetArray(),masterArray.GetSize(), FCompareDepartments);
				std::cout<<"Sorted by department with quick Sort"<<std::endl;
				break;
			case 5: {
				BinarySearchEmployees(&masterList, isSorted);
				break;
			}
			case 6: {
				LinearSearchEmployees(&masterArray);
				break;
			}
			case 7:
				run = false;
				break;
			default:
				std::cout<<"Invalid input!"<<std::endl;
				break;
		}
	}
	return 0;
}