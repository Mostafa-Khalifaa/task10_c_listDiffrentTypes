#include "list.h"

// ================= MyString =================

MyString::MyString() {
    length = 0;
    data = new char[1];
    data[0] = '\0';
}

MyString::MyString(const char* str) {
    if (!str) {
        length = 0;
        data = new char[1];
        data[0] = '\0';
        return;
    }

    length = 0;
    while (str[length] != '\0') length++;

    data = new char[length + 1];

    for (int i = 0; i < length; i++) data[i] = str[i];

    data[length] = '\0';
}

MyString::MyString(const MyString& other) {
    length = other.length;
    data = new char[length + 1];

    for (int i = 0; i < length; i++) data[i] = other.data[i];

    data[length] = '\0';
}

MyString::~MyString() {
    delete[] data;
}

MyString& MyString::operator=(const MyString& other) {
    if (this != &other) {
        delete[] data;
        length = other.length;
        data = new char[length + 1];

        for (int i = 0; i < length; i++) data[i] = other.data[i];

        data[length] = '\0';
    }
    return *this;
}

int MyString::size() const {
    return length;
}

char MyString::operator[](int index) const {
    return data[index];
}

const char* MyString::c_str() const {
    return data;
}

// =============== Element ===============

Element::Element() : type(TYPE_EMPTY), intValue(0), doubleValue(0.0), charValue('\0'), boolValue(0) {}

// =============== List Private ===============

void List::resize() {
    capacity *= 2;
    Element* newData = new Element[capacity];

    for (int i = 0; i < size; i++) newData[i] = data[i];

    delete[] data;
    data = newData;
}

bool List::isDigit(char c) const {
    return c >= '0' && c <= '9';
}

int List::stringLength(const char* str) const {
    int len = 0;
    while (str[len] != '\0') len++;
    return len;
}

// Integer detection
bool List::isInteger(const char* str) const {
    int i = 0;
    if (str[0] == '-' || str[0] == '+') i = 1;

    if (str[i] == '\0') return false;

    while (str[i]) {
        if (!isDigit(str[i])) return false;
        i++;
    }
    return true;
}

bool List::isDouble(const char* str) const {
    bool decimalFound = false;
    int i = 0;

    if (str[0] == '-' || str[0] == '+') i = 1;

    while (str[i]) {
        if (str[i] == '.') {
            if (decimalFound) return false;
            decimalFound = true;
        }
        else if (!isDigit(str[i])) return false;

        i++;
    }

    return decimalFound;
}

// Convert to int
int List::stringToInt(const char* str) const {
    int sign = 1, i = 0;
    if (str[0] == '-') { sign = -1; i = 1; }

    int result = 0;
    while (str[i]) {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return sign * result;
}

// Convert to double
double List::stringToDouble(const char* str) const {
    double result = 0, fraction = 0;
    int sign = 1, i = 0, decCount = 0;
    bool afterDec = false;

    if (str[0] == '-') { sign = -1; i = 1; }

    while (str[i]) {
        if (str[i] == '.') afterDec = true;
        else if (isDigit(str[i])) {
            if (!afterDec) result = result * 10 + (str[i] - '0');
            else {
                fraction = fraction * 10 + (str[i] - '0');
                decCount++;
            }
        }
        i++;
    }

    while (decCount--) fraction /= 10.0;

    return sign * (result + fraction);
}

// ---------------- BOOLEAN DETECTION ----------------

bool List::isBoolean(const char* str) const {
    // Convert manually to lowercase
    char temp[10];
    int i = 0;
    while (str[i] && i < 9) {
        char c = str[i];
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
        temp[i] = c;
        i++;
    }
    temp[i] = '\0';

    // Check
    if ((temp[0] == 't' && temp[1] == 'r') ||  // true
        (temp[0] == 'f' && temp[1] == 'a') ||  // false
        (temp[0] == '1' && temp[1] == '\0') ||
        (temp[0] == '0' && temp[1] == '\0'))
        return true;

    return false;
}

int List::stringToBool(const char* str) const {
    // Lowercase manually
    char c = str[0];
    if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';

    if (c == 't' || c == '1') return 1;
    return 0;
}

// ================ List Public ================

List::List() : size(0), capacity(5) {
    data = new Element[capacity];
}

List::List(int cap) : size(0) {
    capacity = (cap > 0 ? cap : 5);
    data = new Element[capacity];
}

List::List(const List& other) {
    size = other.size;
    capacity = other.capacity;
    data = new Element[capacity];

    for (int i = 0; i < size; i++) data[i] = other.data[i];
}

List::~List() {
    delete[] data;
}

List& List::operator=(const List& other) {
    if (this != &other) {
        delete[] data;

        size = other.size;
        capacity = other.capacity;
        data = new Element[capacity];

        for (int i = 0; i < size; i++) data[i] = other.data[i];
    }
    return *this;
}

void List::appendAuto(const char* input) {
    if (size >= capacity) resize();

    if (isBoolean(input)) {
        data[size].type = TYPE_BOOL;
        data[size].boolValue = stringToBool(input);
    }
    else if (isInteger(input)) {
        data[size].type = TYPE_INT;
        data[size].intValue = stringToInt(input);
    }
    else if (isDouble(input)) {
        data[size].type = TYPE_DOUBLE;
        data[size].doubleValue = stringToDouble(input);
    }
    else if (stringLength(input) == 1 && !isDigit(input[0])) {
        data[size].type = TYPE_CHAR;
        data[size].charValue = input[0];
    }
    else {
        data[size].type = TYPE_STRING;
        data[size].stringValue = MyString(input);
    }

    size++;
}

void List::append(int value) {
    if (size >= capacity) resize();
    data[size].type = TYPE_INT;
    data[size].intValue = value;
    size++;
}

void List::append(double value) {
    if (size >= capacity) resize();
    data[size].type = TYPE_DOUBLE;
    data[size].doubleValue = value;
    size++;
}

void List::append(char value) {
    if (size >= capacity) resize();
    data[size].type = TYPE_CHAR;
    data[size].charValue = value;
    size++;
}

void List::append(const char* value) {
    if (size >= capacity) resize();
    data[size].type = TYPE_STRING;
    data[size].stringValue = MyString(value);
    size++;
}

void List::append(bool value) {
    if (size >= capacity) resize();
    data[size].type = TYPE_BOOL;
    data[size].boolValue = (value ? 1 : 0);
    size++;
}

int List::getSize() const {
    return size;
}

bool List::isEmpty() const {
    return size == 0;
}

const char* List::getTypeName(int index) const {
    switch (data[index].type) {
        case TYPE_INT: return "int";
        case TYPE_DOUBLE: return "double";
        case TYPE_CHAR: return "char";
        case TYPE_STRING: return "string";
        case TYPE_BOOL: return "bool";
        default: return "empty";
    }
}

void List::printElement(int index) const {
    std::cout << "Index " << index << ": ";

    switch (data[index].type) {
        case TYPE_INT:
            std::cout << data[index].intValue << " (int)";
            break;
        case TYPE_DOUBLE:
            std::cout << data[index].doubleValue << " (double)";
            break;
        case TYPE_CHAR:
            std::cout << "'" << data[index].charValue << "' (char)";
            break;
        case TYPE_STRING:
            std::cout << "\"" << data[index].stringValue.c_str() << "\" (string)";
            break;
        case TYPE_BOOL:
            std::cout << (data[index].boolValue ? "true" : "false") << " (bool)";
            break;
        default:
            std::cout << "empty";
    }
    std::cout << std::endl;
}

void List::printAll() const {
    for (int i = 0; i < size; i++) printElement(i);
}

void List::clear() {
    size = 0;
}
