#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

class Student {
public:
    int rollNo;
    char name[50];
    float marks;

    void input() {
        cout << "Enter Roll Number: ";
        cin >> rollNo;
        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() {
        cout << "\nRoll Number : " << rollNo;
        cout << "\nName        : " << name;
        cout << "\nMarks       : " << marks << endl;
    }
};

void addStudent() {
    Student s;
    ofstream file("student.dat", ios::binary | ios::app);

    s.input();
    file.write((char*)&s, sizeof(s));
    file.close();

    cout << "\nStudent Record Added Successfully!\n";
}

void displayStudents() {
    Student s;
    ifstream file("student.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s))) {
        s.display();
        cout << "---------------------";
    }

    file.close();
}

void searchStudent() {
    Student s;
    int roll, found = 0;

    cout << "Enter Roll Number to Search: ";
    cin >> roll;

    ifstream file("student.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            s.display();
            found = 1;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Student Not Found!\n";
}

void updateStudent() {
    Student s;
    int roll, found = 0;

    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    fstream file("student.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            cout << "\nEnter New Details:\n";
            s.input();

            int pos = file.tellg();
            file.seekp(pos - sizeof(s));
            file.write((char*)&s, sizeof(s));

            found = 1;
            break;
        }
    }

    file.close();

    if (found)
        cout << "Record Updated Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

void deleteStudent() {
    Student s;
    int roll, found = 0;

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("student.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo != roll)
            temp.write((char*)&s, sizeof(s));
        else
            found = 1;
    }

    file.close();
    temp.close();

    remove("student.dat");
    rename("temp.dat", "student.dat");

    if (found)
        cout << "Record Deleted Successfully!\n";
    else
        cout << "Student Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n====== STUDENT MANAGEMENT SYSTEM ======\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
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
            cout << "Thank You!\n";
            break;
        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
