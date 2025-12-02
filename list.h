#ifndef LIST_H_INCLUDED
#define LIST_H_INCLUDED

#include <iostream>

// Enum to track data types
enum DataType {
    TYPE_INT,
    TYPE_DOUBLE,
    TYPE_CHAR,
    TYPE_STRING,
    TYPE_EMPTY
};

// Our own String class
class MyString {
private:
    char* data;
    int length;

public:
    MyString();
    MyString(const char* str);
    MyString(const MyString& other);
    ~MyString();
    MyString& operator=(const MyString& other);
    int size() const;
    char operator[](int index) const;
    const char* c_str() const;
};

// Structure to hold any data type
struct Element {
    DataType type;
    union {
        int intValue;
        double doubleValue;
        char charValue;
    };
    MyString stringValue;

    Element();
};

class List {
private:
    Element* data;
    int capacity;
    int size;

    // Helper functions
    void resize();
    bool isDigit(char c) const;
    bool isWhitespace(char c) const;
    int stringToInt(const char* str) const;
    double stringToDouble(const char* str) const;
    bool isInteger(const char* str) const;
    bool isDouble(const char* str) const;
    int stringLength(const char* str) const;

public:
    // Constructors
    List();
    List(int cap);
    List(const List& other);

    // Destructor
    ~List();

    // Assignment operator
    List& operator=(const List& other);

    // Auto-detect append
    void appendAuto(const char* input);

    // Manual append methods
    void append(int value);
    void append(double value);
    void append(char value);
    void append(const char* value);

    // List operations
    int getSize() const;
    bool isEmpty() const;
    const char* getTypeName(int index) const;
    void printElement(int index) const;
    void printAll() const;
    void clear();
};

#endif // LIST_H_INCLUDED
