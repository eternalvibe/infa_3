// main.cpp
#include <iostream>

void run_all_tests();
void run_interactive();

int main() {
    std::cout << "Select mode:\n";
    std::cout << "1. Run all tests\n";
    std::cout << "2. Interactive mode\n";
    std::cout << "Choice: ";
    int choice;
    std::cin >> choice;

    if (choice == 1) {
        run_all_tests();
    }
    else if (choice == 2) {
        run_interactive();
    }
    else {
        std::cout << "Invalid choice.\n";
    }
    return 0;
}