#include <iostream>
#include <string>
#include <stdexcept>
#include "utils.hpp"

int main() {
  std::string email;
  bool isValid = false;

  while (!isValid) {
    std::cout << "Enter your email address: ";
    std::getline(std::cin, email);

    try {
      check_email(email);
      isValid = true;
      std::cout << "Email is valid" << std::endl;
    } catch (const std::invalid_argument& e) {
      std::cout << e.what() << "\nPlease try again" << std::endl;
    }
  }

  return 0;
}
