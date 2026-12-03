
#include <iostream>
#include <ostream>
#include <string>
#include "Models/Employee.h"
#include"EmployeeCompare.h"
#include "MiscUtils.h"
#include "DataStructure.h"

int RunApp(int argc, char* argv[]) {
	std::cout << "Runs 2"<<std::endl;
	int arraySize = 0;
	TLinkedList<TEmployee> masterList(true);
	TArray<TEmployee> masterArray(100, false);

	loadInnEmployees(&masterArray, masterList, arraySize);

	TMergeSort<TEmployee>::Sort(masterList, FCompareEmployeeNames);

	std::cout<<"Sorted ----------------------------------------"<<std::endl;


	TArray<TEmployee> binarySearchArray(masterList.GetCount(),false);
	for (TNode<TEmployee>* n = masterList.GetHead()->GetNext(); n != masterList.GetTail(); n = n->GetNext()) {
		binarySearchArray.Add(n->GetData());
	}
	binarySearchArray.Print();

	std::string firstName, lastName;
	std::cout<<"Write the first name: "<<endl;
	std::getline(std::cin, firstName);
	std::cout<<"Write the last name: "<<endl;
	std::getline(std::cin, lastName);

	TEmployee* key = new TEmployee(firstName, lastName);
	int result = TBinarySearch<TEmployee>::Search(binarySearchArray.GetArray(),binarySearchArray.GetSize(),key, FCompareEmployeeNames);

	std::cout<<"Search result: "<<result<<std::endl;
	if (result >= 0) {
		binarySearchArray.GetObject(result)->print();

	}
	TQuickSort<TEmployee>::Sort(masterArray.GetArray(),masterArray.GetSize(), FCompareDepartments);


	std::cout<<masterList.GetCount()<<masterArray.GetSize()<<std::endl;

	delete key;
	return 0;
}
