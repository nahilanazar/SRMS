#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>

struct Student
{
    int roll;
    std::string firstName;
    std::string lastName;
    std::string classOrSemester;
    float attendance;
    std::vector<int> marks;
};

const std::string DATA_FILE = "students.txt";
const int SUBJECT_COUNT = 5;

// Utility
void clearInput()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool isNameValid(const std::string &name)
{
    return !name.empty() &&
           std::none_of(name.begin(), name.end(), ::isdigit);
}

// Load all students
bool loadAllStudents(std::vector<Student> &students)
{
    students.clear();
    std::ifstream in(DATA_FILE);
    if (!in.is_open())
        return false;

    Student s;
    while (true)
    {
        in >> s.roll;
        if (!in)
            break;

        in >> s.firstName >> s.lastName;
        in >> s.classOrSemester;
        in >> s.attendance;

        s.marks.assign(SUBJECT_COUNT, 0);
        for (int i = 0; i < SUBJECT_COUNT; i++)
        {
            in >> s.marks[i];
        }

        if (!in)
            break;
        students.push_back(s);
    }
    return true;
}

// Save all students
void saveAllStudents(const std::vector<Student> &students)
{
    std::ofstream out(DATA_FILE, std::ios::trunc);
    for (const auto &s : students)
    {
        out << s.roll << " "
            << s.firstName << " " << s.lastName << " "
            << s.classOrSemester << " "
            << s.attendance;

        for (int m : s.marks)
            out << " " << m;

        out << "\n";
    }
}

bool isRollUnique(int roll)
{
    std::vector<Student> students;
    loadAllStudents(students);
    return std::none_of(students.begin(), students.end(),
                        [roll](const Student &s)
                        { return s.roll == roll; });
}

// Calculations
float calculateTotal(const Student &s)
{
    float total = 0;
    for (int m : s.marks)
        total += m;
    return total;
}

float calculatePercentage(const Student &s)
{
    return (calculateTotal(s) / (SUBJECT_COUNT * 100.0f)) * 100.0f;
}

std::string calculateGrade(const Student &s)
{
    float p = calculatePercentage(s);
    if (p >= 90)
        return "A+";
    if (p >= 80)
        return "A";
    if (p >= 70)
        return "B";
    if (p >= 60)
        return "C";
    if (p >= 50)
        return "D";
    return "F";
}

// Print student details
void printStudent(const Student &s)
{
    std::cout << "\nRoll: " << s.roll << "\n";
    std::cout << "Name: " << s.firstName << " " << s.lastName << "\n";
    std::cout << "Class: " << s.classOrSemester << "\n";
    std::cout << "Attendance: " << s.attendance << "%\n";

    std::cout << "Marks: ";
    for (int i = 0; i < SUBJECT_COUNT; i++)
        std::cout << "[S" << i + 1 << ": " << s.marks[i] << "] ";

    float total = calculateTotal(s);
    float avg = total / SUBJECT_COUNT;
    float p = calculatePercentage(s);
    std::string grade = calculateGrade(s);

    std::cout << "\nTotal Marks   : " << total
              << "\nAverage Marks : " << std::fixed << std::setprecision(2) << avg
              << "\nPercentage    : " << std::fixed << std::setprecision(2) << p << "%"
              << "\nGrade         : " << grade << "\n";
}

// Add Student
void addStudent()
{
    Student s;
    std::cout << "\n--- Add New Student ---\n";

    // Roll number
    while (true)
    {
        std::cout << "Enter Roll Number: ";
        if (!(std::cin >> s.roll))
        {
            clearInput();
            std::cout << "Invalid input.\n";
            continue;
        }
        if (!isRollUnique(s.roll))
        {
            std::cout << "Duplicate Roll Number!\n";
            continue;
        }
        break;
    }

    // First name
    std::cout << "Enter First Name: ";
    std::cin >> s.firstName;
    while (!isNameValid(s.firstName))
    {
        std::cout << "Invalid. Enter First Name again: ";
        std::cin >> s.firstName;
    }

    // Last name
    std::cout << "Enter Last Name: ";
    std::cin >> s.lastName;
    while (!isNameValid(s.lastName))
    {
        std::cout << "Invalid. Enter Last Name again: ";
        std::cin >> s.lastName;
    }

    std::cout << "Enter Class/Semester: ";
    std::cin >> s.classOrSemester;

    std::cout << "Enter Attendance (0–100): ";
    while (!(std::cin >> s.attendance) || s.attendance < 0 || s.attendance > 100)
    {
        clearInput();
        std::cout << "Invalid. Enter Attendance (0-100): ";
    }

    s.marks.assign(SUBJECT_COUNT, 0);
    for (int i = 0; i < SUBJECT_COUNT; i++)
    {
        std::cout << "Marks for Subject " << i + 1 << ": ";
        while (!(std::cin >> s.marks[i]) || s.marks[i] < 0 || s.marks[i] > 100)
        {
            clearInput();
            std::cout << "Invalid. Enter 0-100: ";
        }
    }

    std::vector<Student> students;
    loadAllStudents(students);
    students.push_back(s);
    saveAllStudents(students);

    std::cout << "\nStudent Record Added Successfully.\n";
}

// Modify Student
void modifyStudent()
{
    std::vector<Student> students;
    loadAllStudents(students);

    int roll;
    std::cout << "Enter Roll No to Modify: ";
    std::cin >> roll;

    for (auto &s : students)
    {
        if (s.roll == roll)
        {
            std::cout << "\nCurrent Data:";
            printStudent(s);

            std::cout << "\n1. Name\n2. Class\n3. Marks\n4. Attendance\nChoice: ";
            int choice;
            std::cin >> choice;

            if (choice == 1)
            {
                std::cout << "New First Name: ";
                std::cin >> s.firstName;
                std::cout << "New Last Name: ";
                std::cin >> s.lastName;
            }
            else if (choice == 2)
            {
                std::cout << "New Class: ";
                std::cin >> s.classOrSemester;
            }
            else if (choice == 3)
            {
                for (int i = 0; i < SUBJECT_COUNT; i++)
                {
                    std::cout << "Marks S" << i + 1 << ": ";
                    std::cin >> s.marks[i];
                }
            }
            else if (choice == 4)
            {
                std::cout << "New Attendance: ";
                std::cin >> s.attendance;
            }

            saveAllStudents(students);
            std::cout << "Record Updated.\n";
            return;
        }
    }

    std::cout << "Record Not Found.\n";
}
// Delete Student
void deleteStudent()
{
    std::vector<Student> students;
    loadAllStudents(students);

    int roll;
    std::cout << "Enter Roll No to Delete: ";
    std::cin >> roll;

    // 1. Find the student FIRST
    auto it = std::find_if(
        students.begin(),
        students.end(),
        [roll](const Student &s)
        { return s.roll == roll; });

    if (it == students.end())
    {
        std::cout << "Record Not Found.\n";
        return;
    }

    // 2. Show the student record in confirmation message
    const Student &s = *it;
    std::cout << "Are you sure you want to delete this student ("
              << s.roll << " - " << s.firstName << " " << s.lastName
              << ")? (y/n): ";

    char confirm;
    std::cin >> confirm;

    if (confirm != 'y' && confirm != 'Y')
    {
        std::cout << "Deletion cancelled.\n";
        return;
    }

    // 3. Delete the record
    students.erase(it);
    saveAllStudents(students);

    std::cout << "Record Deleted Successfully.\n";
}

// Search
void searchStudent()
{
    std::cout << "1. Search by Roll\n2. Search by Name\nChoice: ";
    int choice;
    std::cin >> choice;

    std::vector<Student> students;
    loadAllStudents(students);

    if (choice == 1)
    {
        int roll;
        std::cout << "Enter Roll: ";
        std::cin >> roll;

        for (const auto &s : students)
        {
            if (s.roll == roll)
            {
                printStudent(s);
                return;
            }
        }
        std::cout << "Not Found.\n";
    }
    else if (choice == 2)
    {
        // Clear leftover newline from previous std::cin >> calls
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::string key;
        std::cout << "Enter Name: ";
        std::getline(std::cin, key); // allows full names and spaces

        // Helper lambda to lowercase a std::string
        auto toLower = [](std::string s)
        {
            std::transform(
                s.begin(), s.end(), s.begin(),
                [](unsigned char c)
                { return std::tolower(c); });
            return s;
        };

        std::string keyLower = toLower(key);

        bool found = false;
        for (const auto &s : students)
        {
            // Build full name from first + last
            std::string full = s.firstName + " " + s.lastName;
            std::string fullLower = toLower(full);

            // Case-insensitive substring search
            if (!keyLower.empty() &&
                fullLower.find(keyLower) != std::string::npos)
            {
                printStudent(s);
                found = true;
            }
        }

        if (!found)
            std::cout << "Not Found.\n";
    }
}

// List All Students
void displayAllStudents()
{
    std::vector<Student> students;
    loadAllStudents(students);

    if (students.empty())
    {
        std::cout << "No Records.\n";
        return;
    }

    std::sort(students.begin(), students.end(),
              [](const Student &a, const Student &b)
              { return a.roll < b.roll; });

    std::cout << "\n--- All Students ---\n";
    std::cout << std::left
              << std::setw(8) << "Roll"
              << std::setw(20) << "Name"
              << std::setw(12) << "Class"
              << std::setw(12) << "Percent"
              << std::setw(10) << "Attend"
              << "Grade\n";

    for (const auto &s : students)
    {
        float p = calculatePercentage(s);

        std::cout << std::left
                  << std::setw(8) << s.roll
                  << std::setw(20) << (s.firstName + " " + s.lastName)
                  << std::setw(12) << s.classOrSemester
                  << std::setw(12) << std::fixed << std::setprecision(2) << p
                  << std::setw(10) << s.attendance
                  << calculateGrade(s) << "\n";
    }
}

// Report
void generatePerformanceReport()
{
    int roll;
    std::cout << "Enter Roll Number: ";
    std::cin >> roll;

    std::vector<Student> students;
    loadAllStudents(students);

    for (const auto &s : students)
    {
        if (s.roll == roll)
        {
            std::cout << "\n=== Performance Report ===\n";
            printStudent(s);
            return;
        }
    }
    std::cout << "Record Not Found.\n";
}

// Main Menu
int main()
{
    while (true)
    {
        std::cout << "\n===== Student Management System =====\n"
                  << "1. Add Student\n"
                  << "2. Modify Student\n"
                  << "3. Delete Student\n"
                  << "4. Search Student\n"
                  << "5. Display All Students\n"
                  << "6. Generate Performance Report\n"
                  << "0. Exit\n"
                  << "Choice: ";

        int c;
        if (!(std::cin >> c))
        {
            clearInput();
            continue;
        }

        switch (c)
        {
        case 1:
            addStudent();
            break;
        case 2:
            modifyStudent();
            break;
        case 3:
            deleteStudent();
            break;
        case 4:
            searchStudent();
            break;
        case 5:
            displayAllStudents();
            break;
        case 6:
            generatePerformanceReport();
            break;
        case 0:
            std::cout << "Exiting...\n";
            return 0;
        default:
            std::cout << "Invalid choice.\n";
        }
    }
}
