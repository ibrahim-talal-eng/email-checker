#include <iostream>
#include <string>
#include <stdexcept>
#include <map>
#include "utils.hpp"


int main() {
    std::map<std::string, std::string> users;
    bool isLoggedIn = false;
    int choice;

    while (true) {
        std::cout << "\nMENU\n";
        if (!isLoggedIn) {
            std::cout << "1. Sign up\n2. Login\n";
        } else {
            std::cout << "3. Logout\n";
        }
        std::cout << "4. Exit\nChoice: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1 && !isLoggedIn) {
            std::string email, password;
            while (true) {
                std::cout << "Enter email: ";
                std::getline(std::cin, email);
                try {
                    check_email(email);
                    break;
                } catch (const std::invalid_argument& e) {
                    std::cout << e.what() << " Try again.\n";
                }
            }
            std::cout << "Enter password: ";
            std::getline(std::cin, password);
            users[email] = password;
            std::cout << "Sign up successful!\n";

        } else if (choice == 2 && !isLoggedIn) {
            std::string email, password;
            std::cout << "Enter email: ";
            std::getline(std::cin, email);
            std::cout << "Enter password: ";
            std::getline(std::cin, password);

            if (users.count(email) && users[email] == password) {
                isLoggedIn = true;
                std::cout << "Login successful!\n";
            } else {
                std::cout << "Invalid credentials.\n";
            }

        } else if (choice == 3 && isLoggedIn) {
            isLoggedIn = false;
            std::cout << "Logged out.\n";

        } else if (choice == 4) {
            break;
        }
    }
    return 0;
}
