/*
 * ============================================================
 *   STUDENT MANAGEMENT SYSTEM
 *   Console-based C++ Application with File Handling
 *   Developed for: SKCET | Course: CSE
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <cstring>

using namespace std;

// ─────────────────────────────────────────────
//  DATA STRUCTURE
// ─────────────────────────────────────────────

struct Student {
    int    id;
    char   name[60];
    char   dept[40];
    int    year;
    float  cgpa;
    char   phone[15];
    char   email[60];
};

// ─────────────────────────────────────────────
//  FILE PATH
// ─────────────────────────────────────────────

const string FILE_NAME = "students.dat";

// ─────────────────────────────────────────────
//  UTILITY FUNCTIONS
// ─────────────────────────────────────────────

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void drawLine(char ch = '-', int len = 65) {
    cout << "  ";
    for (int i = 0; i < len; i++) cout << ch;
    cout << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    drawLine('=');
    cout << "  " << setw(45) << left << "  STUDENT MANAGEMENT SYSTEM" << "\n";
    cout << "  " << title << "\n";
    drawLine('=');
    cout << "\n";
}

bool idExists(int id) {
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) return false;
    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) { fin.close(); return true; }
    }
    fin.close();
    return false;
}

// ─────────────────────────────────────────────
//  1. ADD STUDENT
// ─────────────────────────────────────────────

void addStudent() {
    printHeader("[ ADD NEW STUDENT ]");
    Student s;

    cout << "  Enter Student ID     : ";
    cin >> s.id;

    if (idExists(s.id)) {
        cout << "\n  [ERROR] Student with ID " << s.id << " already exists!\n";
        pauseScreen();
        return;
    }

    cin.ignore();
    cout << "  Enter Full Name      : ";
    cin.getline(s.name, 60);

    cout << "  Enter Department     : ";
    cin.getline(s.dept, 40);

    cout << "  Enter Year (1-4)     : ";
    cin >> s.year;

    cout << "  Enter CGPA (0-10)    : ";
    cin >> s.cgpa;

    cin.ignore();
    cout << "  Enter Phone Number   : ";
    cin.getline(s.phone, 15);

    cout << "  Enter Email Address  : ";
    cin.getline(s.email, 60);

    ofstream fout(FILE_NAME, ios::binary | ios::app);
    if (!fout) {
        cout << "\n  [ERROR] Cannot open file for writing.\n";
        pauseScreen();
        return;
    }

    fout.write(reinterpret_cast<char*>(&s), sizeof(Student));
    fout.close();

    cout << "\n";
    drawLine();
    cout << "  [SUCCESS] Student record added successfully!\n";
    drawLine();
    pauseScreen();
}

// ─────────────────────────────────────────────
//  2. DISPLAY ALL STUDENTS
// ─────────────────────────────────────────────

void printTableRow(const Student& s) {
    cout << "  | "
         << setw(5)  << left << s.id         << " | "
         << setw(20) << left << s.name        << " | "
         << setw(10) << left << s.dept        << " | "
         << setw(4)  << left << s.year        << " | "
         << setw(5)  << left << fixed << setprecision(2) << s.cgpa << " |\n";
}

void displayAllStudents() {
    printHeader("[ ALL STUDENT RECORDS ]");

    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) {
        cout << "  No records found. File does not exist.\n";
        pauseScreen();
        return;
    }

    Student s;
    bool found = false;

    drawLine('-');
    cout << "  | "
         << setw(5)  << left << "ID"    << " | "
         << setw(20) << left << "Name"  << " | "
         << setw(10) << left << "Dept"  << " | "
         << setw(4)  << left << "Year"  << " | "
         << setw(5)  << left << "CGPA"  << " |\n";
    drawLine('-');

    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        printTableRow(s);
        found = true;
    }
    fin.close();

    drawLine('-');
    if (!found) cout << "  No student records to display.\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  3. SEARCH STUDENT
// ─────────────────────────────────────────────

void searchStudent() {
    printHeader("[ SEARCH STUDENT ]");

    int id;
    cout << "  Enter Student ID to search: ";
    cin >> id;

    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) {
        cout << "\n  [ERROR] No records found.\n";
        pauseScreen();
        return;
    }

    Student s;
    bool found = false;

    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) {
            found = true;
            cout << "\n";
            drawLine();
            cout << "  Student ID    : " << s.id     << "\n";
            cout << "  Name          : " << s.name   << "\n";
            cout << "  Department    : " << s.dept   << "\n";
            cout << "  Year          : " << s.year   << "\n";
            cout << "  CGPA          : " << fixed << setprecision(2) << s.cgpa << "\n";
            cout << "  Phone         : " << s.phone  << "\n";
            cout << "  Email         : " << s.email  << "\n";
            drawLine();
            break;
        }
    }
    fin.close();

    if (!found) cout << "\n  [NOT FOUND] No student with ID " << id << ".\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  4. UPDATE STUDENT
// ─────────────────────────────────────────────

void updateStudent() {
    printHeader("[ UPDATE STUDENT RECORD ]");

    int id;
    cout << "  Enter Student ID to update: ";
    cin >> id;

    fstream file(FILE_NAME, ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "\n  [ERROR] No records found.\n";
        pauseScreen();
        return;
    }

    Student s;
    bool found = false;

    while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) {
            found = true;
            cout << "\n  Current Record:\n";
            drawLine();
            cout << "  Name : " << s.name << "  |  Dept: " << s.dept
                 << "  |  Year: " << s.year << "  |  CGPA: " << s.cgpa << "\n";
            drawLine();

            cout << "\n  Enter new details:\n\n";
            cin.ignore();

            cout << "  New Name         : ";
            cin.getline(s.name, 60);

            cout << "  New Department   : ";
            cin.getline(s.dept, 40);

            cout << "  New Year (1-4)   : ";
            cin >> s.year;

            cout << "  New CGPA (0-10)  : ";
            cin >> s.cgpa;

            cin.ignore();
            cout << "  New Phone        : ";
            cin.getline(s.phone, 15);

            cout << "  New Email        : ";
            cin.getline(s.email, 60);

            // Seek back to overwrite the current record
            file.seekp(-static_cast<int>(sizeof(Student)), ios::cur);
            file.write(reinterpret_cast<char*>(&s), sizeof(Student));

            cout << "\n  [SUCCESS] Record updated successfully!\n";
            break;
        }
    }
    file.close();

    if (!found) cout << "\n  [NOT FOUND] No student with ID " << id << ".\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  5. DELETE STUDENT
// ─────────────────────────────────────────────

void deleteStudent() {
    printHeader("[ DELETE STUDENT RECORD ]");

    int id;
    cout << "  Enter Student ID to delete: ";
    cin >> id;

    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) {
        cout << "\n  [ERROR] No records found.\n";
        pauseScreen();
        return;
    }

    vector<Student> records;
    Student s;
    bool found = false;

    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) {
            found = true;
            cout << "\n  Deleting: " << s.name << " (ID: " << s.id << ")\n";
        } else {
            records.push_back(s);
        }
    }
    fin.close();

    if (!found) {
        cout << "\n  [NOT FOUND] No student with ID " << id << ".\n";
        pauseScreen();
        return;
    }

    char confirm;
    cout << "  Confirm deletion? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        ofstream fout(FILE_NAME, ios::binary | ios::trunc);
        for (auto& rec : records)
            fout.write(reinterpret_cast<char*>(&rec), sizeof(Student));
        fout.close();
        cout << "\n  [SUCCESS] Record deleted successfully!\n";
    } else {
        cout << "\n  Deletion cancelled.\n";
    }
    pauseScreen();
}

// ─────────────────────────────────────────────
//  6. DISPLAY TOP PERFORMERS
// ─────────────────────────────────────────────

void topPerformers() {
    printHeader("[ TOP PERFORMERS (CGPA >= 8.5) ]");

    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) {
        cout << "  No records found.\n";
        pauseScreen();
        return;
    }

    Student s;
    vector<Student> top;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.cgpa >= 8.5f) top.push_back(s);
    }
    fin.close();

    sort(top.begin(), top.end(), [](const Student& a, const Student& b) {
        return a.cgpa > b.cgpa;
    });

    drawLine('-');
    cout << "  | "
         << setw(5)  << left << "ID"   << " | "
         << setw(20) << left << "Name" << " | "
         << setw(10) << left << "Dept" << " | "
         << setw(4)  << left << "Year" << " | "
         << setw(5)  << left << "CGPA" << " |\n";
    drawLine('-');

    if (top.empty()) {
        cout << "  No students with CGPA >= 8.5 found.\n";
    } else {
        for (auto& st : top) printTableRow(st);
    }
    drawLine('-');
    pauseScreen();
}

// ─────────────────────────────────────────────
//  7. STATISTICS
// ─────────────────────────────────────────────

void showStatistics() {
    printHeader("[ STATISTICS ]");

    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) {
        cout << "  No records found.\n";
        pauseScreen();
        return;
    }

    Student s;
    int count = 0;
    float total = 0, maxCgpa = 0, minCgpa = 10;
    string topStudent, bottomStudent;

    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        count++;
        total += s.cgpa;
        if (s.cgpa > maxCgpa) { maxCgpa = s.cgpa; topStudent = s.name; }
        if (s.cgpa < minCgpa) { minCgpa = s.cgpa; bottomStudent = s.name; }
    }
    fin.close();

    if (count == 0) { cout << "  No records.\n"; pauseScreen(); return; }

    drawLine();
    cout << "  Total Students     : " << count                                << "\n";
    cout << "  Average CGPA       : " << fixed << setprecision(2) << total/count << "\n";
    cout << "  Highest CGPA       : " << maxCgpa << "  (" << topStudent    << ")\n";
    cout << "  Lowest CGPA        : " << minCgpa << "  (" << bottomStudent << ")\n";
    drawLine();
    pauseScreen();
}

// ─────────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────────

void showMenu() {
    printHeader("[ MAIN MENU ]");
    cout << "  1.  Add Student\n";
    cout << "  2.  Display All Students\n";
    cout << "  3.  Search Student by ID\n";
    cout << "  4.  Update Student Record\n";
    cout << "  5.  Delete Student Record\n";
    cout << "  6.  Top Performers (CGPA >= 8.5)\n";
    cout << "  7.  Statistics\n";
    cout << "  0.  Exit\n\n";
    drawLine();
    cout << "  Enter your choice: ";
}

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────

int main() {
    int choice;
    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: addStudent();        break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent();     break;
            case 4: updateStudent();     break;
            case 5: deleteStudent();     break;
            case 6: topPerformers();     break;
            case 7: showStatistics();    break;
            case 0:
                clearScreen();
                cout << "\n  Goodbye! Data saved to '" << FILE_NAME << "'\n\n";
                break;
            default:
                cout << "\n  [INVALID] Please enter a valid option.\n";
                pauseScreen();
        }
    } while (choice != 0);

    return 0;
}
