#include <iostream>
#include <string>
#include <map>
#include <stdexcept>
#include "utils.hpp"
#include "bcrypt/BCrypt.hpp"

int main() {
    std::map<std::string, std::string> users;
    bool isLoggedIn = false;
    int choice;

    while (true) {
        if (!isLoggedIn) {
            std::cout << "\n1. Sign up\n2. Login\n3. Exit\nChoice: ";
        } else {
            std::cout << "\n1. Logout\n2. Exit\nChoice: ";
        }

        if (!(std::cin >> choice)) break;
        std::cin.ignore();

        if (!isLoggedIn && choice == 1) {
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

            users[email] = BCrypt::generateHash(password);
            std::cout << "Sign up successful\n";

        } else if (!isLoggedIn && choice == 2) {
            std::string email, password;
            std::cout << "Enter email: ";
            std::getline(std::cin, email);
            std::cout << "Enter password: ";
            std::getline(std::cin, password);

            if (users.count(email) && BCrypt::validatePassword(password, users[email])) {
                isLoggedIn = true;
                std::cout << "Login successful\n";
            } else {
                std::cout << "Invalid credentials\n";
            }

        } else if (isLoggedIn && choice == 1) {
            isLoggedIn = false;
            std::cout << "Logged out.\n";
        } else if (choice == 3 || (isLoggedIn && choice == 2)) {
            break;
        }
    }
    return 0;
}
