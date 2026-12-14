// CIS 5 Final Project
// Programming Concepts and Methodology I
// Moreno Valley College, Fall 2026
// Student name: Joe Barron
//
// Write your program in this file. Your program must use variables,
// if/else, a loop, functions, at least one array, a pointer, a
// reference, std::string, a struct, iostream, iomanip (including setw),
// and one additional library from Week 15: fstream, cctype, or rand.
// Classes, the vector container, and images are not allowed.


#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>

using std::string;
using std::cout;
using std::cin;
using std::setw;
using std::fixed;
using std::setprecision;
using std::ofstream;

// Structure to store student information
struct Student
{
    string name;
    int score;
    double average;
};

// Function to calculate the average score
double calculateAverage(const int scores[], int size)
{
    int sum = 0;

    for (int i = 0; i < size; ++i)
    {
        sum += scores[i];
    }

    return static_cast<double>(sum) / size;
}

// Function to determine the student's letter grade
char getLetterGrade(double average)
{
    if (average >= 90)
        return 'A';
    else if (average >= 80)
        return 'B';
    else if (average >= 70)
        return 'C';
    else if (average >= 60)
        return 'D';
    else
        return 'F';
}

// Function to print student information
void printStudent(const Student& student)
{
    cout << std::left
        << setw(15) << student.name
        << setw(12) << student.score
        << setw(12) << fixed << setprecision(2)
        << student.average
        << setw(10) << getLetterGrade(student.average)
        << "\n";
}

// Function to find students who are failing
void findFailingStudents(const Student students[],
    int size, int* failingCount)
{
    *failingCount = 0;

    cout << "\nStudents with an average below 60:\n";

    for (int i = 0; i < size; ++i)
    {
        if (students[i].average < 60)
        {
            cout << students[i].name << "\n";
            (*failingCount)++;
        }
        else
        {
            cout << "";
        }
    }
}

// Main function
int main()
{
    const int SIZE = 5;

    Student students[SIZE];

    int failingCount = 0;

    cout << "===== Student Grade Management System =====\n\n";

    // Collect student information
    for (int i = 0; i < SIZE; ++i)
    {
        cout << "Enter student " << i + 1 << "'s name: ";
        getline(cin, students[i].name);

        int scores[3];

        for (int j = 0; j < 3; ++j)
        {
            cout << "Enter test score " << j + 1 << ": ";
            cin >> scores[j];

            while (scores[j] < 0 || scores[j] > 100)
            {
                cout << "Invalid score. Enter a score between 0 and 100: ";
                cin >> scores[j];
            }
        }

        cin.ignore(1000, '\n');

        // Calculate average
        students[i].average = calculateAverage(scores, 3);

        // Store the average as an integer score
        students[i].score = static_cast<int>(students[i].average);

        cout << "\n";
    }

    // Display student report
    cout << "\n========== STUDENT REPORT ==========\n\n";

    cout << std::left
        << setw(15) << "Name"
        << setw(12) << "Score"
        << setw(12) << "Average"
        << setw(10) << "Grade"
        << "\n";

    cout << "-----------------------------------------------\n";

    for (int i = 0; i < SIZE; ++i)
    {
        printStudent(students[i]);
    }

    // Find failing students using a pointer
    findFailingStudents(students, SIZE, &failingCount);

    cout << "\nTotal failing students: " << failingCount << "\n";

    // Save report to a file
    ofstream outputFile("student_report.txt");

    if (outputFile.is_open())
    {
        outputFile << "STUDENT GRADE REPORT\n\n";

        outputFile << std::left
            << setw(15) << "Name"
            << setw(12) << "Score"
            << setw(12) << "Average"
            << setw(10) << "Grade"
            << "\n";

        for (int i = 0; i < SIZE; ++i)
        {
            outputFile << std::left
                << setw(15) << students[i].name
                << setw(12) << students[i].score
                << setw(12) << fixed << setprecision(2)
                << students[i].average
                << setw(10) << getLetterGrade(students[i].average)
                << "\n";
        }

        outputFile << "\nTotal failing students: " << failingCount;

        outputFile.close();

        cout << "\nReport successfully saved to student_report.txt\n";
    }
    else
    {
        cout << "\nError creating report file.\n";
    }
  cout << "CIS 5 Final Project\n";

  return 0;
}
