#include "EmployeeSearch.hpp"
bool IsTheNamesEqual(TEmployee* first, TEmployee* second)
{
    return(!FCompareEmployeeNames(first, second) && !FCompareEmployeeNames(second, first));
}

void BinarySearchEmployees(TLinkedList<TEmployee>* masterList, bool& isSorted)
{
    if (!isSorted) {
        TMergeSort<TEmployee>::Sort(*masterList, FCompareEmployeeNames);
        std::cout<<"Sorted the list with merge sort before binary search."<<std::endl;
        isSorted = true;
    }
    TArray<TEmployee> binarySearchArray(masterList->GetCount(),false);
    for (TNode<TEmployee>* n = masterList->GetHead()->GetNext(); n != masterList->GetTail(); n = n->GetNext()) {
        binarySearchArray.Add(n->GetData());
    }
    std::string firstName, lastName;
    std::cout<<"Write the last name: "<<std::endl;
    std::cin>> lastName;
    std::cout<<"Write the first name: "<<std::endl;
    std::cin >> firstName;
    TEmployee* key = new TEmployee(firstName, lastName);
    int result = TBinarySearch<TEmployee>::Search(binarySearchArray.GetArray(),binarySearchArray.GetSize(),key, FCompareEmployeeNames);

    if (result >= 0) {
        //Checks for more results by going left then right, then show all the employees between
        int first = result, last = result;
        int amount = 1;
        //Go left from start value while the names are alike.
        while (first > 0 && IsTheNamesEqual(binarySearchArray.GetData(first-1), key)) {
            first--;
            amount++;}
        while (last < binarySearchArray.GetSize()-1 && IsTheNamesEqual(binarySearchArray.GetData(last+1),key)) {
            last++;
            amount++;}

        std::cout<<"Found "<<amount<<" employees with that name."<<std::endl;
        for (int i = first; i <= last; i++) {
            binarySearchArray.GetData(i)->Print();}
    } else {
        std::cout<<"Not found"<<std::endl;
    }
    delete key;
}

void LinearSearchEmployees(TArray<TEmployee> *masterArray)
{
    std::string firstName, lastName;
    std::cout<<"Write the last name: "<<std::endl;
    std::cin>> lastName;
    std::cout<<"Write the first name: "<<std::endl;
    std::cin >> firstName;

    TEmployee* key = new TEmployee(firstName, lastName);
    int result = TLinearSearch<TEmployee>::Search(masterArray->GetArray(),key,masterArray->GetSize(), FCompareEmployeeNames);
    std::cout<<"Search result: "<<result<<std::endl;
    if (result >= 0) {
        masterArray->GetData(result)->Print();

    } else {
        std::cout<<"Not found"<<std::endl;
    }
    delete key;
}
