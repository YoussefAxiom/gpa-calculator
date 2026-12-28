// GPA Calculator
// Reads a list of courses and prints the weighted average,
// the letter grade and the GPA.

#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Course {
    string name;
    int credits;
    double grade; // numeric grade from 0 to 100
};

// Reads a whole number inside [low, high]. Returns false at end of input.
bool readInt(const string &prompt, int low, int high, int &value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }
        if (line.empty()) {
            continue;
        }
        try {
            size_t used = 0;
            int parsed = stoi(line, &used);
            if (used == line.size() && parsed >= low && parsed <= high) {
                value = parsed;
                return true;
            }
        } catch (const exception &) {
            // reported below
        }
        cout << "  Invalid input: enter a whole number from " << low
             << " to " << high << ".\n";
    }
}

// Reads a decimal number inside [low, high]. Returns false at end of input.
bool readDouble(const string &prompt, double low, double high, double &value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }
        if (line.empty()) {
            continue;
        }
        try {
            size_t used = 0;
            double parsed = stod(line, &used);
            if (used == line.size() && parsed >= low && parsed <= high) {
                value = parsed;
                return true;
            }
        } catch (const exception &) {
            // reported below
        }
        cout << "  Invalid input: enter a number from " << low
             << " to " << high << ".\n";
    }
}

// Letter grade for a numeric grade.
string letterGrade(double grade) {
    if (grade >= 95) return "A+";
    if (grade >= 90) return "A";
    if (grade >= 85) return "A-";
    if (grade >= 80) return "B+";
    if (grade >= 75) return "B";
    if (grade >= 70) return "B-";
    if (grade >= 65) return "C+";
    if (grade >= 60) return "C";
    if (grade >= 50) return "D";
    return "F";
}

// Grade points for a letter, on a 4.0 scale.
double gradePoints(const string &letter) {
    if (letter == "A+" || letter == "A") return 4.0;
    if (letter == "A-") return 3.7;
    if (letter == "B+") return 3.3;
    if (letter == "B") return 3.0;
    if (letter == "B-") return 2.7;
    if (letter == "C+") return 2.3;
    if (letter == "C") return 2.0;
    if (letter == "D") return 1.0;
    return 0.0; // F
}

int main() {
    cout << "GPA Calculator\n";
    cout << "==============\n\n";

    int courseCount = 0;
    if (!readInt("How many courses? (1-20): ", 1, 20, courseCount)) {
        return 0;
    }

    vector<Course> courses;
    for (int i = 0; i < courseCount; ++i) {
        Course course;
        cout << "\nCourse " << (i + 1) << "\n";
        cout << "  Name: ";
        if (!getline(cin, course.name)) {
            return 0;
        }
        if (course.name.empty()) {
            course.name = "Course " + to_string(i + 1);
        }
        if (!readInt("  Credit hours (1-6): ", 1, 6, course.credits)) {
            return 0;
        }
        if (!readDouble("  Grade (0-100): ", 0.0, 100.0, course.grade)) {
            return 0;
        }
        courses.push_back(course);
    }

    double totalPoints = 0.0;
    double totalWeightedGrades = 0.0;
    int totalCredits = 0;

    cout << "\nResults\n";
    cout << left << setw(24) << "Course" << right << setw(9) << "Credits"
         << setw(8) << "Grade" << setw(8) << "Letter" << setw(8) << "Points" << "\n";

    for (const Course &course : courses) {
        string letter = letterGrade(course.grade);
        double points = gradePoints(letter);

        totalPoints += points * course.credits;
        totalWeightedGrades += course.grade * course.credits;
        totalCredits += course.credits;

        cout << left << setw(24) << course.name
             << right << setw(9) << course.credits
             << setw(8) << fixed << setprecision(1) << course.grade
             << setw(8) << letter
             << setw(8) << setprecision(2) << points << "\n";
    }

    double average = totalWeightedGrades / totalCredits;
    double gpa = totalPoints / totalCredits;

    cout << "\nTotal credits: " << totalCredits << "\n";
    cout << "Average grade: " << fixed << setprecision(2) << average << "%\n";
    cout << "Average letter: " << letterGrade(average) << "\n";
    cout << "GPA (4.0 scale): " << gpa << "\n";

    return 0;
}
