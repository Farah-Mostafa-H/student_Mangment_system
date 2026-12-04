#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    string name;
    string courses[10];
    int courseCount;

public:
    Student() {
        name = "";
        courseCount = 0;
    }

    void setName(string n) { 
        name = n; 
    }
    string getName() {
        return name;
    }

    bool addCourse(string course) {
        if (courseCount >= 10) return false;
        for (int i = 0; i < courseCount; i++) {
            if (courses[i] == course) return false;
        }
        courses[courseCount] = course;
        courseCount++;
        return true;
    }

    bool removeCourse(string course) {
        for (int i = 0; i < courseCount; i++) {
            if (courses[i] == course) {
                for (int j = i; j < courseCount - 1; j++) {
                    courses[j] = courses[j + 1];
                }
                courseCount--;
                return true;
            }
        }
        return false;
    }

    void display() {
        cout << "Student: " << name << endl;
        cout << "  Courses:";
        if (courseCount == 0) {
            cout << " none";
        }
        for (int i = 0; i < courseCount; i++) {
            cout << " " << courses[i];
        }
        cout << endl;
    }
};

int findStudent(Student students[], int count, string name) {
    for (int i = 0; i < count; i++) {
        if (students[i].getName() == name) return i;
    }
    return -1;
}

int main() {
    Student students[50];
    int studentCount = 0;
    int choice = 0;

    cout << "=== Student Management System ===" << endl;
	while (true) {
        cout << "1. Add Student" << endl;
        cout << "2. Delete Student" << endl;
        cout << "3. Add Course to Student" << endl;
        cout << "4. Delete Course from Student" << endl;
        cout << "5. Display All Students" << endl;
        cout << "6. Exit" << endl;
        cout << "Choose an option: ";
        if (!(cin >> choice)) {
            cout << "Invalid input. Please type numbers only. Goodbye!" << endl;
            return 0;
        }

        if (choice == 1) {
            string name;
            cout << "Enter student name: ";
            cin >> name;
            if (studentCount >= 50) {
                cout << "Student list is full." << endl;
            }
            else if (findStudent(students, studentCount, name) != -1) {
                cout << "Student already exists." << endl;
            }
            else {
                students[studentCount].setName(name);
                studentCount++;
                cout << "Student \"" << name << "\" added." << endl;
            }
        }
        else if (choice == 2) {
            string name;
            cout << "Enter student name: ";
            cin >> name;
            int index = findStudent(students, studentCount, name);
            if (index == -1) {
                cout << "Student not found." << endl;
            }
            else {
                for (int i = index; i < studentCount - 1; i++) {
                    students[i] = students[i + 1];
                }
                studentCount--;
                students[studentCount] = Student();
                cout << "Student \"" << name << "\" deleted." << endl;
            }
        }
        else if (choice == 3) {
            string name, course;
            cout << "Enter student name: ";
            cin >> name;
            int index = findStudent(students, studentCount, name);
            if (index == -1) {
                cout << "Student not found." << endl;
            }
            else {
                cout << "Enter course name: ";
                cin >> course;
                if (students[index].addCourse(course)) {
                    cout << "Course \"" << course << "\" added to " << name << "." << endl;
                }
                else {
                    cout << "Could not add course (already added, or max 10 courses)." << endl;
                }
            }
        }
        else if (choice == 4) {
            string name, course;
            cout << "Enter student name: ";
            cin >> name;
            int index = findStudent(students, studentCount, name);
            if (index == -1) {
                cout << "Student not found." << endl;
            }
            else {
                cout << "Enter course name: ";
                cin >> course;
                if (students[index].removeCourse(course)) {
                    cout << "Course \"" << course << "\" removed from " << name << "." << endl;
                }
                else {
                    cout << "Course not found." << endl;
                }
            }
        }
        else if (choice == 5) {
            if (studentCount == 0) {
                cout << "No students yet." << endl;
            }
            for (int i = 0; i < studentCount; i++) {
                students[i].display();
            }
        }
        else if (choice == 6) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid option." << endl;
        }
    }
    return 0;
}