🎓 Student Management System (C++)
📌 Overview
A robust, console-based Student Management System developed in C++ to streamline
academic record-keeping, grade evaluation, and performance analytics. Designed with clean
modular functions, strict input validation, and automatic file persistence, this project
demonstrates core computer science principles including data structures, memory-safe dynamic
containers, and file I/O operations.
✨ Key Features
● Student Record Management: Add new student profiles with automatic duplicate ID
detection and strict grade boundary validation (0.0 – 100.0).
● Persistent File Storage: Automatically serializes and loads student records from a local
database file (students_data.txt) using C++ file streams (<fstream>), ensuring zero data
loss across sessions.
● Fault-Tolerant Input Handling: Protects against runtime stream crashes (cin fail states)
when non-numeric inputs are entered.
● Formatted Tabular Reporting: Displays structured, aligned academic records with
automated grade classification (Excellent, Very Good, Good, Pass, Fail).
● Search & Academic Analytics:
○ Instant student lookup by unique ID.
○ Automated class average calculation.
○ Top-performing student identification.
🛠️ Technical Concepts Applied
● Data Structures & STL: struct modeling and dynamic storage via std::vector.
● File I/O & Persistence: Structured read/write operations using std::ifstream and
std::ofstream.
● Defensive Programming: Stream state recovery (cin.clear(), cin.ignore()) and input
sanitization.
● Formatted Output: Precision control and column alignment using <iomanip>.
🚀 How to Compile & Run
1. Clone the Repository
git clone https://github.com/tsayd414-debug/Student-Management-System-CPP.git
cd Student-Management-System-CPP 2. Compile with G++
g++ -std=c++17 main.cpp -o student_system
3. Run the Executable
● Linux / macOS:
./student_system
● Windows:
student_system.exe
👨‍💻 Author
TAHA SHAMSAN ALI SALEH AL-SAIDI Undergraduate Computer Science & Software
Development Enthusiast GitHub: @tsayd414-debug
