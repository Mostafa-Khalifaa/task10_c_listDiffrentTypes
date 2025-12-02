
#include "list.h"


// Default constructor
MyString::MyString() {
    length = 0;
    data = new char[1];
    data[0] = '\0';
}

// Constructor
MyString::MyString(const char* str) {
    if (str == nullptr) {
        length = 0;
        data = new char[1];
        data[0] = '\0';
    } else {
        // Calculate length
        length = 0;
        while (str[length] != '\0') {
            length++;
        }
        data = new char[length + 1];
        // Copy
        for (int i = 0; i < length; i++) {
            data[i] = str[i];
        }
        data[length] = '\0';
    }
}

// Copy constructor
MyString::MyString(const MyString& other) {
    length = other.length;
    data = new char[length + 1];
    for (int i = 0; i < length; i++) {
        data[i] = other.data[i];
    }
    data[length] = '\0';
}

MyString::~MyString() {
    delete[] data;
}

// Assignment operator
MyString& MyString::operator=(const MyString& other) {
    if (this != &other) {
        delete[] data;
        length = other.length;
        data = new char[length + 1];
        for (int i = 0; i < length; i++) {
            data[i] = other.data[i];
        }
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

Element::Element() : type(TYPE_EMPTY), intValue(0) {}

//List Private Helper Functions
// Double the capacity when list is full
void List::resize() {
    capacity *= 2;
    Element* newData = new Element[capacity];
    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
}

// Check if character is a digit (0-9)
bool List::isDigit(char c) const {
    return c >= '0' && c <= '9';
}

// Check if character is whitespace
bool List::isWhitespace(char c) const {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

// Convert string to integer manually
int List::stringToInt(const char* str) const {
    int result = 0;
    int sign = 1;
    int i = 0;

    if (str[0] == '-') {
        sign = -1;
        i = 1;
    } else if (str[0] == '+') {
        i = 1;
    }

    while (str[i] != '\0') {
        result = result * 10 + (str[i] - '0');
        i++;
    }

    return result * sign;
}

// Convert string to double manually
double List::stringToDouble(const char* str) const {
    double result = 0.0;
    double fraction = 0.0;
    int sign = 1;
    int i = 0;
    bool afterDecimal = false;
    int decimalPlaces = 0;

    if (str[0] == '-') {
        sign = -1;
        i = 1;
    } else if (str[0] == '+') {
        i = 1;
    }

    while (str[i] != '\0') {
        if (str[i] == '.') {
            afterDecimal = true;
        } else if (isDigit(str[i])) {
            if (afterDecimal) {
                fraction = fraction * 10 + (str[i] - '0');
                decimalPlaces++;
            } else {
                result = result * 10 + (str[i] - '0');
            }
        }
        i++;
    }

    // Add fractional part
    for (int j = 0; j < decimalPlaces; j++) {
        fraction /= 10.0;
    }
    result += fraction;

    return result * sign;
}

// Check if string represents an integer
bool List::isInteger(const char* str) const {
    if (str[0] == '\0') return false;

    int i = 0;
    if (str[0] == '-' || str[0] == '+') {
        if (str[1] == '\0') return false;
        i = 1;
    }

    while (str[i] != '\0') {
        if (!isDigit(str[i])) return false;
        i++;
    }
    return true;
}

// Check if string represents a double
bool List::isDouble(const char* str) const {
    if (str[0] == '\0') return false;

    bool hasDecimal = false;
    int i = 0;

    if (str[0] == '-' || str[0] == '+') {
        if (str[1] == '\0') return false;
        i = 1;
    }

    while (str[i] != '\0') {
        if (str[i] == '.') {
            if (hasDecimal) return false;  // Multiple decimal points
            hasDecimal = true;
        } else if (!isDigit(str[i])) {
            return false;
        }
        i++;
    }

    return hasDecimal;  // Must have decimal point
}

// Calculate string length
int List::stringLength(const char* str) const {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// List Public Functions

// Default constructor
List::List() {
    capacity = 5;
    size = 0;
    data = new Element[capacity];
}

// Constructor with initial capacity
List::List(int cap) {
    capacity = cap > 0 ? cap : 5;
    size = 0;
    data = new Element[capacity];
}

// Copy constructor
List::List(const List& other) {
    capacity = other.capacity;
    size = other.size;
    data = new Element[capacity];
    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }
}

// Destructor
List::~List() {
    delete[] data;
}

// Assignment operator
List& List::operator=(const List& other) {
    if (this != &other) {
        delete[] data;
        capacity = other.capacity;
        size = other.size;
        data = new Element[capacity];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }
    return *this;
}

// Auto-detect data type and append
// Detects: int, double, char, or string
void List::appendAuto(const char* input) {
    if (size >= capacity) {
        resize();
    }

    int len = stringLength(input);

    // Check if it's a single character (not a number)
    if (len == 1 && !isDigit(input[0])) {
        data[size].type = TYPE_CHAR;
        data[size].charValue = input[0];
    }
    // Check if it's an integer
    else if (isInteger(input)) {
        data[size].type = TYPE_INT;
        data[size].intValue = stringToInt(input);
    }
    // Check if it's a double
    else if (isDouble(input)) {
        data[size].type = TYPE_DOUBLE;
        data[size].doubleValue = stringToDouble(input);
    }
    // Otherwise it's a string
    else {
        data[size].type = TYPE_STRING;
        data[size].stringValue = MyString(input);
    }

    size++;
}

// Append integer value
void List::append(int value) {
    if (size >= capacity) resize();
    data[size].type = TYPE_INT;
    data[size].intValue = value;
    size++;
}

// Append double value
void List::append(double value) {
    if (size >= capacity) resize();
    data[size].type = TYPE_DOUBLE;
    data[size].doubleValue = value;
    size++;
}

// Append char value
void List::append(char value) {
    if (size >= capacity) resize();
    data[size].type = TYPE_CHAR;
    data[size].charValue = value;
    size++;
}

// Append string value
void List::append(const char* value) {
    if (size >= capacity) resize();
    data[size].type = TYPE_STRING;
    data[size].stringValue = MyString(value);
    size++;
}

// Get current size of list
int List::getSize() const {
    return size;
}

// Check if list is empty
bool List::isEmpty() const {
    return size == 0;
}

// Get type name as string
const char* List::getTypeName(int index) const {
    if (index < 0 || index >= size) {
        return "Invalid";
    }
    switch (data[index].type) {
        case TYPE_INT: return "int";
        case TYPE_DOUBLE: return "double";
        case TYPE_CHAR: return "char";
        case TYPE_STRING: return "string";
        case TYPE_EMPTY: return "empty";
        default: return "unknown";
    }
}

// Print single element with its type
void List::printElement(int index) const {
    if (index < 0 || index >= size) {
        std::cout << "Error: Index out of bounds!" << std::endl;
        return;
    }

    std::cout << "Index " << index << ": ";

    switch (data[index].type) {
        case TYPE_INT:
            std::cout << data[index].intValue << " (type: int)";
            break;
        case TYPE_DOUBLE:
            std::cout << data[index].doubleValue << " (type: double)";
            break;
        case TYPE_CHAR:
            std::cout << "'" << data[index].charValue << "' (type: char)";
            break;
        case TYPE_STRING:
            std::cout << "\"" << data[index].stringValue.c_str() << "\" (type: string)";
            break;
        case TYPE_EMPTY:
            std::cout << "empty (type: empty)";
            break;
    }
    std::cout << std::endl;
}

// Print all elements with their types
void List::printAll() const {
    std::cout << "List contents (" << size << " elements):" << std::endl;
    for (int i = 0; i < size; i++) {
        printElement(i);
    }
}

// Clear all elements
void List::clear() {
    size = 0;
}
