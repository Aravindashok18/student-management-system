#include <iostream>
#include "student_manager.h"

using namespace std;

void printMenu() {
    cout << "\n========== Student Management System ==========\n";
    cout << "1. Add Student\n";
    cout << "2. Display All Students\n";
    cout << "3. Update Student\n";
    cout << "4. Delete Student\n";
    cout << "5. Search Student (Linear Search)\n";
    cout << "6. Search Student (Binary Search)\n";
    cout << "7. Sort by Roll No (Bubble Sort - needed before Binary Search)\n";
    cout << "8. Sort by Marks (Selection Sort)\n";
    cout << "9. Sort by Name (Insertion Sort)\n";
    cout << "0. Exit\n";
    cout << "=================================================\n";
    cout << "Enter your choice: ";
}

int main() {
    StudentManager manager;
    int choice;

    do {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1: manager.addStudent(); break;
            case 2: manager.displayAll(); break;
            case 3: manager.updateStudent(); break;
            case 4: manager.deleteStudent(); break;
            case 5: manager.searchLinearMenu(); break;
            case 6: manager.searchBinaryMenu(); break;
            case 7: manager.bubbleSortByRollNo(); break;
            case 8: manager.selectionSortByMarks(); break;
            case 9: manager.insertionSortByName(); break;
            case 0: cout << "Exiting. Goodbye!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
