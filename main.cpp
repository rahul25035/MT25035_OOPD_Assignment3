#include "student.h"

// Global database
StudentDatabase database;

// Function prototypes
void displayMenu();
bool addStudent();
bool modifyStudent();
void displayAllStudents();
bool sortStudents();
bool calculateTotal();
bool searchStudent();
bool removeStudent();
void displayStatistics();
bool loadFromFile();
bool saveToFile();

int main() {
    println("=========================================");
    println(" OOPD Student Management System");
    println("=========================================");

    int choice;
    bool running = true;

    while (running) {
        displayMenu();
        print("Enter your choice: ");
        choice = read_int();
        println("");

        try {
            switch (choice) {
                case 1:
                    if (!addStudent()) {
                        println("Failed to add student. Please check your input and try again.");
                    } else {
                        println("Student added successfully!");
                    }
                    break;

                case 2:
                    if (!modifyStudent()) {
                        println("Failed to modify student. Please check the roll number and try again.");
                    } else {
                        println("Student modified successfully!");
                    }
                    break;

                case 3:
                    displayAllStudents();
                    break;

                case 4:
                    if (!sortStudents()) {
                        println("Failed to sort students.");
                    } else {
                        println("Students sorted successfully!");
                        println("\nSorted Results:");
                        println("===============");
                        displayAllStudents(); // Show sorted results immediately
                    }
                    break;

                case 5:
                    if (!calculateTotal()) {
                        println("Failed to calculate total. Please check the roll number.");
                    }
                    break;

                case 6:
                    if (!searchStudent()) {
                        println("Student not found.");
                    }
                    break;

                case 7:
                    if (!removeStudent()) {
                        println("Failed to remove student. Please check the roll number.");
                    } else {
                        println("Student removed successfully!");
                    }
                    break;

                case 8:
                    if (!loadFromFile()) {
                        println("Failed to load data from file.");
                    }
                    break;

                case 9:
                    if (!saveToFile()) {
                        println("Failed to save data to file.");
                    }
                    break;

                // case 10:
                //     displayStatistics();
                //     break;

                case 10:
                    println("Thank you for using OOPD Student Management System!");
                    running = false;
                    break;

                default:
                    println("Invalid choice! Please select a valid option (1-11).");
                    break;
            }
        } catch (const BaseException& e) {
            print("Error: ");
            e.what().println();
        }

        if (running) {
            println("\nPress Enter to continue...");
            read_line(); // Wait for user
            println("");
        }
    }

    return 0;
}

void displayMenu() {
    println("=========================================");
    println(" MAIN MENU");
    println("=========================================");
    println("1.  Add Student");
    println("2.  Modify Student Record");
    println("3.  Display All Students");
    println("4.  Sort Students");
    println("5.  Calculate Total Marks for Student");
    println("6.  Search Student");
    println("7.  Remove Student");
    println("8.  Load Students from File/CSV");
    println("9.  Save Students to File/CSV");
    // println("10. Display Statistics");
    println("10. Exit");
    println("=========================================");
}

bool addStudent() {
    try {
        println("Add New Student:");
        println("================");

        print("Enter Roll Number: ");
        MyString rollNumber = read_line();

        print("Enter First Name: ");
        MyString firstName = read_line();

        print("Enter Last Name: ");
        MyString lastName = read_line();

        println("Select Branch:");
        println("0. CSE");
        println("1. ECE");
        print("Enter branch (0-1): ");
        int branchChoice = read_int();

        if (branchChoice < 0 || branchChoice > 1) {
            println("Invalid branch selection!");
            return false;
        }
        Branch branch = (Branch)branchChoice;

        println("Select Level:");
        println("0. BTech");
        println("1. MTech");
        println("2. PhD");
        print("Enter level (0-2): ");
        int levelChoice = read_int();

        if (levelChoice < 0 || levelChoice > 2) {
            println("Invalid level selection!");
            return false;
        }
        StudentLevel level = (StudentLevel)levelChoice;

        // Create appropriate student object
        Student* student = nullptr;
        switch (level) {
            case BTECH:
                student = new BTechStudent(rollNumber, firstName, lastName, branch);
                break;
            case MTECH:
                student = new MTechStudent(rollNumber, firstName, lastName, branch);
                break;
            case PHD:
                student = new PhDStudent(rollNumber, firstName, lastName, branch);
                break;
        }

        // Add marks for all 5 components
        println("Enter marks for 5 course components (0-100 each):");
        for (int i = 0; i < 5; i++) {
            print("Component ");
            print_int(i + 1);
            print(" marks: ");
            int marks = read_int();
            student->setMarks(i, marks);
        }

        // Add to database using operator overloading
        database += student;

        return true;
    } catch (const BaseException& e) {
        print("Error adding student: ");
        e.what().println();
        return false;
    }
}

bool modifyStudent() {
    try {
        println("Modify Student Record:");
        println("======================");

        print("Enter Roll Number to modify: ");
        MyString rollNumber = read_line();

        // Use operator overloading to find student
        Student* student = database[rollNumber];
        if (!student) {
            throw StudentNotFoundException("Student not found");
        }

        println("Current student information:");
        student->displayInfo();

        println("Enter new information (press Enter to keep current):");
        print("New First Name: ");
        MyString newFirstName = read_line();

        print("New Last Name: ");
        MyString newLastName = read_line();

        println("Update marks? (1=Yes, 0=No): ");
        int updateMarks = read_int();

        int newMarks[5] = {-1, -1, -1, -1, -1}; // -1 means don't update
        if (updateMarks == 1) {
            println("Enter new marks for 5 components (-1 to keep current):");
            for (int i = 0; i < 5; i++) {
                print("Component ");
                print_int(i + 1);
                print(" marks (current: ");
                print_int(student->getMarks(i));
                print("): ");
                newMarks[i] = read_int();
            }
        }

        // Use existing modify function
        database.modifyStudent(rollNumber, newFirstName, newLastName, 
                              updateMarks ? newMarks : nullptr);

        return true;
    } catch (const BaseException& e) {
        print("Error modifying student: ");
        e.what().println();
        return false;
    }
}

void displayAllStudents() {
    database.displayAllStudents();
}

bool sortStudents() {
    try {
        if (database.isEmpty()) {
            println("No students to sort.");
            return false;
        }

        // Show current state before sorting
        println("Current Students (Before Sorting):");
        println("==================================");
        displayAllStudents();

        println("\nSort Students By:");
        println("=================");
        println("1. Name (using Trie)");
        println("2. Roll Number (using QuickSort)");
        println("3. Total Marks (using QuickSort)");
        print("Enter choice (1-3): ");
        int choice = read_int();

        switch (choice) {
            case 1:
                database.sortByName();
                println("\nStudents sorted by name using Trie data structure.");
                break;
            case 2:
                database.sortByRollNumber();
                println("\nStudents sorted by roll number using QuickSort algorithm.");
                break;
            case 3:
                database.sortByTotalMarks();
                println("\nStudents sorted by total marks (descending) using QuickSort algorithm.");
                break;
            default:
                println("Invalid choice!");
                return false;
        }

        return true;
    } catch (const BaseException& e) {
        print("Error sorting students: ");
        e.what().println();
        return false;
    }
}

bool calculateTotal() {
    try {
        print("Enter Roll Number: ");
        MyString rollNumber = read_line();

        Student* student = database[rollNumber];
        if (!student) {
            throw StudentNotFoundException("Student not found");
        }

        println("Total Marks Calculation:");
        println("========================");
        print("Student: ");
        student->getFullName().println();

        int total = 0;
        for (int i = 0; i < 5; i++) {
            print("Component ");
            print_int(i + 1);
            print(": ");
            print_int(student->getMarks(i));
            print(" (Grade: ");
            char grade = student->getGrade(i);
            print_char(grade);
            println(")");
            total += student->getMarks(i);
        }

        println("------------------------");
        print("Total Marks: ");
        print_int(total);
        print("/500");

        double percentage = (double)total / 500.0 * 100.0;
        print(" (");
        print_int((int)percentage);
        print("%)");

        print(", GPA: ");
        print_int((int)(student->calculateGPA() * 10));
        print(".");
        print_int((int)(student->calculateGPA() * 100) % 10);
        println("");

        return true;
    } catch (const BaseException& e) {
        print("Error calculating total: ");
        e.what().println();
        return false;
    }
}

bool searchStudent() {
    try {
        print("Enter Roll Number to search: ");
        MyString rollNumber = read_line();

        Student* student = database[rollNumber];
        if (!student) {
            return false;
        }

        println("Student Found:");
        println("==============");
        student->displayInfo();
        return true;
    } catch (const BaseException& e) {
        print("Error searching student: ");
        e.what().println();
        return false;
    }
}

bool removeStudent() {
    try {
        print("Enter Roll Number to remove: ");
        MyString rollNumber = read_line();

        if (!database.removeStudent(rollNumber)) {
            throw StudentNotFoundException("Student not found");
        }

        return true;
    } catch (const BaseException& e) {
        print("Error removing student: ");
        e.what().println();
        return false;
    }
}

bool loadFromFile() {
    try {
        println("Load Students from File:");
        println("========================");
        print("Enter filename (e.g., students.csv): ");
        MyString filename = read_line();

        if (filename.empty()) {
            filename = "students.csv"; // Default filename
        }

        bool result = database.loadFromCSV(filename);
        if (result) {
            println("Data loaded successfully!");
        } else {
            println("Failed to load data. Please check if file exists and is properly formatted.");
        }

        return result;
    } catch (const BaseException& e) {
        print("Error loading file: ");
        e.what().println();
        return false;
    }
}

bool saveToFile() {
    try {
        println("Save Students to File:");
        println("======================");
        print("Enter filename (e.g., students.csv): ");
        MyString filename = read_line();

        if (filename.empty()) {
            filename = "students.csv"; // Default filename
        }

        bool result = database.saveToCSV(filename);
        if (result) {
            println("Data saved successfully!");
        } else {
            println("Failed to save data.");
        }

        return result;
    } catch (const BaseException& e) {
        print("Error saving file: ");
        e.what().println();
        return false;
    }
}

void displayStatistics() {
    println("Database Statistics:");
    println("====================");
    print("Total Students: ");
    print_int(database.getStudentCount());
    println("");

    if (database.isEmpty()) {
        println("No students in database.");
        return;
    }

    println("Detailed statistics available through individual student records.");
}