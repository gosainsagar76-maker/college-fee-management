#include <iostream>
#include <vector>
#include <fstream>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

class Student {
public:
    int id;
    string name, course;
    int semester;
    float totalFees, feesPaid, fine;

    Student() {
        id = 0;
        semester = 0;
        totalFees = 0;
        feesPaid = 0;
        fine = 0;
    }

    void addStudent() {
        cout << "Enter ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Course: ";
        getline(cin, course);

        cout << "Enter Semester: ";
        cin >> semester;

        totalFees = semester * 5000;
        feesPaid = 0;
        fine = 0;
    }

    void generateFees() {
        totalFees = semester * 5000;
        cout << "Fees Generated: " << totalFees << endl;
    }

    void calculateFine() {
        time_t now = time(0);
        tm *current = localtime(&now);

        int currentDay = current->tm_mday;
        int currentMonth = current->tm_mon + 1;

        int dueDay, dueMonth;
        int lateDays = 0;
        int finePerDay = 10;

        if (semester == 1 || semester == 3 || semester == 5) {
            dueDay = 1;
            dueMonth = 6;
        } else if (semester == 2 || semester == 4 || semester == 6) {
            dueDay = 15;
            dueMonth = 12;
        } else {
            fine = 0;
            return;
        }

        if (feesPaid >= totalFees) {
            fine = 0;
            return;
        }

        if (currentMonth > dueMonth) {
            lateDays = (currentMonth - dueMonth) * 30 + (currentDay - dueDay);
        } else if (currentMonth == dueMonth && currentDay > dueDay) {
            lateDays = currentDay - dueDay;
        } else {
            lateDays = 0;
        }

        fine = lateDays * finePerDay;
    }

    void displayRow() {
        calculateFine();

        float remaining = totalFees + fine - feesPaid;

        cout << left
             << setw(12) << id
             << setw(18) << name
             << setw(18) << course
             << setw(12) << semester
             << setw(15) << totalFees
             << setw(15) << feesPaid
             << setw(10) << fine
             << setw(15) << remaining;

        if (feesPaid >= totalFees + fine)
            cout << setw(15) << "PAID";
        else if (feesPaid > 0)
            cout << setw(15) << "PROCESSING";
        else
            cout << setw(15) << "NOT PAID";

        cout << endl;
    }

    void displayDetails() {
        calculateFine();

        cout << "\nID: " << id;
        cout << "\nName: " << name;
        cout << "\nCourse: " << course;
        cout << "\nSemester: " << semester;
        cout << "\nTotal Fees: " << totalFees;
        cout << "\nFees Paid: " << feesPaid;
        cout << "\nFine: " << fine;
        cout << "\nRemaining: " << (totalFees + fine - feesPaid);

        if (feesPaid >= totalFees + fine)
            cout << "\nStatus: PAID";
        else if (feesPaid > 0)
            cout << "\nStatus: PROCESSING";
        else
            cout << "\nStatus: NOT PAID";

        cout << "\n----------------------\n";
    }

    void payFees() {
        calculateFine();

        float amount;
        cout << "Enter amount: ";
        cin >> amount;

        if (amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }

        feesPaid += amount;

        if (feesPaid > totalFees + fine)
            feesPaid = totalFees + fine;

        cout << "Payment Done!\n";
    }

    void receipt() {
        calculateFine();

        cout << "\n----- RECEIPT -----\n";
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Course: " << course << endl;
        cout << "Semester: " << semester << endl;
        cout << "Total Fees: " << totalFees << endl;
        cout << "Fine: " << fine << endl;
        cout << "Paid: " << feesPaid << endl;
        cout << "Remaining: " << (totalFees + fine - feesPaid) << endl;
        cout << "-------------------\n";
    }
};

vector<string> usernames;
vector<string> passwords;

void loadLogin() {
    ifstream f("login.txt");
    string u, p;

    if (!f) {
        usernames.push_back("sagar");
        passwords.push_back("1234");

        usernames.push_back("SAGAR");
        passwords.push_back("9258");

        usernames.push_back("ARYAN");
        passwords.push_back("1234");

        usernames.push_back("aryan");
        passwords.push_back("7310");
        return;
    }

    while (f >> u >> p) {
        usernames.push_back(u);
        passwords.push_back(p);
    }

    f.close();
}

void saveLogin() {
    ofstream f("login.txt");

    for (int i = 0; i < usernames.size(); i++) {
        f << usernames[i] << " " << passwords[i] << endl;
    }

    f.close();
}

void savePasswordHistory(string oldUser, string oldPass, string newUser, string newPass) {
    ofstream f("password_history.txt", ios::app);

    f << "Old Username: " << oldUser << endl;
    f << "Old Password: " << oldPass << endl;
    f << "New Username: " << newUser << endl;
    f << "New Password: " << newPass << endl;
    f << "------------------------" << endl;

    f.close();
}

void showPasswordHistory() {
    ifstream f("password_history.txt");
    string line;
    int count = 0;

    if (!f) {
        cout << "\nNo password change history found!\n";
        return;
    }

    cout << "\n----- PASSWORD CHANGE HISTORY -----\n";

    while (getline(f, line)) {
        cout << line << endl;

        if (line == "------------------------") {
            count++;
        }
    }

    cout << "\nTotal Password Changes: " << count << endl;
    cout << "-----------------------------------\n";

    f.close();
}

void login() {
    string u, p;

    cout << "Username: ";
    cin >> u;

    cout << "Password: ";
    cin >> p;

    for (int i = 0; i < usernames.size(); i++) {
        if (u == usernames[i] && p == passwords[i]) {
            cout << "Login Successful!\n";
            return;
        }
    }

    cout << "Wrong login!\n";
    exit(0);
}

void changeLogin() {
    int i;

    cout << "\nAvailable Users:\n";
    for (int j = 0; j < usernames.size(); j++) {
        cout << j << ". " << usernames[j] << endl;
    }

    cout << "Select user index: ";
    cin >> i;

    if (i >= 0 && i < usernames.size()) {
        string oldUser = usernames[i];
        string oldPass = passwords[i];

        cout << "New Username: ";
        cin >> usernames[i];

        cout << "New Password: ";
        cin >> passwords[i];

        saveLogin();
        savePasswordHistory(oldUser, oldPass, usernames[i], passwords[i]);

        cout << "Username and Password Updated!\n";
    } else {
        cout << "Invalid index!\n";
    }
}

int searchStudent(vector<Student> &v, int id) {
    for (int i = 0; i < v.size(); i++) {
        if (v[i].id == id)
            return i;
    }

    return -1;
}

void save(vector<Student> &v) {
    ofstream f("data.txt");

    for (int i = 0; i < v.size(); i++) {
        v[i].calculateFine();

        f << v[i].id << endl;
        f << v[i].name << endl;
        f << v[i].course << endl;
        f << v[i].semester << endl;
        f << v[i].totalFees << endl;
        f << v[i].feesPaid << endl;
        f << v[i].fine << endl;
    }

    f.close();
}

void load(vector<Student> &v) {
    ifstream f("data.txt");

    if (!f)
        return;

    Student s;

    while (f >> s.id) {
        f.ignore(numeric_limits<streamsize>::max(), '\n');

        getline(f, s.name);
        getline(f, s.course);

        f >> s.semester;
        f >> s.totalFees;
        f >> s.feesPaid;
        f >> s.fine;

        if (s.id != 0) {
            v.push_back(s);
        }
    }

    f.close();
}

void deleteStudent(vector<Student> &v, int id) {
    int i = searchStudent(v, id);

    if (i != -1) {
        v.erase(v.begin() + i);
        save(v);
        cout << "Student Record Deleted!\n";
    } else {
        cout << "Student not found!\n";
    }
}

void updateStudent(vector<Student> &v, int id) {
    int i = searchStudent(v, id);

    if (i != -1) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter new name: ";
        getline(cin, v[i].name);

        cout << "Enter new course: ";
        getline(cin, v[i].course);

        cout << "Enter new semester: ";
        cin >> v[i].semester;

        v[i].totalFees = v[i].semester * 5000;
        v[i].calculateFine();

        save(v);
        cout << "Student Details Updated!\n";
    } else {
        cout << "Student not found!\n";
    }
}

void report(vector<Student> &v) {
    float totalCollection = 0;
    float totalFine = 0;
    float totalPending = 0;

    for (int i = 0; i < v.size(); i++) {
        v[i].calculateFine();

        totalCollection += v[i].feesPaid;
        totalFine += v[i].fine;
        totalPending += (v[i].totalFees + v[i].fine - v[i].feesPaid);
    }

    cout << "\n----- FEE REPORT -----\n";
    cout << "Total Students: " << v.size() << endl;
    cout << "Total Collection: " << totalCollection << endl;
    cout << "Total Fine: " << totalFine << endl;
    cout << "Total Pending Amount: " << totalPending << endl;
    cout << "----------------------\n";
}

void tableHeader() {
    cout << "\n";
    cout << left
         << setw(12) << "ID"
         << setw(18) << "NAME"
         << setw(18) << "COURSE"
         << setw(12) << "SEMESTER"
         << setw(15) << "TOTAL FEES"
         << setw(15) << "FEES PAID"
         << setw(10) << "FINE"
         << setw(15) << "REMAINING"
         << setw(15) << "STATUS"
         << endl;

    cout << "--------------------------------------------------------------------------------------------------------------------------------\n";
}

int main() {
    vector<Student> students;

    load(students);
    loadLogin();
    login();

    int ch;

    do {
        cout << "\n========== COLLEGE FEE MANAGEMENT SYSTEM ==========\n";
        cout << "1.  Add Student\n";
        cout << "2.  Generate Fees\n";
        cout << "3.  View Student Details\n";
        cout << "4.  Pay Fees\n";
        cout << "5.  Generate Receipt\n";
        cout << "6.  Delete Student Record\n";
        cout << "7.  Update Student Details\n";
        cout << "8.  Show All Students\n";
        cout << "9.  Generate Fee Report\n";
        cout << "10. Change Username & Password\n";
        cout << "11. Show Password Change History\n";
        cout << "12. Exit\n";
        cout << "==================================================\n";
        cout << "Enter your choice: ";

        cin >> ch;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter number only.\n";
            continue;
        }

        int id, i;

        switch (ch) {
        case 1: {
            Student s;
            s.addStudent();

            if (searchStudent(students, s.id) != -1) {
                cout << "This ID already exists!\n";
            } else {
                students.push_back(s);
                save(students);
                cout << "Student Added Successfully!\n";
            }
            break;
        }

        case 2:
            cout << "Enter ID: ";
            cin >> id;

            i = searchStudent(students, id);

            if (i != -1) {
                students[i].generateFees();
                students[i].calculateFine();
                save(students);
            } else {
                cout << "Student not found!\n";
            }
            break;

        case 3:
            cout << "Enter ID: ";
            cin >> id;

            i = searchStudent(students, id);

            if (i != -1) {
                students[i].displayDetails();
                save(students);
            } else {
                cout << "Student not found!\n";
            }
            break;

        case 4:
            cout << "Enter ID: ";
            cin >> id;

            i = searchStudent(students, id);

            if (i != -1) {
                students[i].payFees();
                save(students);
            } else {
                cout << "Student not found!\n";
            }
            break;

        case 5:
            cout << "Enter ID: ";
            cin >> id;

            i = searchStudent(students, id);

            if (i != -1) {
                students[i].receipt();
                save(students);
            } else {
                cout << "Student not found!\n";
            }
            break;

        case 6:
            cout << "Enter ID: ";
            cin >> id;
            deleteStudent(students, id);
            break;

        case 7:
            cout << "Enter ID: ";
            cin >> id;
            updateStudent(students, id);
            break;

        case 8:
            if (students.empty()) {
                cout << "No student records available!\n";
            } else {
                tableHeader();

                for (int i = 0; i < students.size(); i++) {
                    students[i].displayRow();
                }

                save(students);
            }
            break;

        case 9:
            report(students);
            save(students);
            break;

        case 10:
            changeLogin();
            break;

        case 11:
            showPasswordHistory();
            break;

        case 12:
            save(students);
            cout << "Data Saved Successfully. Exit...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (ch != 12);

    return 0;
}