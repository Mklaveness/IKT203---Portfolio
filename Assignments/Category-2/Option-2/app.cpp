
#include <iostream>
#include <ostream>
#include <string>
#include "../../../Common/DataStructures/TLinkedList.hpp"
#include "DataStructures/TArray.h"
#include "MiscUtils/MergeSortList.h"
#include "MiscUtils/QuickSort.h"
#include "Models/Employee.h"

int FCompareStrings(const std::string& a, const std::string& b)
{
	//Gets the length of the shortest name.
	size_t size = (a.length() < b.length()) ? a.length() : b.length();

	for (size_t i = 0; i < size; i++) {
		int aLetter = std::tolower(static_cast<unsigned char>(a[i]));
		int bLetter = std::tolower(static_cast<unsigned char>(b[i]));

		if (aLetter != bLetter) {
			return (aLetter < bLetter) ? -1 : 1; //If a letter comes before b letter, then send -1 else 1
		}
	}
	//All the letters are the same at this point. Shortest name comes first or continue.
	if (a.length() == b.length()) { return 0; }
	else return (a.length() < b.length()) ? -1 : 1;
}

bool FCompareEmployeeNames(const TEmployee* a, const TEmployee* b)
{
	if (a == nullptr || b == nullptr) {
		return false;
	}
	//Compares last names
	int check = FCompareStrings(a->getLastName(), b->getLastName());
	if (check == -1) { return true; } //If a comes first
	if (check == 1) { return false; } //If b comes first

	//Checks first names
	check = FCompareStrings(a->getFirstName(), b->getFirstName());
	if (check == -1) { return true; }
	if (check == 1) { return false; }

	//Names are identical. a does not come before b
	return false;
}
bool FCompareDepartments(const TEmployee* a, const TEmployee* b)
{
	if (a == nullptr || b == nullptr) {
		return false;
	}
	int check = FCompareStrings(TEmployee::departmentToString( a->getDepartment()),TEmployee::departmentToString(b->getDepartment()));
	if (check == -1) { return true; }
	if (check == 1) { return false; }

	return FCompareEmployeeNames(a,b);
}

int RunApp(int argc, char* argv[]) {
	std::cout << "Runs 2"<<std::endl;
	int arraySize = 0;
	TLinkedList<TEmployee> masterList(true);
	TArray<TEmployee> masterArray(100, false);

	loadInnEmployees(&masterArray, masterList, arraySize);

	TMergeSort<TEmployee>::MergeSort(masterList, FCompareEmployeeNames);

	std::cout<<"Sorted ----------------------------------------"<<std::endl;



	/*for (int i = 0; i < masterList.GetCount(); i++) {
		TEmployee* temp = masterList.GetObject(i);
		if (temp != nullptr) {
			temp->print();
		}
	}*/
	TQuickSort<TEmployee>::Sort(masterArray.GetArray(),masterArray.GetSize(), FCompareDepartments);
	for (int i = 0; i < masterArray.GetSize(); i++) {
		TEmployee* temp = masterArray.GetObject(i);
		if (temp != nullptr) {
			temp->print();
		}
	}
	std::cout<<masterList.GetCount()<<masterArray.GetSize()<<std::endl;

	return 0;
}
