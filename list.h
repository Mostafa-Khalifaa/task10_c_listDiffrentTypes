#ifndef LIST_H
#define LIST_H

#include <iostream>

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

// ===== Element Type =====
enum ElementType {
    TYPE_EMPTY,
    TYPE_INT,
    TYPE_DOUBLE,
    TYPE_CHAR,
    TYPE_STRING,
    TYPE_BOOL   // <-- ADDED
};

class Element {
public:
    ElementType type;
    int intValue;
    double doubleValue;
    char charValue;
    MyString stringValue;
    int boolValue;   // 0 = false, 1 = true   <-- ADDED

    Element();
};

// ===== List Class =====
class List {
private:
    Element* data;
    int size;
    int capacity;

    void resize();
    bool isDigit(char c) const;
    bool isWhitespace(char c) const;

    int stringToInt(const char* str) const;
    double stringToDouble(const char* str) const;

    // NEW FOR BOOLEAN
    bool isBoolean(const char* str) const;
    int stringToBool(const char* str) const;

    bool isInteger(const char* str) const;
    bool isDouble(const char* str) const;
    int stringLength(const char* str) const;

public:
    List();
    List(int cap);
    List(const List& other);
    ~List();
    List& operator=(const List& other);

    void appendAuto(const char* input);
    void append(int value);
    void append(double value);
    void append(char value);
    void append(const char* value);
    void append(bool value);  // <-- ADDED

    int getSize() const;
    bool isEmpty() const;

    const char* getTypeName(int index) const;
    void printElement(int index) const;
    void printAll() const;

    void clear();
};

#endif
