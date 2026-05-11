#include <iostream>
#include <vector>
#include <fstream>
#include <limits>
using namespace std;

class Student {
public:
    int id;
    string name, course;
    int semester;
    float totalFees, feesPaid, fine;

    Student() {
        totalFees = 0;
        feesPaid = 0;
        fine = 0;
    }

    void addStudent() {
        cout << "Enter ID: ";
        cin >> id;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Course: ";
        cin >> course;
        cout << "Enter Semester: ";
        cin >> semester;
    }

    void generateFees() {
        totalFees = semester * 5000;
        cout << "Fees Generated: " << totalFees << endl;
    }

    void display() {
        cout << "\nID: " << id;
        cout << "\nName: " << name;
        cout << "\nCourse: " << course;
        cout << "\nSemester: " << semester;
        cout << "\nTotal Fees: " << totalFees;
        cout << "\nFees Paid: " << feesPaid;
        cout << "\nFine: " << fine;

        if (feesPaid >= totalFees)
            cout << "\nStatus: PAID";
        else if (feesPaid > 0)
            cout << "\nStatus: PROCESSING";
        else
            cout << "\nStatus: NOT PAID";

        cout << "\n----------------------\n";
    }

    void payFees() {
        float amount;
        cout << "Enter amount: ";
        cin >> amount;

        if (amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }

        feesPaid += amount;

        if (feesPaid > totalFees)
            feesPaid = totalFees;

        cout << "Payment Done!\n";
    }

    void calculateFine() {
        int days;
        cout << "Enter late days: ";
        cin >> days;
        fine = days * 10;
    }

    void receipt() {
        cout << "\n----- RECEIPT -----\n";
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Total Fees: " << totalFees << endl;
        cout << "Paid: " << feesPaid << endl;
        cout << "Fine: " << fine << endl;
        cout << "Remaining: " << (totalFees - feesPaid) << endl;

        if (feesPaid >= totalFees)
            cout << "Status: PAID\n";
        else if (feesPaid > 0)
            cout << "Status: PROCESSING\n";
        else
            cout << "Status: NOT PAID\n";
    }
};

// 🔍 Search by ID
int searchStudent(vector<Student> &v, int id) {
    for (int i = 0; i < v.size(); i++) {
        if (v[i].id == id)
            return i;
    }
    return -1;
}

// 💾 Save to file
void save(vector<Student> &v) {
    ofstream f("data.txt");
    for (auto s : v) {
        f << s.id << " " << s.name << " " << s.course << " "
          << s.semester << " " << s.totalFees << " "
          << s.feesPaid << " " << s.fine << endl;
    }
    f.close();
}

// 📂 Load from file
void load(vector<Student> &v) {
    ifstream f("data.txt");
    Student s;
    while (f >> s.id >> s.name >> s.course >> s.semester >> s.totalFees >> s.feesPaid >> s.fine) {
        v.push_back(s);
    }
    f.close();
}

// ❌ Delete Student
void deleteStudent(vector<Student> &v, int id) {
    int i = searchStudent(v, id);
    if (i != -1) {
        v.erase(v.begin() + i);
        cout << "Student Deleted!\n";
    } else {
        cout << "Student not found!\n";
    }
}

// ✏️ Update Student
void updateStudent(vector<Student> &v, int id) {
    int i = searchStudent(v, id);
    if (i != -1) {
        cout << "Enter new name: ";
        cin >> v[i].name;
        cout << "Updated Successfully!\n";
    } else {
        cout << "Student not found!\n";
    }
}

// 📊 Report
void report(vector<Student> &v) {
    float total = 0;
    for (auto s : v)
        total += s.feesPaid;

    cout << "Total Fee Collection: " << total << endl;
}

// 🔐 Login
void login() {
    string u, p;
    cout << "Username: ";
    cin >> u;
    cout << "Password: ";
    cin >> p;

    if (u != "admin" || p != "1234") {
        cout << "Wrong login!\n";
        exit(0);
    }
}

int main() {
    vector<Student> students;
    load(students);
    login();

    int ch;

    do {
        cout << "\n========== MENU ==========\n";
        cout << "1. Add Student\n";
        cout << "2. Generate Fees\n";
        cout << "3. View Student\n";
        cout << "4. Pay Fees\n";
        cout << "5. Calculate Fine\n";
        cout << "6. Generate Receipt\n";
        cout << "7. Delete Student\n";
        cout << "8. Update Student\n";
        cout << "9. Show All Students\n";
        cout << "10. Fee Report\n";
        cout << "11. Exit\n";

        cout << "Enter choice: ";
        cin >> ch;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        int id, i;

        switch (ch) {

        case 1: {
            Student s;
            s.addStudent();

            if (searchStudent(students, s.id) != -1) {
                cout << "ID already exists!\n";
                break;
            }

            students.push_back(s);
            cout << "Student Added Successfully!\n";
            break;
        }

        case 2:
            cout << "Enter ID: ";
            cin >> id;
            i = searchStudent(students, id);
            if (i != -1)
                students[i].generateFees();
            else
                cout << "Student not found!\n";
            break;

        case 3:
            cout << "Enter ID: ";
            cin >> id;
            i = searchStudent(students, id);
            if (i != -1)
                students[i].display();
            else
                cout << "Student not found!\n";
            break;

        case 4:
            cout << "Enter ID: ";
            cin >> id;
            i = searchStudent(students, id);
            if (i != -1)
                students[i].payFees();
            else
                cout << "Student not found!\n";
            break;

        case 5:
            cout << "Enter ID: ";
            cin >> id;
            i = searchStudent(students, id);
            if (i != -1)
                students[i].calculateFine();
            else
                cout << "Student not found!\n";
            break;

        case 6:
            cout << "Enter ID: ";
            cin >> id;
            i = searchStudent(students, id);
            if (i != -1)
                students[i].receipt();
            else
                cout << "Student not found!\n";
            break;

        case 7:
            cout << "Enter ID: ";
            cin >> id;
            deleteStudent(students, id);
            break;

        case 8:
            cout << "Enter ID: ";
            cin >> id;
            updateStudent(students, id);
            break;

        case 9:
            for (auto s : students)
                s.display();
            break;

        case 10:
            report(students);
            break;

        case 11:
            save(students);
            cout << "Data Saved. Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (ch != 11);

    return 0;
}