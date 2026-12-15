#include "EmployeeCompare.hpp"
bool FCompareEmployeeNames(const TEmployee* a, const TEmployee* b)
{
    if (a == nullptr || b == nullptr) {
        return false;
    }
    //Compares last names
    int check = FCompareStrings(a->GetLastName(), b->GetLastName());
    if (check == -1) { return true; } //If a comes first
    if (check == 1) { return false; } //If b comes first

    //Checks first names
    check = FCompareStrings(a->GetFirstName(), b->GetFirstName());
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
    int check = FCompareStrings(TEmployee::DepartmentToString( a->GetDepartment()),TEmployee::DepartmentToString(b->GetDepartment()));
    if (check == -1) { return true; }
    if (check == 1) { return false; }

    return FCompareEmployeeNames(a,b);
}