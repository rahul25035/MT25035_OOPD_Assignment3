#ifndef UTILS_H
#define UTILS_H

// Define size_t without using standard library
typedef unsigned long size_t;
typedef long ssize_t;

// System call declarations - minimal required for I/O
extern "C" {
    ssize_t write(int fd, const void* buf, size_t count);
    ssize_t read(int fd, void* buf, size_t count);
    int open(const char* pathname, int flags, ...);
    int close(int fd);
    void* malloc(size_t size);
    void free(void* ptr);
    void exit(int status);
}

#define STDOUT_FILENO 1
#define STDIN_FILENO 0
#define O_RDONLY 0
#define O_WRONLY 1
#define O_CREAT 64
#define O_TRUNC 512
#define O_RDWR 2

// Custom string utility functions
size_t my_strlen(const char* str);
char* my_strcpy(char* dest, const char* src);
int my_strcmp(const char* str1, const char* str2);
char* my_strcat(char* dest, const char* src);
bool is_alpha(char c);
bool is_digit(char c);
bool is_alnum(char c);
char to_lower(char c);
char to_upper(char c);

// Custom String class - completely avoiding standard library
class MyString {
private:
    char* data;
    size_t length;
    size_t capacity;

    void resize(size_t new_capacity);

public:
    MyString();
    MyString(const char* str);
    MyString(const MyString& other);
    ~MyString();

    MyString& operator=(const MyString& other);
    MyString& operator=(const char* str);
    MyString operator+(const MyString& other) const;
    MyString& operator+=(const MyString& other);
    MyString& operator+=(char c);

    bool operator==(const MyString& other) const;
    bool operator!=(const MyString& other) const;
    bool operator<(const MyString& other) const;
    bool operator>(const MyString& other) const;

    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    const char* c_str() const;
    size_t size() const;
    bool empty() const;
    void clear();

    void append(char c);
    void append(const char* str);
    MyString substr(size_t start, size_t len) const;

    // String parsing utilities for CSV
    MyString* split(char delimiter, int& count) const;
    MyString trim() const;

    // For input/output without iostream
    void print() const;
    void println() const;
};

// Input/Output functions without iostream
void print(const char* str);
void println(const char* str);
void print_int(int num);
void println_int(int num);
void print_char(char c);
int read_int();
MyString read_string();
MyString read_line();

// File operations
int my_atoi(const char* str);
bool file_exists(const char* filename);
MyString read_file_content(const char* filename);
bool write_file_content(const char* filename, const MyString& content);

#endif