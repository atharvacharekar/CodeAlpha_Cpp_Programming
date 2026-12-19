
#include <iostream>
#include <iomanip>
#include <vector>
#include <limits>
using namespace std;

int main() {
    int n;
    double grade, credits;
    double totalCredits = 0;
    double totalGradePoints = 0;

    vector<double> grades;
    vector<double> courseCredits;

    cout << "===== CGPA CALCULATOR =====\n";

    cout << "Enter number of courses: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Invalid number of courses!\n";
        return 0;
    }

    // Input course details
    for (int i = 0; i < n; i++) {
        cout << "\nCourse " << i + 1 << endl;

        cout << "Enter grade points (0-10): ";
        if (!(cin >> grade) || grade < 0 || grade > 10) {
            cout << "Invalid grade points!\n";
            return 0;
        }

        cout << "Enter credit hours: ";
        if (!(cin >> credits) || credits <= 0) {
            cout << "Invalid credit hours!\n";
            return 0;
        }

        grades.push_back(grade);
        courseCredits.push_back(credits);

        totalGradePoints += grade * credits;
        totalCredits += credits;
    }

    // Calculate semester GPA
    double semesterGPA = totalGradePoints / totalCredits;

    // Previous academic details
    double previousCredits, previousCGPA;

    cout << "\nEnter previous completed credits: ";
    if (!(cin >> previousCredits) || previousCredits < 0) {
        cout << "Invalid previous credits!\n";
        return 0;
    }

    cout << "Enter previous CGPA: ";
    if (!(cin >> previousCGPA) ||
        previousCGPA < 0 || previousCGPA > 10) {
        cout << "Invalid previous CGPA!\n";
        return 0;
    }

    if (previousCredits == 0 && previousCGPA != 0) {
        cout << "Invalid previous academic details!\n";
        return 0;
    }

    // Calculate overall CGPA
    double overallCGPA =
        (previousCGPA * previousCredits + totalGradePoints) /
        (previousCredits + totalCredits);

    // Display results
    cout << fixed << setprecision(2);

    cout << "\n===== COURSE DETAILS =====\n";

    for (int i = 0; i < n; i++) {
        cout << "Course " << i + 1
             << " | Grade: " << grades[i]
             << " | Credits: " << courseCredits[i]
             << endl;
    }

    cout << "\n===== FINAL RESULT =====\n";
    cout << "Total Credits: " << totalCredits << endl;
    cout << "Total Grade Points: " << totalGradePoints << endl;
    cout << "Semester GPA: " << semesterGPA << endl;
    cout << "Overall CGPA: " << overallCGPA << endl;

    return 0;
}
