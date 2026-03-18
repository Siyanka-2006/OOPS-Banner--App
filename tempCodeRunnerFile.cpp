#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Student {
public:
    int roll;
    char name[50];
    float marks;

    void input() {
        cout << "Enter Roll Number: ";
        cin >> roll;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() {
        cout << "Roll: " << roll << endl;
        cout << "Name: " << name << endl;
        cout << "Marks: " << marks << endl;
    }
};

void addStudent() {
    Student s;
    ofstream file("student.txt", ios::app);
    s.input();
    file.write((char*)&s, sizeof(s));
    file.close();
    cout << "Student Added Successfully!\n";
}

void displayStudents() {
    Student s;
    ifstream file("student.txt");
    while (file.read((char*)&s, sizeof(s))) {
        s.display();
        cout << "------------------\n";
    }
    file.close();
}

void searchStudent() {
    int roll;
    cout << "Enter Roll Number to Search: ";
    cin >> roll;

    Student s;
    ifstream file("student.txt");
    bool found = false;

    while (file.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            s.display();
            found = true;
            break;
        }
    }
    file.close();

    if (!found)
        cout << "Student Not Found!\n";
}

void deleteStudent() {
    int roll;
    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    Student s;
    ifstream file("student.txt");
    ofstream temp("temp.txt");

    while (file.read((char*)&s, sizeof(s))) {
        if (s.roll != roll)
            temp.write((char*)&s, sizeof(s));
    }

    file.close();
    temp.close();

    remove("student.txt");
    rename("temp.txt", "student.txt");

    cout << "Record Deleted Successfully!\n";
}

int main() {
    int choice;

    do {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}