#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

// Function declarations
void displayMenu();
void registerUser();
bool loginUser();
bool isValidInput(const std::string& str);
bool userExists(const std::string& username);

int main() {
    int choice;

    while (true) {
        displayMenu();
        std::cin >> choice;

        // Clear input buffer to handle spaces or unexpected characters later
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                if (loginUser()) {
                    std::cout << "\n>>> Access Granted! Proceeding to Dashboard... <<<\n";
                    // You can call your application's landing features here
                }
                break;
            case 3:
                std::cout << "\nThank you for using the system. Goodbye!\n";
                return 0;
            default:
                std::cout << "\nError: Invalid choice. Please select 1, 2, or 3.\n";
        }
    }
    return 0;
}

// Simple console interface helper
void displayMenu() {
    std::cout << "\n===============================\n";
    std::cout << "  USER AUTHENTICATION SYSTEM   \n";
    std::cout << "===============================\n";
    std::cout << "1. Register New Account\n";
    std::cout << "2. Account Login\n";
    std::cout << "3. Exit Program\n";
    std::cout << "Select an option (1-3): ";
}

// Validates that inputs do not contain whitespace or stay empty
bool isValidInput(const std::string& str) {
    if (str.empty()) return false;
    for (char const &c : str) {
        if (std::isspace(c)) return false;
    }
    return true;
}

// Checks if a individual user file already exists
bool userExists(const std::string& username) {
    std::ifstream file(username + ".txt");
    return file.good(); // Returns true if the file can be opened (user exists)
}

// Core Task 1: Registration Function
void registerUser() {
    std::string username, password;

    std::cout << "\n--- CREATE NEW ACCOUNT ---\n";
    std::cout << "Enter a unique username (no spaces): ";
    std::cin >> username;
    std::cout << "Enter a strong password (no spaces): ";
    std::cin >> password;

    // Validate inputs
    if (!isValidInput(username) || !isValidInput(password)) {
        std::cout << "\nRegistration Error: Inputs cannot be empty or contain whitespace.\n";
        return;
    }

    // Check for duplicate username constraints
    if (userExists(username)) {
        std::cout << "\nRegistration Error: The username '" << username << "' is already taken.\n";
        return;
    }

    // Securely open and save to an individual record file
    std::ofstream file(username + ".txt");
    if (!file) {
        std::cout << "\nSystem Error: Could not generate user database storage.\n";
        return;
    }

    // Write credentials to file
    file << username << "\n" << password;
    file.close();

    std::cout << "\nSuccess: Registration completed successfully for '" << username << "'!\n";
}

// Core Task 2: Login Function
bool loginUser() {
    std::string username, password;
    std::string storedUser, storedPass;

    std::cout << "\n--- ACCOUNT LOGIN ---\n";
    std::cout << "Enter Username: ";
    std::cin >> username;
    std::cout << "Enter Password: ";
    std::cin >> password;

    // Verify identity from the dedicated text file
    std::ifstream file(username + ".txt");
    if (!file) {
        std::cout << "\nLogin Error: Invalid username or user profile does not exist.\n";
        return false;
    }

    // Read stored credentials from the file
    std::getline(file, storedUser);
    std::getline(file, storedPass);
    file.close();

    // Cross-verify structural credentials match
    if (username == storedUser && password == storedPass) {
        std::cout << "\nSuccess: Login successful! Welcome back, " << username << ".\n";
        return true;
    } else {
        std::cout << "\nLogin Error: Incorrect password string. Please try again.\n";
        return false;
    }
}
