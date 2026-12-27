#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

double gradeToPoint(const std::string& rawGrade, bool& recognized) {
    std::string grade;
    for (char ch : rawGrade) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            grade += static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
    }

    recognized = true;
    if (grade == "A") return 4.0;
    if (grade == "B+") return 3.5;
    if (grade == "B") return 3.0;
    if (grade == "C+") return 2.5;
    if (grade == "C") return 2.0;
    if (grade == "D+") return 1.5;
    if (grade == "D") return 1.0;
    if (grade == "F") return 0.0;

    recognized = false;
    return 0.0;
}

}  // namespace

int main() {
    int numCourses = 0;

    std::cout << "=== CGPA CALCULATOR (UCC / GCTU 4.0 SCALE) ===\n";
    std::cout << "How many courses do you want to enter? ";
    while (!(std::cin >> numCourses) || numCourses <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a valid positive number of courses: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    struct Course {
        std::string name;
        double credits;
        std::string grade;
        double gradePoint;
    };

    std::vector<Course> courses;
    courses.reserve(static_cast<std::size_t>(numCourses));

    for (int i = 0; i < numCourses; ++i) {
        Course c{};
        std::cout << "\nCourse " << (i + 1) << ":\n";

        std::cout << "  Enter course name: ";
        std::getline(std::cin, c.name);
        if (c.name.empty()) {
            c.name = "Course_" + std::to_string(i + 1);
        }

        std::cout << "  Enter credit hours: ";
        while (!(std::cin >> c.credits) || c.credits <= 0.0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "  Please enter positive credit hours: ";
        }

        std::cout << "  Enter grade (A, B+, B, C+, C, D+, D, F): ";
        std::cin >> c.grade;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        bool recognized = false;
        c.gradePoint = gradeToPoint(c.grade, recognized);
        if (!recognized) {
            std::cout << "  Unknown grade entered. Treated as F (0.0).\n";
            c.grade = "F";
        }
        courses.push_back(c);
    }

    double totalQualityPoints = 0.0;
    double totalCredits = 0.0;
    for (const auto& c : courses) {
        totalQualityPoints += c.gradePoint * c.credits;
        totalCredits += c.credits;
    }

    double cgpa = (totalCredits > 0.0) ? (totalQualityPoints / totalCredits) : 0.0;

    std::cout << "\n=== COURSE SUMMARY ===\n";
    std::cout << std::left << std::setw(24) << "Course"
              << std::setw(12) << "Credits"
              << std::setw(10) << "Grade"
              << "Grade Point\n";
    std::cout << std::string(56, '-') << '\n';

    for (const auto& c : courses) {
        std::cout << std::left << std::setw(24) << c.name
                  << std::setw(12) << std::fixed << std::setprecision(1) << c.credits
                  << std::setw(10) << c.grade
                  << std::setprecision(2) << c.gradePoint << '\n';
    }

    std::cout << "\nTotal Credit Hours: " << std::fixed << std::setprecision(1) << totalCredits << '\n';
    std::cout << "Your CGPA is: " << std::setprecision(2) << cgpa << '\n';

    return 0;
}
