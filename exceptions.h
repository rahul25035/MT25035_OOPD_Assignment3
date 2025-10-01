#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include "utils.h"

// Base exception class
class BaseException {
protected:
    MyString message;
    
public:
    BaseException(const MyString& msg);
    virtual ~BaseException();
    virtual const MyString& what() const;
};

// Buffer overflow exception
class BufferOverflowException : public BaseException {
public:
    BufferOverflowException();
    BufferOverflowException(const MyString& msg);
};

// No second name exception
class NoSecondNameException : public BaseException {
public:
    NoSecondNameException();
    NoSecondNameException(const MyString& msg);
};

// Invalid name exception (numbers or special characters in name)
class InvalidNameException : public BaseException {
public:
    InvalidNameException();
    InvalidNameException(const MyString& msg);
};

// Unrecognized character in roll number exception
class InvalidRollNumberException : public BaseException {
public:
    InvalidRollNumberException();
    InvalidRollNumberException(const MyString& msg);
};

// Invalid marks exception
class InvalidMarksException : public BaseException {
public:
    InvalidMarksException();
    InvalidMarksException(const MyString& msg);
};

// Student not found exception
class StudentNotFoundException : public BaseException {
public:
    StudentNotFoundException();
    StudentNotFoundException(const MyString& msg);
};

// Duplicate student exception
class DuplicateStudentException : public BaseException {
public:
    DuplicateStudentException();
    DuplicateStudentException(const MyString& msg);
};

#endif