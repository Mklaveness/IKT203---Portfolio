
#include <iostream>
#include <ostream>
#include <string>
#include "../../../Common/DataStructures/TLinkedList.hpp"
#include "MiscUtils/MergeSortList.h"
#include "Models/Employee.h"

int compareStringIgnoreUpperCase(const std::string& a, const std::string& b)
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

bool FCompareBanKAccount(const TEmployee* a, const TEmployee* b)
{
	if (a == nullptr || b == nullptr) {
		return false;
	}
	//Compares last names
	int check = compareStringIgnoreUpperCase(a->getLastName(), b->getLastName());
	if (check == -1) { return true; } //If a comes first
	if (check == 1) { return false; } //If b comes first

	//Checks first names
	check = compareStringIgnoreUpperCase(a->getFirstName(), b->getFirstName());
	if (check == -1) { return true; }
	if (check == 1) { return false; }

	//Names are identical. a does not come before b
	return false;
}

int RunApp(int argc, char* argv[]) {
	std::cout << "Runs 2"<<std::endl;
	int arraySize = 0;
	TLinkedList<TEmployee> masterList(true);
	TEmployee** masterArray = nullptr;

	loadInnEmployees(masterArray, masterList, arraySize);

	TMergeSort<TEmployee>::MergeSort(masterList, FCompareBanKAccount);

	std::cout<<"Sorted ----------------------------------------"<<std::endl;



	for (int i = 0; i < masterList.GetCount(); i++) {
		TEmployee* temp = masterList.GetObject(i);
		if (temp != nullptr) {
			temp->print();
		}
	}
	std::cout<<masterList.GetCount()<<arraySize<<std::endl;

	return 0;
}
