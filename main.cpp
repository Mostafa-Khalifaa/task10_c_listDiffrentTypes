#include "list.h"
#include <iostream>

int main() {
    int listSize;

    std::cout << "Enter size of list: ";
    std::cin >> listSize;
    std::cin.ignore();

    List myList(listSize);

    std::cout << "Enter " << listSize << " values:\n";

    for (int i = 0; i < listSize; i++) {
        char input[1000];

        std::cout << "Value " << (i + 1) << ": ";
        std::cin.getline(input, 1000);

        myList.appendAuto(input);
    }

    std::cout << "\n=== List Contents ===\n";
    myList.printAll();

    return 0;
}
