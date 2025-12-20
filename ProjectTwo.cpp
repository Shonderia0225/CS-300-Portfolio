// Shonderia Pryor
// Course: CS-300
// Project Two- Advising Assistance Program
// Date: 12/13/2025


#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

// Structure to store each course
struct Course {
    string courseId;
    string title;
    vector<string> prerequisites;
};

// Hash table class
class HashTable {
private:
    // Each index holds a vector of courses (simple chaining)
    static const int TABLE_SIZE = 100;
    vector<Course> table[TABLE_SIZE];

    // Hash function converts courseId (like "CS200") to an index
    int hashFunction(const string& key) {
        int hash = 0;
        for (char c : key) {
            hash += c;
        }
        return hash % TABLE_SIZE;
    }

public:
    // Insert a course into the hash table
    void insertCourse(const Course& course) {
        int index = hashFunction(course.courseId);
        table[index].push_back(course);
    }

    // Search for a course by ID
    Course* search(const string& courseId) {
        int index = hashFunction(courseId);
        for (auto& course : table[index]) {
            if (course.courseId == courseId) {
                return &course;
            }
        }
        return nullptr;
    }

    // Return all course IDs for sorting the list
    vector<string> getAllCourseIds() {
        vector<string> ids;
        for (int i = 0; i < TABLE_SIZE; i++) {
            for (auto& course : table[i]) {
                ids.push_back(course.courseId);
            }
        }
        return ids;
    }
};

// Function to load data from file
void loadData(const string& filename, HashTable& ht) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "ERROR: Could not open file. Check the file name." << endl;
        return;
    }

    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string item;
        vector<string> parts;

        // Split line by commas
        while (getline(ss, item, ',')) {
            parts.push_back(item);
        }

        // Create course object
        Course course;
        course.courseId = parts[0];
        course.title = parts[1];

        // Add prerequisites if they exist
        for (int i = 2; i < parts.size(); i++) {
            course.prerequisites.push_back(parts[i]);
        }

        // Insert into hash table
        ht.insertCourse(course);
    }

    cout << "Data successfully loaded." << endl;
    file.close();
}

// Print info for one course
void printCourseInfo(HashTable& ht) {
    string id;
    cout << "Enter course ID (ex: CS200): ";
    cin >> id;

    Course* course = ht.search(id);

    if (course == nullptr) {
        cout << "Course not found." << endl;
        return;
    }

    cout << course->courseId << ": " << course->title << endl;

    if (course->prerequisites.size() == 0) {
        cout << "Prerequisites: None" << endl;
    }
    else {
        cout << "Prerequisites: ";
        for (int i = 0; i < course->prerequisites.size(); i++) {
            cout << course->prerequisites[i];
            if (i < course->prerequisites.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

// Print sorted course list
void printSortedCourses(HashTable& ht) {
    vector<string> ids = ht.getAllCourseIds();

    // Sort alphabetically
    sort(ids.begin(), ids.end());

    cout << "\nCourse List:" << endl;
    for (string id : ids) {
        Course* course = ht.search(id);
        if (course != nullptr) {
            cout << course->courseId << ", " << course->title << endl;
        }
    }
    cout << endl;
}

// Main menu
int main() {
    HashTable ht;
    bool loaded = false;
    int choice = 0;
    string filename;

    while (choice != 9) {
        cout << "==============================" << endl;
        cout << " 1. Load Data File" << endl;
        cout << " 2. Print Course List" << endl;
        cout << " 3. Print Course Information" << endl;
        cout << " 9. Exit" << endl;
        cout << "==============================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter file name: ";
            cin >> filename;
            loadData(filename, ht);
            loaded = true;
            break;

        case 2:
            if (!loaded) {
                cout << "ERROR: Load data first." << endl;
            }
            else {
                printSortedCourses(ht);
            }
            break;

        case 3:
            if (!loaded) {
                cout << "ERROR: Load data first." << endl;
            }
            else {
                printCourseInfo(ht);
            }
            break;

        case 9:
            cout << "Exiting program. Goodbye!" << endl;
            break;

        default:
            cout << "Invalid option. Try again." << endl;
        }
    }

    return 0;
}