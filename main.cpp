#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>

using namespace std;

struct Student {
    int id;
    string name;
    double grade;
};

const string DATA_FILE = "students_data.txt";

string getEvaluation(double grade) {
    if (grade >= 90.0) return "Excellent";
    if (grade >= 80.0) return "Very Good";
    if (grade >= 70.0) return "Good";
    if (grade >= 60.0) return "Pass";
    return "Fail";
}

int findStudentIndex(const vector<Student>& students, int id) {
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        cout << "Invalid input! Please enter a valid integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readGrade(const string& prompt) {
    double grade;
    while (true) {
        cout << prompt;
        if (cin >> grade && grade >= 0.0 && grade <= 100.0) {
            return grade;
        }
        cout << "Invalid grade! Please enter a number between 0 and 100.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void saveToFile(const vector<Student>& students) {
    ofstream out(DATA_FILE);
    if (!out) {
        cout << "Warning: Could not save data to file.\n";
        return;
    }
    out << students.size() << "\n";
    for (const auto& s : students) {
        out << s.id << "\n" << s.name << "\n" << s.grade << "\n";
    }
}

void loadFromFile(vector<Student>& students) {
    ifstream in(DATA_FILE);
    if (!in) return; // File may not exist on first run

    size_t n = 0;
    if (!(in >> n)) return;
    in.ignore(numeric_limits<streamsize>::max(), '\n');

    students.clear();
    for (size_t i = 0; i < n; ++i) {
        Student s;
        if (!(in >> s.id)) break;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        if (!getline(in, s.name)) break;
        if (!(in >> s.grade)) break;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        students.push_back(s);
    }
}

void addStudent(vector<Student>& students) {
    int id = readInt("\nEnter student ID: ");
    if (findStudentIndex(students, id) != -1) {
        cout << "This ID already exists!\n";
        return;
    }

    Student s;
    s.id = id;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter student name: ";
    getline(cin, s.name);

    s.grade = readGrade("Enter grade (0-100): ");
    students.push_back(s);
    saveToFile(students);

    cout << "Student added and saved successfully!\n";
    cout << "Evaluation: " << getEvaluation(s.grade) << "\n";
}

void displayStudents(const vector<Student>& students) {
    if (students.empty()) {
        cout << "\nNo students available.\n";
        return;
    }

    cout << "\n==================== STUDENT RECORDS ====================\n";
    cout << left << setw(10) << "ID"
         << setw(25) << "Name"
         << setw(10) << "Grade"
         << setw(15) << "Evaluation" << "\n";
    cout << "---------------------------------------------------------\n";

    for (const auto& s : students) {
        cout << left << setw(10) << s.id
             << setw(25) << s.name
             << setw(10) << fixed << setprecision(2) << s.grade
             << setw(15) << getEvaluation(s.grade) << "\n";
    }
}

void calculateAverage(const vector<Student>& students) {
    if (students.empty()) {
        cout << "\nNo grades available.\n";
        return;
    }

    double sum = 0.0;
    for (const auto& s : students) {
        sum += s.grade;
    }

    cout << "\nAverage grade = " << fixed << setprecision(2)
         << (sum / students.size()) << "\n";
}

void searchStudent(const vector<Student>& students) {
    if (students.empty()) {
        cout << "\nNo students available to search.\n";
        return;
    }

    int id = readInt("\nEnter student ID to search: ");
    int idx = findStudentIndex(students, id);

    if (idx == -1) {
        cout << "Student not found!\n";
    } else {
        const Student& s = students[idx];
        cout << "\nStudent found!\n";
        cout << "ID: " << s.id << "\n";
        cout << "Name: " << s.name << "\n";
        cout << "Grade: " << fixed << setprecision(2) << s.grade << "\n";
        cout << "Evaluation: " << getEvaluation(s.grade) << "\n";
    }
}

void findTopStudent(const vector<Student>& students) {
    if (students.empty()) {
        cout << "\nNo students available.\n";
        return;
    }

    size_t topIdx = 0;
    for (size_t i = 1; i < students.size(); ++i) {
        if (students[i].grade > students[topIdx].grade) {
            topIdx = i;
        }
    }

    const Student& top = students[topIdx];
    cout << "\n==================== TOP STUDENT ====================\n";
    cout << "ID: " << top.id << "\n";
    cout << "Name: " << top.name << "\n";
    cout << "Grade: " << fixed << setprecision(2) << top.grade << "\n";
    cout << "Evaluation: " << getEvaluation(top.grade) << "\n";
}

int main() {
    vector<Student> students;
    loadFromFile(students);

    int choice;
    do {
        cout << "\n====================================\n";
        cout << "       STUDENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add a new student\n";
        cout << "2. Display all students\n";
        cout << "3. Calculate average grades\n";
        cout << "4. Search for a student by ID\n";
        cout << "5. Find the highest grade\n";
        cout << "6. Exit\n";
        cout << "====================================\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addStudent(students); break;
            case 2: displayStudents(students); break;
            case 3: calculateAverage(students); break;
            case 4: searchStudent(students); break;
            case 5: findTopStudent(students); break;
            case 6:
                saveToFile(students);
                cout << "\nData saved. Thank you for using our system!\n";
                break;
            default:
                cout << "\nInvalid choice! Try again.\n";
        }
    } while (choice != 6);

    return 0;
}
