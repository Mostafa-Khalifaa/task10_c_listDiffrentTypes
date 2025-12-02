
#include "list.h"

int main() {
    int listSize;
    std::cout << "Enter size of list: ";
    std::cin >> listSize;
    std::cin.ignore();

    List myList(listSize);

    std::cout << "Enter " << listSize << " values:" << std::endl;

    for (int i = 0; i < listSize; i++) {
        char input[1000];
        std::cout << "Value " << (i + 1) << ": ";
        std::cin.getline(input, 1000);
        myList.appendAuto(input);
    }

    std::cout << "\n=== Your List with Data Types ===" << std::endl;
    myList.printAll();

    return 0;
}
