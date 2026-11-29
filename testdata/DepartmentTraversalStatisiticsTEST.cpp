/*
 * Testing for both Department Statistics and Traversal
 */

#include "../include/DepartmentTree.h"

using namespace std;

DepartmentTree dt;
string reason;

int main () {
    cout << "<!!!> YOU ARE RUNNING THE TEST FILE: DepartmentTraversalStatisticsTEST. <!!!> \n" << endl;

    cout << "== CHECKING IF DEPARTMENT STATISTICS BEHAVE CORRECTLY WHEN EMPTY TREE ==\n" << endl;

    dt.departmentStats();

    cout << "DONE\n" << endl;

    cout << "== FILLING OUT DEPARTMENT TREE FOR TESTING ==\n" << endl;

    dt.addRoot("ROOT", reason);
    dt.addDepartment("1", "ROOT", reason);
    dt.addDepartment("2", "ROOT", reason);
    dt.addDepartment("3", "ROOT", reason);
    dt.addDepartment("4", "ROOT", reason);
    dt.addDepartment("11", "1", reason);
    dt.addDepartment("21", "2", reason);
    dt.addDepartment("31", "3", reason);
    dt.addDepartment("41", "4", reason);
    dt.addDepartment("22", "2", reason);
    dt.addDepartment("42", "4", reason);
    dt.addDepartment("421", "42", reason);
    dt.addDepartment("221", "22", reason);

    cout << "DONE\n" << endl;

    cout << "== CHECKING DISPLAY HIERARCHY ==\n" << endl;

    dt.displayHierarchy();

    cout << "\nDONE\n" << endl;

    cout << "== CHECKING DEPARTMENT STATISTICS ==\n" << endl;

    dt.departmentStats();

    cout << "\nDONE\n" << endl;

    cout << "== CHECKING PREORDER TRAVERSAL ==\n" << endl;

    dt.preorder();

    cout << "\nDONE\n" << endl;

    cout << "== CHECKING POSTORDER TRAVERSAL ==\n" << endl;

    dt.postorder();

    cout << "\nDONE\n" << endl;

    cout << "== CHECKING LEVELORDER TRAVERSAL ==\n" << endl;

    dt.levelorder();

    cout << "\nDONE\n" << endl;

    cout << "== TESTING DONE ==" << endl;

    return 0;
}
