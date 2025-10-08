#include "utils.h"

// String utility functions
size_t my_strlen(const char* str) {
    if (!str) return 0;
    size_t len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

char* my_strcpy(char* dest, const char* src) {
    if (!dest || !src) return dest;
    size_t i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
}

int my_strcmp(const char* str1, const char* str2) {
    if (!str1 || !str2) return 0;
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }
    return *str1 - *str2;
}

char* my_strcat(char* dest, const char* src) {
    if (!dest || !src) return dest;
    char* ptr = dest + my_strlen(dest);
    while (*src != '\0') {
        *ptr++ = *src++;
    }
    *ptr = '\0';
    return dest;
}

bool is_alpha(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

bool is_alnum(char c) {
    return is_alpha(c) || is_digit(c);
}

char to_lower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + 32;
    }
    return c;
}

char to_upper(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 32;
    }
    return c;
}

// MyString implementation
void MyString::resize(size_t new_capacity) {
    if (new_capacity <= capacity) return;

    char* new_data = (char*)malloc(new_capacity);
    if (!new_data) return;

    if (data) {
        my_strcpy(new_data, data);
        free(data);
    } else {
        new_data[0] = '\0';
    }

    data = new_data;
    capacity = new_capacity;
}

MyString::MyString() : data(nullptr), length(0), capacity(0) {
    data = (char*)malloc(1);
    if (data) {
        data[0] = '\0';
        capacity = 1;
    }
}

MyString::MyString(const char* str) : data(nullptr), length(0), capacity(0) {
    if (str) {
        length = my_strlen(str);
        capacity = length + 1;
        data = (char*)malloc(capacity);
        if (data) {
            my_strcpy(data, str);
        }
    } else {
        data = (char*)malloc(1);
        if (data) {
            data[0] = '\0';
            capacity = 1;
        }
    }
}

MyString::MyString(const MyString& other) : data(nullptr), length(other.length), capacity(other.capacity) {
    data = (char*)malloc(capacity);
    if (data && other.data) {
        my_strcpy(data, other.data);
    }
}

MyString::~MyString() {
    if (data) {
        free(data);
    }
}

MyString& MyString::operator=(const MyString& other) {
    if (this != &other) {
        free(data);
        length = other.length;
        capacity = other.capacity;
        data = (char*)malloc(capacity);
        if (data && other.data) {
            my_strcpy(data, other.data);
        }
    }
    return *this;
}

MyString& MyString::operator=(const char* str) {
    if (str) {
        size_t new_length = my_strlen(str);
        if (new_length + 1 > capacity) {
            free(data);
            capacity = new_length + 1;
            data = (char*)malloc(capacity);
        }
        if (data) {
            length = new_length;
            my_strcpy(data, str);
        }
    } else {
        if (data) {
            data[0] = '\0';
            length = 0;
        }
    }
    return *this;
}

MyString MyString::operator+(const MyString& other) const {
    MyString result;
    result.length = length + other.length;
    result.capacity = result.length + 1;
    result.data = (char*)malloc(result.capacity);

    if (result.data) {
        if (data) {
            my_strcpy(result.data, data);
        } else {
            result.data[0] = '\0';
        }
        if (other.data) {
            my_strcat(result.data, other.data);
        }
    }
    return result;
}

MyString& MyString::operator+=(const MyString& other) {
    if (other.data) {
        size_t new_length = length + other.length;
        if (new_length + 1 > capacity) {
            resize(new_length + 1);
        }
        if (data) {
            my_strcat(data, other.data);
            length = new_length;
        }
    }
    return *this;
}

MyString& MyString::operator+=(char c) {
    if (length + 2 > capacity) {
        resize(length + 2);
    }
    if (data) {
        data[length] = c;
        data[length + 1] = '\0';
        length++;
    }
    return *this;
}

bool MyString::operator==(const MyString& other) const {
    if (length != other.length) return false;
    return my_strcmp(data ? data : "", other.data ? other.data : "") == 0;
}

bool MyString::operator!=(const MyString& other) const {
    return !(*this == other);
}

bool MyString::operator<(const MyString& other) const {
    return my_strcmp(data ? data : "", other.data ? other.data : "") < 0;
}

bool MyString::operator>(const MyString& other) const {
    return my_strcmp(data ? data : "", other.data ? other.data : "") > 0;
}

char& MyString::operator[](size_t index) {
    if (index >= length && data) {
        return data[length]; // Return null terminator for out of bounds
    }
    return data[index];
}

const char& MyString::operator[](size_t index) const {
    if (index >= length && data) {
        return data[length]; // Return null terminator for out of bounds
    }
    return data[index];
}

const char* MyString::c_str() const {
    return data ? data : "";
}

size_t MyString::size() const {
    return length;
}

bool MyString::empty() const {
    return length == 0;
}

void MyString::clear() {
    if (data) {
        data[0] = '\0';
        length = 0;
    }
}

void MyString::append(char c) {
    *this += c;
}

void MyString::append(const char* str) {
    if (str) {
        MyString temp(str);
        *this += temp;
    }
}

MyString MyString::substr(size_t start, size_t len) const {
    if (start >= length) return MyString();

    size_t actual_len = len;
    if (start + len > length) {
        actual_len = length - start;
    }

    char* temp = (char*)malloc(actual_len + 1);
    if (!temp) return MyString();

    for (size_t i = 0; i < actual_len; i++) {
        temp[i] = data[start + i];
    }
    temp[actual_len] = '\0';

    MyString result(temp);
    free(temp);
    return result;
}

// String parsing utilities for CSV
MyString* MyString::split(char delimiter, int& count) const {
    count = 0;
    if (!data) return nullptr;

    // First pass: count delimiters
    for (size_t i = 0; i < length; i++) {
        if (data[i] == delimiter) count++;
    }
    count++; // One more part than delimiters

    MyString* result = new MyString[count];
    int currentIndex = 0;
    size_t start = 0;

    for (size_t i = 0; i <= length; i++) {
        if (i == length || data[i] == delimiter) {
            if (i > start) {
                result[currentIndex] = substr(start, i - start);
            } else {
                result[currentIndex] = MyString("");
            }
            currentIndex++;
            start = i + 1;
        }
    }

    return result;
}

MyString MyString::trim() const {
    if (!data || length == 0) return MyString();

    size_t start = 0;
    size_t end = length - 1;

    // Find start
    while (start < length && (data[start] == ' ' || data[start] == '\t' || data[start] == '\n' || data[start] == '\r')) {
        start++;
    }

    // Find end
    while (end > start && (data[end] == ' ' || data[end] == '\t' || data[end] == '\n' || data[end] == '\r')) {
        end--;
    }

    if (start > end) return MyString();

    return substr(start, end - start + 1);
}

void MyString::print() const {
    if (data) {
        write(STDOUT_FILENO, data, length);
    }
}

void MyString::println() const {
    print();
    write(STDOUT_FILENO, "\n", 1);
}

// Input/Output functions
void print(const char* str) {
    if (str) {
        write(STDOUT_FILENO, str, my_strlen(str));
    }
}

void println(const char* str) {
    print(str);
    write(STDOUT_FILENO, "\n", 1);
}

void print_int(int num) {
    char buffer[32];
    int i = 0;
    bool negative = false;

    if (num == 0) {
        write(STDOUT_FILENO, "0", 1);
        return;
    }

    if (num < 0) {
        negative = true;
        num = -num;
    }

    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }

    if (negative) {
        buffer[i++] = '-';
    }

    // Reverse the string
    for (int j = 0; j < i / 2; j++) {
        char temp = buffer[j];
        buffer[j] = buffer[i - 1 - j];
        buffer[i - 1 - j] = temp;
    }

    write(STDOUT_FILENO, buffer, i);
}

void println_int(int num) {
    print_int(num);
    write(STDOUT_FILENO, "\n", 1);
}

void print_char(char c) {
    write(STDOUT_FILENO, &c, 1);
}

int read_int() {
    char buffer[32];
    ssize_t bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) return 0;

    buffer[bytes_read] = '\0';

    int result = 0;
    int i = 0;
    bool negative = false;

    // Skip whitespace
    while (buffer[i] == ' ' || buffer[i] == '\t' || buffer[i] == '\n') {
        i++;
    }

    if (buffer[i] == '-') {
        negative = true;
        i++;
    }

    while (is_digit(buffer[i])) {
        result = result * 10 + (buffer[i] - '0');
        i++;
    }

    return negative ? -result : result;
}

MyString read_string() {
    char buffer[256];
    ssize_t bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) return MyString();

    buffer[bytes_read] = '\0';

    // Remove newline if present
    if (bytes_read > 0 && buffer[bytes_read - 1] == '\n') {
        buffer[bytes_read - 1] = '\0';
    }

    return MyString(buffer);
}

MyString read_line() {
    return read_string();
}

// File operations
int my_atoi(const char* str) {
    if (!str) return 0;

    int result = 0;
    int sign = 1;
    int i = 0;

    // Skip whitespace
    while (str[i] == ' ') i++;

    // Check sign
    if (str[i] == '-') {
        sign = -1;
        i++;
    } else if (str[i] == '+') {
        i++;
    }

    // Convert
    while (str[i] && is_digit(str[i])) {
        result = result * 10 + (str[i] - '0');
        i++;
    }

    return result * sign;
}

bool file_exists(const char* filename) {
    int fd = open(filename, O_RDONLY);
    if (fd >= 0) {
        close(fd);
        return true;
    }
    return false;
}

MyString read_file_content(const char* filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        return MyString();
    }

    MyString content;
    char buffer[1024];
    ssize_t bytes_read;

    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        for (ssize_t i = 0; i < bytes_read; i++) {
            content += buffer[i];
        }
    }

    close(fd);
    return content;
}

bool write_file_content(const char* filename, const MyString& content) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        return false;
    }

    const char* data = content.c_str();
    size_t len = content.size();
    ssize_t written = write(fd, data, len);

    close(fd);
    return written == (ssize_t)len;
}