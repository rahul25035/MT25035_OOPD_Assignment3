#include "student.h"

// Base Student class implementation
Student::Student() : branch(CSE), level(BTECH) {
    for (int i = 0; i < 5; i++) {
        marks[i] = 0;
        grades[i] = 'F';
    }
}

Student::Student(const MyString& roll, const MyString& fName, const MyString& lName,
                Branch br, StudentLevel lvl) 
    : rollNumber(roll), firstName(fName), lastName(lName), branch(br), level(lvl) {

    // Validate inputs - will throw exceptions if invalid
    validateRollNumber(roll);
    validateName(fName, true); // First name
    validateName(lName, false); // Last name (second name)

    for (int i = 0; i < 5; i++) {
        marks[i] = 0;
        grades[i] = 'F';
    }
}

Student::~Student() {}

void Student::validateRollNumber(const MyString& roll) const {
    if (roll.size() == 0) {
        throw InvalidRollNumberException("Roll number cannot be empty");
    }

    if (roll.size() > 20) {
        throw BufferOverflowException("Roll number too long (max 20 characters)");
    }

    const char* rollStr = roll.c_str();
    for (size_t i = 0; i < roll.size(); i++) {
        char c = rollStr[i];
        if (!is_alnum(c)) {
            throw InvalidRollNumberException("Roll number contains invalid characters");
        }
    }
}

void Student::validateName(const MyString& name, bool isFirstName) const {
    if (name.size() == 0) {
        if (isFirstName) {
            throw InvalidNameException("First name cannot be empty");
        } else {
            throw NoSecondNameException("Second name (last name) must be provided");
        }
    }

    if (name.size() > 50) {
        throw BufferOverflowException("Name too long (max 50 characters)");
    }

    const char* nameStr = name.c_str();
    for (size_t i = 0; i < name.size(); i++) {
        char c = nameStr[i];
        if (!is_alpha(c) && c != ' ' && c != '\'' && c != '-') {
            throw InvalidNameException("Name contains invalid characters");
        }
    }
}

void Student::validateMarks(int mark) const {
    if (mark < 0 || mark > 100) {
        throw InvalidMarksException("Marks must be between 0 and 100");
    }
}

void Student::calculateGrade(int component) {
    if (component < 0 || component >= 5) return;

    int mark = marks[component];
    if (mark >= 90) grades[component] = 'A';
    else if (mark >= 80) grades[component] = 'B';
    else if (mark >= 70) grades[component] = 'C';
    else if (mark >= 60) grades[component] = 'D';
    else if (mark >= 50) grades[component] = 'E';
    else grades[component] = 'F';
}
// Getters
const MyString& Student::getRollNumber() const { return rollNumber; }
const MyString& Student::getFirstName() const { return firstName; }
const MyString& Student::getLastName() const { return lastName; }

MyString Student::getFullName() const {
    return firstName + " " + lastName;
}

Branch Student::getBranch() const { return branch; }
StudentLevel Student::getLevel() const { return level; }

int Student::getMarks(int component) const {
    if (component >= 0 && component < 5) {
        return marks[component];
    }
    return 0;
}

char Student::getGrade(int component) const {
    if (component >= 0 && component < 5) {
        return grades[component];
    }
    return 'F';
}

int Student::getTotalMarks() const {
    int total = 0;
    for (int i = 0; i < 5; i++) {
        total += marks[i];
    }
    return total;
}

// Setters
void Student::setMarks(int component, int mark) {
    if (component >= 0 && component < 5) {
        validateMarks(mark);
        marks[component] = mark;
        calculateGrade(component);
    }
}

void Student::setName(const MyString& fName, const MyString& lName) {
    validateName(fName, true);
    validateName(lName, false);
    firstName = fName;
    lastName = lName;
}

// Operators for comparison
bool Student::operator<(const Student& other) const {
    return my_strcmp(rollNumber.c_str(), other.rollNumber.c_str()) < 0;
}

bool Student::operator>(const Student& other) const {
    return my_strcmp(rollNumber.c_str(), other.rollNumber.c_str()) > 0;
}

bool Student::operator==(const Student& other) const {
    return rollNumber == other.rollNumber;
}

// File I/O functions
MyString Student::toCSV() const {
    MyString result;
    result += rollNumber;
    result += ",";
    result += firstName;
    result += ",";
    result += lastName;
    result += ",";
    result += branchToString(branch);
    result += ",";
    result += levelToString(level);

    for (int i = 0; i < 5; i++) {
        result += ",";
        char markStr[12];
        int temp = marks[i];
        int pos = 0;
        if (temp == 0) {
            markStr[pos++] = '0';
        } else {
            while (temp > 0) {
                markStr[pos++] = '0' + (temp % 10);
                temp /= 10;
            }
            // Reverse
            for (int j = 0; j < pos/2; j++) {
                char swap = markStr[j];
                markStr[j] = markStr[pos-1-j];
                markStr[pos-1-j] = swap;
            }
        }
        markStr[pos] = '\0';
        result += markStr;
    }

    return result;
}

Student* Student::fromCSV(const MyString& csvLine) {
    int partCount = 0;
    MyString* parts = csvLine.split(',', partCount);

    if (partCount < 10) { // roll, fname, lname, branch, level, 5 marks
        delete[] parts;
        return nullptr;
    }

    try {
        MyString rollNum = parts[0].trim();
        MyString fName = parts[1].trim();
        MyString lName = parts[2].trim();
        Branch br = stringToBranch(parts[3].trim());
        StudentLevel lvl = stringToLevel(parts[4].trim());

        Student* student = nullptr;

        switch (lvl) {
            case BTECH:
                student = new BTechStudent(rollNum, fName, lName, br);
                break;
            case MTECH:
                student = new MTechStudent(rollNum, fName, lName, br);
                break;
            case PHD:
                student = new PhDStudent(rollNum, fName, lName, br);
                break;
        }

        if (student) {
            for (int i = 0; i < 5 && i + 5 < partCount; i++) {
                int mark = my_atoi(parts[i + 5].trim().c_str());
                student->setMarks(i, mark);
            }
        }

        delete[] parts;
        return student;

    } catch (...) {
        delete[] parts;
        return nullptr;
    }
}
// Static utility functions
MyString Student::levelToString(StudentLevel level) {
    switch (level) {
        case BTECH: return MyString("BTech");
        case MTECH: return MyString("MTech");
        case PHD: return MyString("PhD");
        default: return MyString("Unknown");
    }
}

MyString Student::branchToString(Branch branch) {
    switch (branch) {
        case CSE: return MyString("CSE");
        case ECE: return MyString("ECE");
        default: return MyString("Unknown");
    }
}

StudentLevel Student::stringToLevel(const MyString& levelStr) {
    if (levelStr == "BTech") return BTECH;
    if (levelStr == "MTech") return MTECH;
    if (levelStr == "PhD") return PHD;
    return BTECH; // default
}

Branch Student::stringToBranch(const MyString& branchStr) {
    if (branchStr == "CSE") return CSE;
    if (branchStr == "ECE") return ECE;
    return CSE; // default
}

// BTech Student implementation
BTechStudent::BTechStudent() : Student() {
    level = BTECH;
}

BTechStudent::BTechStudent(const MyString& roll, const MyString& fName, 
                          const MyString& lName, Branch br)
    : Student(roll, fName, lName, br, BTECH) {}

MyString BTechStudent::getStudentType() const {
    return MyString("BTech Student");
}

double BTechStudent::calculateGPA() const {
    int total = getTotalMarks();
    double percentage = (double)total / 500.0 * 100.0;

    // BTech GPA calculation (10-point scale)
    if (percentage >= 90) return 10.0;
    else if (percentage >= 80) return 9.0;
    else if (percentage >= 70) return 8.0;
    else if (percentage >= 60) return 7.0;
    else if (percentage >= 50) return 6.0;
    else if (percentage >= 40) return 5.0;
    else return 0.0;
}

void BTechStudent::displayInfo() const {
    print("Roll Number: ");
    rollNumber.println();
    print("Name: ");
    getFullName().println();
    print("Level: BTech, Branch: ");
    branchToString(branch).println();
    print("Total Marks: ");
    print_int(getTotalMarks());
    print("/500, GPA: ");
    print_int((int)(calculateGPA() * 10) / 10);
    println("");
}

Student* BTechStudent::clone() const {
    BTechStudent* cloned = new BTechStudent(rollNumber, firstName, lastName, branch);
    for (int i = 0; i < 5; i++) {
        cloned->marks[i] = marks[i];
        cloned->grades[i] = grades[i];
    }
    return cloned;
}

// MTech Student implementation
MTechStudent::MTechStudent() : Student() {
    level = MTECH;
}

MTechStudent::MTechStudent(const MyString& roll, const MyString& fName, 
                          const MyString& lName, Branch br)
    : Student(roll, fName, lName, br, MTECH) {}

MyString MTechStudent::getStudentType() const {
    return MyString("MTech Student");
}

double MTechStudent::calculateGPA() const {
    int total = getTotalMarks();
    double percentage = (double)total / 500.0 * 100.0;

    // MTech GPA calculation (slightly different scale)
    if (percentage >= 85) return 4.0;
    else if (percentage >= 75) return 3.5;
    else if (percentage >= 65) return 3.0;
    else if (percentage >= 55) return 2.5;
    else if (percentage >= 45) return 2.0;
    else return 0.0;
}

void MTechStudent::displayInfo() const {
    print("Roll Number: ");
    rollNumber.println();
    print("Name: ");
    getFullName().println();
    print("Level: MTech, Branch: ");
    branchToString(branch).println();
    print("Total Marks: ");
    print_int(getTotalMarks());
    print("/500, GPA: ");
    print_int((int)(calculateGPA() * 10) / 10);
    println("");
}

Student* MTechStudent::clone() const {
    MTechStudent* cloned = new MTechStudent(rollNumber, firstName, lastName, branch);
    for (int i = 0; i < 5; i++) {
        cloned->marks[i] = marks[i];
        cloned->grades[i] = grades[i];
    }
    return cloned;
}

// PhD Student implementation
PhDStudent::PhDStudent() : Student() {
    level = PHD;
}

PhDStudent::PhDStudent(const MyString& roll, const MyString& fName, 
                      const MyString& lName, Branch br)
    : Student(roll, fName, lName, br, PHD) {}

MyString PhDStudent::getStudentType() const {
    return MyString("PhD Student");
}

double PhDStudent::calculateGPA() const {
    int total = getTotalMarks();
    double percentage = (double)total / 500.0 * 100.0;

    // PhD GPA calculation (Pass/Fail primarily, but with grades)
    if (percentage >= 80) return 4.0;
    else if (percentage >= 70) return 3.0;
    else if (percentage >= 60) return 2.0;
    else return 0.0;
}

void PhDStudent::displayInfo() const {
    print("Roll Number: ");
    rollNumber.println();
    print("Name: ");
    getFullName().println();
    print("Level: PhD, Branch: ");
    branchToString(branch).println();
    print("Total Marks: ");
    print_int(getTotalMarks());
    print("/500, GPA: ");
    print_int((int)(calculateGPA() * 10) / 10);
    println("");
}

Student* PhDStudent::clone() const {
    PhDStudent* cloned = new PhDStudent(rollNumber, firstName, lastName, branch);
    for (int i = 0; i < 5; i++) {
        cloned->marks[i] = marks[i];
        cloned->grades[i] = grades[i];
    }
    return cloned;
}
// StudentDatabase implementation
StudentDatabase::StudentDatabase() : students(nullptr), count(0), capacity(0) {
    capacity = 10;
    students = (Student**)malloc(capacity * sizeof(Student*));
    if (students) {
        for (int i = 0; i < capacity; i++) {
            students[i] = nullptr;
        }
    }
}

StudentDatabase::~StudentDatabase() {
    clear();
    if (students) {
        free(students);
    }
}

void StudentDatabase::resize() {
    int newCapacity = capacity * 2;
    Student** newStudents = (Student**)malloc(newCapacity * sizeof(Student*));
    if (!newStudents) return;

    for (int i = 0; i < capacity; i++) {
        newStudents[i] = students[i];
    }
    for (int i = capacity; i < newCapacity; i++) {
        newStudents[i] = nullptr;
    }

    free(students);
    students = newStudents;
    capacity = newCapacity;
}

int StudentDatabase::findStudentIndex(const MyString& rollNumber) const {
    for (int i = 0; i < count; i++) {
        if (students[i] && students[i]->getRollNumber() == rollNumber) {
            return i;
        }
    }
    return -1;
}

// Operator overloading
StudentDatabase& StudentDatabase::operator+=(Student* student) {
    addStudent(student);
    return *this;
}

Student* StudentDatabase::operator[](const MyString& rollNumber) {
    return findStudent(rollNumber);
}

const Student* StudentDatabase::operator[](const MyString& rollNumber) const {
    int index = findStudentIndex(rollNumber);
    return (index >= 0) ? students[index] : nullptr;
}

void StudentDatabase::addStudent(Student* student) {
    if (!student) return;

    // Check for duplicate
    if (findStudentIndex(student->getRollNumber()) >= 0) {
        throw DuplicateStudentException("Student with this roll number already exists");
    }

    if (count >= capacity) {
        resize();
    }

    students[count] = student;
    count++;
}

bool StudentDatabase::removeStudent(const MyString& rollNumber) {
    int index = findStudentIndex(rollNumber);
    if (index < 0) {
        return false;
    }

    delete students[index];

    // Shift remaining students
    for (int i = index; i < count - 1; i++) {
        students[i] = students[i + 1];
    }

    count--;
    students[count] = nullptr;
    return true;
}

Student* StudentDatabase::findStudent(const MyString& rollNumber) {
    int index = findStudentIndex(rollNumber);
    return (index >= 0) ? students[index] : nullptr;
}

void StudentDatabase::modifyStudent(const MyString& rollNumber, const MyString& fName, 
                                   const MyString& lName, int* newMarks) {
    Student* student = findStudent(rollNumber);
    if (!student) {
        throw StudentNotFoundException("Student not found");
    }

    // Update name if provided
    if (!fName.empty() && !lName.empty()) {
        student->setName(fName, lName);
    }

    // Update marks if provided
    if (newMarks) {
        for (int i = 0; i < 5; i++) {
            if (newMarks[i] >= 0) { // -1 can mean "don't update this component"
                student->setMarks(i, newMarks[i]);
            }
        }
    }
}

void StudentDatabase::displayAllStudents() const {
    if (count == 0) {
        println("No students found in database.");
        return;
    }

    println("All Students:");
    println("=============");
    for (int i = 0; i < count; i++) {
        if (students[i]) {
            students[i]->displayInfo();
            println("---");
        }
    }
}
// File I/O operations
bool StudentDatabase::loadFromCSV(const MyString& filename) {
    if (!file_exists(filename.c_str())) {
        return false;
    }

    MyString content = read_file_content(filename.c_str());
    if (content.empty()) {
        return false;
    }

    // Clear existing data
    clear();

    // Parse CSV content line by line
    int lineCount = 0;
    MyString* lines = content.split('\n', lineCount);

    bool success = true;
    int loadedCount = 0;

    for (int i = 0; i < lineCount; i++) {
        MyString line = lines[i].trim();
        if (line.empty()) continue;

        try {
            Student* student = Student::fromCSV(line);
            if (student) {
                addStudent(student);
                loadedCount++;
            }
        } catch (...) {
            // Skip invalid lines
            success = false;
        }
    }

    delete[] lines;

    print("Loaded ");
    print_int(loadedCount);
    print(" students from ");
    filename.println();

    return loadedCount > 0;
}

bool StudentDatabase::saveToCSV(const MyString& filename) const {
    MyString content;

    // Add header
    content += "Roll Number,First Name,Last Name,Branch,Level,Component1,Component2,Component3,Component4,Component5\n";

    // Add student data
    for (int i = 0; i < count; i++) {
        if (students[i]) {
            content += students[i]->toCSV();
            content += "\n";
        }
    }

    bool result = write_file_content(filename.c_str(), content);

    if (result) {
        print("Saved ");
        print_int(count);
        print(" students to ");
        filename.println();
    }

    return result;
}

bool StudentDatabase::loadFromFile(const MyString& filename) {
    // For now, we'll treat this as CSV loading
    return loadFromCSV(filename);
}

bool StudentDatabase::saveToFile(const MyString& filename) const {
    // For now, we'll treat this as CSV saving
    return saveToCSV(filename);
}

// Sorting operations
void StudentDatabase::sortByName() {
    if (count <= 1) return;

    Trie trie;

    // Insert all names into trie
    for (int i = 0; i < count; i++) {
        if (students[i]) {
            trie.insert(students[i]->getFullName());
        }
    }

    // Get sorted names
    int nameCount = 0;
    MyString* sortedNames = trie.getAllNamesSorted(nameCount);

    if (!sortedNames) return;

    // Create new sorted array
    Student** sortedStudents = (Student**)malloc(count * sizeof(Student*));
    if (!sortedStudents) {
        delete[] sortedNames;
        return;
    }

    int sortedIndex = 0;
    for (int i = 0; i < nameCount && sortedIndex < count; i++) {
        // Find student with this name
        for (int j = 0; j < count; j++) {
            if (students[j] && students[j]->getFullName() == sortedNames[i]) {
                sortedStudents[sortedIndex] = students[j];
                students[j] = nullptr; // Mark as used
                sortedIndex++;
                break;
            }
        }
    }

    // Copy back to original array
    for (int i = 0; i < count; i++) {
        students[i] = sortedStudents[i];
    }

    free(sortedStudents);
    delete[] sortedNames;
}

void StudentDatabase::quickSortByRollNumber(int low, int high) {
    if (low < high) {
        int pi = partitionByRollNumber(low, high);
        quickSortByRollNumber(low, pi - 1);
        quickSortByRollNumber(pi + 1, high);
    }
}

int StudentDatabase::partitionByRollNumber(int low, int high) {
    MyString pivot = students[high]->getRollNumber();
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (students[j]->getRollNumber() < pivot) {
            i++;
            Student* temp = students[i];
            students[i] = students[j];
            students[j] = temp;
        }
    }

    Student* temp = students[i + 1];
    students[i + 1] = students[high];
    students[high] = temp;
    return i + 1;
}

void StudentDatabase::sortByRollNumber() {
    if (count > 1) {
        quickSortByRollNumber(0, count - 1);
    }
}

void StudentDatabase::quickSortByTotalMarks(int low, int high) {
    if (low < high) {
        int pi = partitionByTotalMarks(low, high);
        quickSortByTotalMarks(low, pi - 1);
        quickSortByTotalMarks(pi + 1, high);
    }
}

int StudentDatabase::partitionByTotalMarks(int low, int high) {
    int pivot = students[high]->getTotalMarks();
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (students[j]->getTotalMarks() > pivot) { // Descending order
            i++;
            Student* temp = students[i];
            students[i] = students[j];
            students[j] = temp;
        }
    }

    Student* temp = students[i + 1];
    students[i + 1] = students[high];
    students[high] = temp;
    return i + 1;
}

void StudentDatabase::sortByTotalMarks() {
    if (count > 1) {
        quickSortByTotalMarks(0, count - 1);
    }
}

int StudentDatabase::getStudentCount() const {
    return count;
}

bool StudentDatabase::isEmpty() const {
    return count == 0;
}

void StudentDatabase::clear() {
    for (int i = 0; i < count; i++) {
        if (students[i]) {
            delete students[i];
            students[i] = nullptr;
        }
    }
    count = 0;
}