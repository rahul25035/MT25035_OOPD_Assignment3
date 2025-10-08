#ifndef STUDENT_H
#define STUDENT_H

#include "utils.h"
#include "exceptions.h"
#include "trie.h"

// Forward declarations
class StudentDatabase;

// Enum for student levels
enum StudentLevel {
    BTECH = 0,
    MTECH = 1,
    PHD = 2
};

// Enum for branches
enum Branch {
    CSE = 0,
    ECE = 1
};

// Base Student class with polymorphism
class Student {
protected:
    MyString rollNumber;
    MyString firstName;
    MyString lastName;
    Branch branch;
    StudentLevel level;

    // Course assessment components (5 components as per OOPD course)
    int marks[5];
    char grades[5];

    // Validation methods - throw exceptions for invalid input
    void validateRollNumber(const MyString& roll) const;
    void validateName(const MyString& name, bool isFirstName) const;
    void validateMarks(int mark) const;
    void calculateGrade(int component);

public:
    Student();
    Student(const MyString& roll, const MyString& fName, const MyString& lName,
            Branch br, StudentLevel lvl);
    virtual ~Student();

    // Pure virtual functions for polymorphism
    virtual MyString getStudentType() const = 0;
    virtual double calculateGPA() const = 0;
    virtual void displayInfo() const = 0;
    virtual Student* clone() const = 0;

    // Getters
    const MyString& getRollNumber() const;
    const MyString& getFirstName() const;
    const MyString& getLastName() const;
    MyString getFullName() const;
    Branch getBranch() const;
    StudentLevel getLevel() const;
    int getMarks(int component) const;
    char getGrade(int component) const;
    int getTotalMarks() const;

    // Setters with validation
    void setMarks(int component, int mark);
    void setName(const MyString& fName, const MyString& lName);

    // Operators for comparison (for sorting)
    bool operator<(const Student& other) const;
    bool operator>(const Student& other) const;
    bool operator==(const Student& other) const;

    // File I/O functions
    MyString toCSV() const;
    static Student* fromCSV(const MyString& csvLine);

    // Static utility functions
    static MyString levelToString(StudentLevel level);
    static MyString branchToString(Branch branch);
    static StudentLevel stringToLevel(const MyString& levelStr);
    static Branch stringToBranch(const MyString& branchStr);
};

// Derived classes for different student levels
class BTechStudent : public Student {
public:
    BTechStudent();
    BTechStudent(const MyString& roll, const MyString& fName, const MyString& lName, Branch br);

    MyString getStudentType() const override;
    double calculateGPA() const override;
    void displayInfo() const override;
    Student* clone() const override;
};

class MTechStudent : public Student {
public:
    MTechStudent();
    MTechStudent(const MyString& roll, const MyString& fName, const MyString& lName, Branch br);

    MyString getStudentType() const override;
    double calculateGPA() const override;
    void displayInfo() const override;
    Student* clone() const override;
};

class PhDStudent : public Student {
public:
    PhDStudent();
    PhDStudent(const MyString& roll, const MyString& fName, const MyString& lName, Branch br);

    MyString getStudentType() const override;
    double calculateGPA() const override;
    void displayInfo() const override;
    Student* clone() const override;
};

// Student Database class
class StudentDatabase {
private:
    Student** students;
    int count;
    int capacity;

    void resize();
    int findStudentIndex(const MyString& rollNumber) const;

    // Sorting helper functions
    void quickSortByRollNumber(int low, int high);
    int partitionByRollNumber(int low, int high);
    void quickSortByTotalMarks(int low, int high);
    int partitionByTotalMarks(int low, int high);

public:
    StudentDatabase();
    ~StudentDatabase();

    // Operator overloading for adding students and accessing by roll number
    StudentDatabase& operator+=(Student* student); // Add student
    Student* operator[](const MyString& rollNumber); // Access by roll number
    const Student* operator[](const MyString& rollNumber) const;

    // Core operations
    void addStudent(Student* student);
    bool removeStudent(const MyString& rollNumber);
    Student* findStudent(const MyString& rollNumber);
    void modifyStudent(const MyString& rollNumber, const MyString& fName, 
                      const MyString& lName, int* newMarks);

    // Display operations
    void displayAllStudents() const;
    void displayStudentsByLevel(StudentLevel level) const;
    void displayStudentsByBranch(Branch branch) const;

    // Sorting operations using different data structures
    void sortByName(); // Uses Trie
    void sortByRollNumber(); // Uses QuickSort
    void sortByTotalMarks(); // Uses QuickSort
    void sortBySpecificComponent(int component); // Uses QuickSort

    // File I/O operations
    bool loadFromFile(const MyString& filename);
    bool saveToFile(const MyString& filename) const;
    bool loadFromCSV(const MyString& filename);
    bool saveToCSV(const MyString& filename) const;

    // Statistics
    int getStudentCount() const;
    int getStudentCountByLevel(StudentLevel level) const;
    int getStudentCountByBranch(Branch branch) const;
    double getAverageMarks(int component) const;

    // Utility functions
    bool isEmpty() const;
    void clear();
};

#endif