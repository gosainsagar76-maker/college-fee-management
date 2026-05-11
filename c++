#include <iostream>
using namespace std;

class Student {
public:
    int id;
    string name, course, semester, phone, address, email;
    float fees = 0;
    float fine = 0;

    // Add Student
    void addStudent() {
        cout << "\nEnter ID: ";
        cin >> id;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Course: ";
        cin >> course;
        cout << "Enter Semester: ";
        cin >> semester;
        cout << "Enter Phone: ";
        cin >> phone;
        cout << "Enter Address: ";
        cin >> address;
        cout << "Enter Email: ";
        cin >> email;
    }

    // View Student
    void viewStudent() {
        cout << "\n--- Student Details ---\n";
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Course: " << course << endl;
        cout << "Semester: " << semester << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
        cout << "Email: " << email << endl;
        cout << "Fees Paid: " << fees << endl;
        cout << "Fine: " << fine << endl;
    }

    // Pay Fees
    void payFees() {
        float amount;
        cout << "\nEnter fee amount: ";
        cin >> amount;
        fees += amount;
        cout << "Fees Paid Successfully!\n";
    }

    // Check Fine
    void checkFine() {
        int lateDays;
        cout << "\nEnter late days: ";
        cin >> lateDays;

        fine = lateDays * 10; // Rs 10 per day
        cout << "Fine is: " << fine << endl;
    }

    // Generate Receipt
    void generateReceipt() {
        cout << "\n--- Receipt ---\n";
        cout << "Student ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Fees Paid: " << fees << endl;
        cout << "Fine: " << fine << endl;
        cout << "Total Amount: " << (fees + fine) << endl;
    }
};

int main() {
    Student s;
    int choice;

    do {
        cout << "\n===== College Fee Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. View Student\n";
        cout << "3. Pay Fees\n";
        cout << "4. Check Fine\n";
        cout << "5. Generate Receipt\n";
        cout << "6. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                s.addStudent();
                break;
            case 2:
                s.viewStudent();
                break;
            case 3:
                s.payFees();
                break;
            case 4:
                s.checkFine();
                break;
            case 5:
                s.generateReceipt();
                break;
            case 6:
                cout << "Exiting...";
                break;
            default:
                cout << "Invalid choice!";
        }

    } while(choice != 6);

    return 0;
}