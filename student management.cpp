#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Student {
private:
    int rollNo;
    char name[50];
    float marks;

public:
    void getData() {
        cout << "\nEnter Roll Number: ";
        cin >> rollNo;

        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Marks: ";
        cin >> marks;
    }

    void showData() {
        cout << "\nRoll Number : " << rollNo;
        cout << "\nName        : " << name;
        cout << "\nMarks       : " << marks << endl;
    }

    int getRollNo() {
        return rollNo;
    }

    void updateData() {
        cin.ignore();

        cout << "Enter New Name: ";
        cin.getline(name, 50);

        cout << "Enter New Marks: ";
        cin >> marks;
    }
};

// Function to add student
void addStudent() {
    Student s;

    ofstream file("students.dat", ios::binary | ios::app);

    s.getData();

    file.write((char*)&s, sizeof(s));

    file.close();

    cout << "\nStudent record added successfully!\n";
}

// Function to display all students
void displayStudents() {
    Student s;

    ifstream file("students.dat", ios::binary);

    if (!file) {
        cout << "\nFile not found!\n";
        return;
    }

    cout << "\n===== Student Records =====\n";

    while (file.read((char*)&s, sizeof(s))) {
        s.showData();
        cout << "--------------------------\n";
    }

    file.close();
}

// Function to search student
void searchStudent() {
    Student s;
    int roll;
    bool found = false;

    ifstream file("students.dat", ios::binary);

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    while (file.read((char*)&s, sizeof(s))) {
        if (s.getRollNo() == roll) {
            cout << "\nStudent Found!\n";
            s.showData();
            found = true;
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nStudent not found!\n";
    }
}

// Function to update student
void updateStudent() {
    Student s;
    int roll;
    bool found = false;

    fstream file("students.dat", ios::binary | ios::in | ios::out);

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    while (file.read((char*)&s, sizeof(s))) {

        if (s.getRollNo() == roll) {
            cout << "\nCurrent Details:\n";
            s.showData();

            cout << "\nEnter New Details:\n";
            s.updateData();

            int pos = (-1) * sizeof(s);

            file.seekp(pos, ios::cur);

            file.write((char*)&s, sizeof(s));

            cout << "\nRecord Updated Successfully!\n";

            found = true;
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nStudent not found!\n";
    }
}

// Function to delete student
void deleteStudent() {
    Student s;
    int roll;
    bool found = false;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    while (file.read((char*)&s, sizeof(s))) {

        if (s.getRollNo() == roll) {
            found = true;
        }
        else {
            temp.write((char*)&s, sizeof(s));
        }
    }

    file.close();
    temp.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found) {
        cout << "\nRecord Deleted Successfully!\n";
    }
    else {
        cout << "\nStudent not found!\n";
    }
}

// Main Function
int main() {

    int choice;

    do {
        cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addStudent();
            break;

        case 2:
            displayStudents();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            updateStudent();
            break;

        case 5:
            deleteStudent();
            break;

        case 6:
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}