// @author: Allan Torres
// @date: 12/1/2025
// @CS-300-13266-M01

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cctype>

// Course structure
struct Course {
    std::string courseNumber;
    std::string courseName;
    std::vector<std::string> prereqList;
};

// Hash table for courses (case-insensitive keys)
using CourseTable = std::unordered_map<std::string, Course>;

// Helper: convert string to uppercase
std::string ToUpper(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

// Parse CSV and load into hash table
bool LoadCoursesFromFile(const std::string& fileName, CourseTable& courseTable) {
    std::ifstream infile(fileName);
    if (!infile) {
        std::cout << "Error opening file.\n";
        return false;
    }
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(infile, line)) {
        if (!line.empty())
            lines.push_back(line);
    }
    infile.close();
    // First pass: collect all course numbers and prereqs
    std::vector<std::string> courseNumbers;
    std::unordered_map<std::string, std::vector<std::string>> prereqByCourse;
    for (const auto& l : lines) {
        std::stringstream ss(l);
        std::string token;
        std::vector<std::string> tokens;
        while (std::getline(ss, token, ',')) {
            // Remove leading/trailing spaces
            size_t start = token.find_first_not_of(" \t");
            size_t end = token.find_last_not_of(" \t");
            if (start != std::string::npos && end != std::string::npos)
                token = token.substr(start, end - start + 1);
            else
                token = "";
            tokens.push_back(token);
        }
        if (tokens.size() < 2) {
            std::cout << "Error: line must have at least course number and name.\n";
            return false;
        }
        std::string courseNum = ToUpper(tokens[0]);
        std::string courseName = tokens[1];
        if (courseNum.empty() || courseName.empty()) {
            std::cout << "Error: missing course number or name.\n";
            return false;
        }
        courseNumbers.push_back(courseNum);
        std::vector<std::string> prereqs;
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty())
                prereqs.push_back(ToUpper(tokens[i]));
        }
        prereqByCourse[courseNum] = prereqs;
    }
    // Validate prerequisites exist
    for (const auto& pair : prereqByCourse) {
        for (const auto& p : pair.second) {
            if (std::find(courseNumbers.begin(), courseNumbers.end(), p) == courseNumbers.end()) {
                std::cout << "Error: prerequisite " << p << " for course " << pair.first << " does not exist.\n";
                return false;
            }
        }
    }
    // Second pass: build hash table
    courseTable.clear();
    for (const auto& l : lines) {
        std::stringstream ss(l);
        std::string token;
        std::vector<std::string> tokens;
        while (std::getline(ss, token, ',')) {
            size_t start = token.find_first_not_of(" \t");
            size_t end = token.find_last_not_of(" \t");
            if (start != std::string::npos && end != std::string::npos)
                token = token.substr(start, end - start + 1);
            else
                token = "";
            tokens.push_back(token);
        }
        Course c;
        c.courseNumber = ToUpper(tokens[0]);
        c.courseName = tokens[1];
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty())
                c.prereqList.push_back(ToUpper(tokens[i]));
        }
        courseTable[c.courseNumber] = c;
    }
    return true;
}

// Print all courses in sorted order
void PrintCoursesFromHashTable(const CourseTable& courseTable) {
    std::vector<const Course*> sortedCourses;
    for (const auto& pair : courseTable) {
        sortedCourses.push_back(&pair.second);
    }
    std::sort(sortedCourses.begin(), sortedCourses.end(),
        [](const Course* a, const Course* b) {
            return a->courseNumber < b->courseNumber;
        });
    std::cout << "Here is a sample schedule:\n";
    for (const auto* c : sortedCourses) {
        std::cout << c->courseNumber << ", " << c->courseName << "\n";
    }
}

// Print info for a single course
void PrintSingleCourseInfo(const std::string& courseNumber, const CourseTable& courseTable) {
    std::string key = ToUpper(courseNumber);
    auto it = courseTable.find(key);
    if (it == courseTable.end()) {
        std::cout << "Course not found.\n";
        return;
    }
    const Course& c = it->second;
    std::cout << c.courseNumber << ", " << c.courseName << "\n";
    std::cout << "Prerequisites: ";
    if (c.prereqList.empty()) {
        std::cout << "None\n";
    } else {
        for (size_t i = 0; i < c.prereqList.size(); ++i) {
            std::cout << c.prereqList[i];
            if (i != c.prereqList.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";
    }
}

// Main menu
int main() {
    CourseTable courseTable;
    bool loaded = false;
    int option = 0;
    std::cout << "Welcome to the course planner.\n";
    do {
        std::cout << "1. Load Data Structure.\n";
        std::cout << "2. Print Course List.\n";
        std::cout << "3. Print Course.\n";
        std::cout << "9. Exit\n";
        std::cout << "What would you like to do? ";
        std::cin >> option;
        std::cin.ignore(); // discard newline
        if (option == 1) {
            std::string fileName;
            std::cout << "Enter file name: ";
            std::getline(std::cin, fileName);
            loaded = LoadCoursesFromFile(fileName, courseTable);
            if (loaded) {
                std::cout << "Courses loaded successfully.\n";
            }
        } else if (option == 2) {
            if (!loaded) {
                std::cout << "No course data loaded. Please load file first.\n";
            } else {
                PrintCoursesFromHashTable(courseTable);
            }
        } else if (option == 3) {
            if (!loaded) {
                std::cout << "No course data loaded. Please load file first.\n";
            } else {
                std::string courseNum;
                std::cout << "What course do you want to know about? ";
                std::getline(std::cin, courseNum);
                PrintSingleCourseInfo(courseNum, courseTable);
            }
        } else if (option == 9) {
            std::cout << "Thank you for using the course planner!\n";
        } else {
            std::cout << option << " is not a valid option.\n";
        }
    } while (option != 9);
    return 0;
}
