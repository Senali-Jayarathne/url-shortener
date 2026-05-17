#include "shortener.h"
#include <iostream>
#include <vector>
#include <limits>

int main() {
    std::vector<UrlEntry> entries;
    loadUrls(entries);

    int choice;

    while (true) {
        std::cout << "\n=== URL Shortener ===\n";
        std::cout << "1. Shorten a URL\n";
        std::cout << "2. List all URLs\n";
        std::cout << "3. Lookup short code\n";
        std::cout << "4. Delete entry\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter a number.\n";
            continue;
        }

        if (choice == 1) {
            addUrl(entries);
        } else if (choice == 2) {
            listUrls(entries);
        } else if (choice == 3) {
            lookupCode(entries);
        } else if (choice == 4) {
            deleteUrl(entries);
        } else if (choice == 0) {
            saveUrls(entries);
            std::cout << "Saved. Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid option.\n";
        }
    }

    return 0;
}