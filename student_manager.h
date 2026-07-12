#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "student.h"

const int MAX_STUDENTS = 100;

class StudentManager {
private:
    Student students[MAX_STUDENTS];
    int count;
    bool sortedByRoll;

public:
    StudentManager();

    // CRUD operations
    void addStudent();
    void displayAll();
    void updateStudent();
    void deleteStudent();

    // Searching
    int linearSearch(int rollNo);
    int binarySearch(int rollNo);
    void searchLinearMenu();
    void searchBinaryMenu();

    // Sorting
    void bubbleSortByRollNo();
    void selectionSortByMarks();
    void insertionSortByName();

    // File persistence
    void loadFromFile();
    void saveToFile();
};

#endif
