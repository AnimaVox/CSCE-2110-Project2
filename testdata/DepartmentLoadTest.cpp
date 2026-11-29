/*
 * Testing for Department Tree and file loading by: Dean Foote
 */

#include "../include/FileLoader.h"
#include "../include/DepartmentTree.h"

#include <iostream>
#include <string>

using namespace std;

void clearLine() { // Small helper function that clears leftover input (e.g. after a bad menu choice)
    cin.ignore(1000, '\n');
}

void resetInput() {
    cin.clear();
    clearLine();
}

int main() {
    DepartmentTree tree;

    // --- SETUP FILE LOADING ---
    cout << "TESTING FILE LOADING FOR DEPARTMENTS\n" << endl;

    const string dataDir = "data";
    LoadResult result = FileLoader::loadDepartments(dataDir, tree);
    if (!result.fileOpened) {
        cout << "Could not load departments.txt from |" << dataDir << "|. Make sure it's in the 'data' folder." << endl;
        return 1; // File didn't load correctly. Stop here!
    }

    cout << "\nResulting hierarchy:" << endl;
    tree.displayHierarchy();

    cout << "\nProgram finished successfully" << endl;
}
