#include <iostream>
#include <ostream>
#include <string>
#include "Models/Employee.h"
#include"EmployeeCompare.h"
#include "MiscUtils.h"
#include "DataStructure.h"

static void PrintMenu()
{
	std::cout << std::endl;
	std::cout << "Category 2:" << std::endl;
	std::cout << "1: Show all employees from the linked list" << std::endl;
	std::cout << "2: Sort the linked list by name with Merge sort" << std::endl;
	std::cout << "3: Show all employees from the array" << std::endl;
	std::cout << "4: Sort the array by department with Quick sort" << std::endl;
	std::cout << "5: Search for employee with Binary Search" << std::endl;
	std::cout << "6: Search for employee with Linear search (Additional)" << std::endl;
	std::cout << "7: Exit" << std::endl;
	std::cout << "Choice: "<<std::endl;
}

int RunApp(int argc, char* argv[]) {
	TLinkedList<TEmployee> masterList(true);
	TArray<TEmployee> masterArray(1, false);

	TEmployee::loadInnEmployees(&masterArray, masterList);

	bool run = true, isSorted = false;
	int choise = 0;

	while (run) {
		PrintMenu();
		std::cin >> choise;
		if (std::cin.eof()) {break;}
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(100, '\n');
			choise = 0;
		}
		switch (choise) {
			case 1:
				std::cout<<"Prints the linked list"<<std::endl;
				for (TNode<TEmployee>* n = masterList.GetHead()->GetNext(); n != masterList.GetTail(); n = n->GetNext()) {
					n->GetData()->print();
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
					masterArray.GetData(i)->print();
				}
				break;
			case 4:
				TQuickSort<TEmployee>::Sort(masterArray.GetArray(),masterArray.GetSize(), FCompareDepartments);
				std::cout<<"Sorted by department with quick Sort"<<std::endl;

				break;
			case 5: {
				if (!isSorted) {
					TMergeSort<TEmployee>::Sort(masterList, FCompareEmployeeNames);
					std::cout<<"Sorted the list with merge sort before binary search."<<std::endl;
					isSorted = true;
				}
				TArray<TEmployee> binarySearchArray(masterList.GetCount(),false);
				for (TNode<TEmployee>* n = masterList.GetHead()->GetNext(); n != masterList.GetTail(); n = n->GetNext()) {
					binarySearchArray.Add(n->GetData());
				}

				std::string firstName, lastName;
				std::cout<<"Write the last name: "<<std::endl;
				std::cin>> lastName;
				std::cout<<"Write the first name: "<<std::endl;
				std::cin >> firstName;

				TEmployee* key = new TEmployee(firstName, lastName);
				int result = TBinarySearch<TEmployee>::Search(binarySearchArray.GetArray(),binarySearchArray.GetSize(),key, FCompareEmployeeNames);

				std::cout<<"Search result: "<<result<<std::endl;
				if (result >= 0) {
					binarySearchArray.GetData(result)->print();
				} else {
					std::cout<<"Not found"<<std::endl;
				}
				delete key;
				break;
			}
			case 6: {

				std::string firstName, lastName;
				std::cout<<"Write the last name: "<<std::endl;
				std::cin>> lastName;
				std::cout<<"Write the first name: "<<std::endl;
				std::cin >> firstName;

				TEmployee* key = new TEmployee(firstName, lastName);
				int result = TLinearSearch<TEmployee>::Search(masterArray.GetArray(),key,masterArray.GetSize(), FCompareEmployeeNames);
				std::cout<<"Search result: "<<result<<std::endl;
				if (result >= 0) {
					masterArray.GetData(result)->print();
				} else {
					std::cout<<"Not found"<<std::endl;
				}
				delete key;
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