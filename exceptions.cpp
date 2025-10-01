#include "exceptions.h"

// Base exception implementation
BaseException::BaseException(const MyString& msg) : message(msg) {}

BaseException::~BaseException() {}

const MyString& BaseException::what() const {
    return message;
}

// Buffer overflow exception
BufferOverflowException::BufferOverflowException() 
    : BaseException("Buffer overflow detected - input too long") {}

BufferOverflowException::BufferOverflowException(const MyString& msg) 
    : BaseException(msg) {}

// No second name exception
NoSecondNameException::NoSecondNameException() 
    : BaseException("No second name provided - last name is required") {}

NoSecondNameException::NoSecondNameException(const MyString& msg) 
    : BaseException(msg) {}

// Invalid name exception
InvalidNameException::InvalidNameException() 
    : BaseException("Invalid characters in name - only letters, spaces, apostrophes, and hyphens allowed") {}

InvalidNameException::InvalidNameException(const MyString& msg) 
    : BaseException(msg) {}

// Invalid roll number exception
InvalidRollNumberException::InvalidRollNumberException() 
    : BaseException("Invalid characters in roll number - only alphanumeric characters allowed") {}

InvalidRollNumberException::InvalidRollNumberException(const MyString& msg) 
    : BaseException(msg) {}

// Invalid marks exception
InvalidMarksException::InvalidMarksException() 
    : BaseException("Invalid marks - marks must be between 0 and 100") {}

InvalidMarksException::InvalidMarksException(const MyString& msg) 
    : BaseException(msg) {}

// Student not found exception
StudentNotFoundException::StudentNotFoundException() 
    : BaseException("Student not found with the given roll number") {}

StudentNotFoundException::StudentNotFoundException(const MyString& msg) 
    : BaseException(msg) {}

// Duplicate student exception
DuplicateStudentException::DuplicateStudentException() 
    : BaseException("Student with this roll number already exists") {}

DuplicateStudentException::DuplicateStudentException(const MyString& msg) 
    : BaseException(msg) {}