#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "student_manager.h"

using namespace std;

const string DATA_FILE = "students.txt";

StudentManager::StudentManager() {
    count = 0;
    sortedByRoll = false;
    loadFromFile();
}

// ---------------- CRUD ----------------

void StudentManager::addStudent() {
    if (count >= MAX_STUDENTS) {
        cout << "Student list is full. Cannot add more records.\n";
        return;
    }

    Student s;
    cout << "Enter Roll No: ";
    cin >> s.rollNo;

    if (linearSearch(s.rollNo) != -1) {
        cout << "A student with this Roll No already exists.\n";
        return;
    }

    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, s.name);
    cout << "Enter Age: ";
    cin >> s.age;
    cin.ignore();
    cout << "Enter Department: ";
    getline(cin, s.department);
    cout << "Enter Marks: ";
    cin >> s.marks;

    students[count] = s;
    count++;
    sortedByRoll = false;

    saveToFile();
    cout << "Student added successfully.\n";
}

void StudentManager::displayAll() {
    if (count == 0) {
        cout << "No student records found.\n";
        return;
    }

    cout << "\n" << left
         << setw(10) << "Roll No"
         << setw(20) << "Name"
         << setw(6) << "Age"
         << setw(15) << "Department"
         << setw(8) << "Marks" << "\n";
    cout << string(59, '-') << "\n";

    for (int i = 0; i < count; i++) {
        cout << left
             << setw(10) << students[i].rollNo
             << setw(20) << students[i].name
             << setw(6) << students[i].age
             << setw(15) << students[i].department
             << setw(8) << students[i].marks << "\n";
    }
}

void StudentManager::updateStudent() {
    int rollNo;
    cout << "Enter Roll No of student to update: ";
    cin >> rollNo;

    int index = linearSearch(rollNo);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    cin.ignore();
    cout << "Enter new Name: ";
    getline(cin, students[index].name);
    cout << "Enter new Age: ";
    cin >> students[index].age;
    cin.ignore();
    cout << "Enter new Department: ";
    getline(cin, students[index].department);
    cout << "Enter new Marks: ";
    cin >> students[index].marks;

    sortedByRoll = false;
    saveToFile();
    cout << "Student record updated.\n";
}

void StudentManager::deleteStudent() {
    int rollNo;
    cout << "Enter Roll No of student to delete: ";
    cin >> rollNo;

    int index = linearSearch(rollNo);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    for (int i = index; i < count - 1; i++) {
        students[i] = students[i + 1];
    }
    count--;

    saveToFile();
    cout << "Student record deleted.\n";
}

// ---------------- Searching ----------------

int StudentManager::linearSearch(int rollNo) {
    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == rollNo) {
            return i;
        }
    }
    return -1;
}

int StudentManager::binarySearch(int rollNo) {
    int low = 0, high = count - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (students[mid].rollNo == rollNo) {
            return mid;
        } else if (students[mid].rollNo < rollNo) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

void StudentManager::searchLinearMenu() {
    int rollNo;
    cout << "Enter Roll No to search: ";
    cin >> rollNo;

    int index = linearSearch(rollNo);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Found -> Name: " << students[index].name
         << ", Age: " << students[index].age
         << ", Department: " << students[index].department
         << ", Marks: " << students[index].marks << "\n";
}

void StudentManager::searchBinaryMenu() {
    if (!sortedByRoll) {
        cout << "Records must be sorted by Roll No first (Menu option: Sort by Roll No).\n";
        return;
    }

    int rollNo;
    cout << "Enter Roll No to search: ";
    cin >> rollNo;

    int index = binarySearch(rollNo);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Found -> Name: " << students[index].name
         << ", Age: " << students[index].age
         << ", Department: " << students[index].department
         << ", Marks: " << students[index].marks << "\n";
}

// ---------------- Sorting ----------------

void StudentManager::bubbleSortByRollNo() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (students[j].rollNo > students[j + 1].rollNo) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
    sortedByRoll = true;
    cout << "Records sorted by Roll No (ascending).\n";
}

void StudentManager::selectionSortByMarks() {
    for (int i = 0; i < count - 1; i++) {
        int highest = i;
        for (int j = i + 1; j < count; j++) {
            if (students[j].marks > students[highest].marks) {
                highest = j;
            }
        }
        if (highest != i) {
            Student temp = students[i];
            students[i] = students[highest];
            students[highest] = temp;
        }
    }
    sortedByRoll = false;
    cout << "Records sorted by Marks (descending).\n";
}

void StudentManager::insertionSortByName() {
    for (int i = 1; i < count; i++) {
        Student key = students[i];
        int j = i - 1;
        while (j >= 0 && students[j].name > key.name) {
            students[j + 1] = students[j];
            j--;
        }
        students[j + 1] = key;
    }
    sortedByRoll = false;
    cout << "Records sorted by Name (A-Z).\n";
}

// ---------------- File persistence ----------------

void StudentManager::loadFromFile() {
    ifstream file(DATA_FILE);
    if (!file.is_open()) {
        return;
    }

    count = 0;
    string line;
    while (getline(file, line) && count < MAX_STUDENTS) {
        stringstream ss(line);
        string field;
        Student s;

        getline(ss, field, ',');
        s.rollNo = stoi(field);
        getline(ss, s.name, ',');
        getline(ss, field, ',');
        s.age = stoi(field);
        getline(ss, s.department, ',');
        getline(ss, field, ',');
        s.marks = stof(field);

        students[count] = s;
        count++;
    }

    file.close();
    sortedByRoll = false;
}

void StudentManager::saveToFile() {
    ofstream file(DATA_FILE);
    for (int i = 0; i < count; i++) {
        file << students[i].rollNo << ","
             << students[i].name << ","
             << students[i].age << ","
             << students[i].department << ","
             << students[i].marks << "\n";
    }
    file.close();
}
