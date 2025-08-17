#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class Student {
    int rollNo;
    char name[50];
    int marks[5];  
    int total;
    float average;
    char grade;

public:
    void input();          
    void calculate();      
    void display();        
    int getRollNo() const; 
};
void Student::input() {
    cout << "Enter Roll Number: ";
    cin >> rollNo;
    cout << "Enter Name: ";
    cin.ignore();
    cin.getline(name, 50);

    total = 0;
    cout << "Enter marks in 5 subjects:\n";
    for (int i = 0; i < 5; i++) {
        cout << "Subject " << i + 1 << ": ";
        cin >> marks[i];
        total += marks[i];
    }

    calculate();
}

void Student::calculate() {
    average = total / 5.0;

    if (average >= 90) grade = 'A';
    else if (average >= 75) grade = 'B';
    else if (average >= 50) grade = 'C';
    else grade = 'F';
}

void Student::display() {
    cout << "Roll No: " << rollNo << "\nName: " << name;
    cout << "\nMarks: ";
    for (int i = 0; i < 5; i++) cout << marks[i] << " ";
    cout << "\nTotal: " << total << "  Average: " << average;
    cout << "  Grade: " << grade << endl;
}

int Student::getRollNo() const {
    return rollNo;
}

void addStudent() {
    Student s;
    ofstream out("students.dat", ios::binary | ios::app);
    s.input();
    out.write((char*)&s, sizeof(s));
    out.close();
}


void displayAll() {
    Student s;
    ifstream in("students.dat", ios::binary);
    while (in.read((char*)&s, sizeof(s))) {
        s.display();
        cout << "-------------------------\n";
    }
    in.close();
}

void searchStudent(int r) {
    Student s;
    ifstream in("students.dat", ios::binary);
    bool found = false;
    while (in.read((char*)&s, sizeof(s))) {
        if (s.getRollNo() == r) {
            s.display();
            found = true;
            break;
        }
    }
    in.close();
    if (!found) cout << "Record not found!\n";
}
int main() {
    int choice;
    do {
        cout << "\n===== Student Report Card System =====\n";
        cout << "1. Add Student Record\n";
        cout << "2. Display All Records\n";
        cout << "3. Search Student by Roll Number\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: {
                int r;
                cout << "Enter roll no: ";
                cin >> r;
                searchStudent(r);
                break;
            }
            case 4: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 4);

    return 0;
}