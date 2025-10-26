#include <iostream>
#include <string>
#include <limits>

// Check if a character is numeric
bool isNumeric(char c) {
    return c >= '0' && c <= '9';
}

// Check if entire string contains only digits
bool isAllDigits(const std::string& str) {
    for (char c : str) {
        if (!isNumeric(c)) {
            return false;
        }
    }
    return true;
}

// Validate card number using Luhn algorithm
bool validateLuhn(const std::string& cardNumber) {
    int sum = 0;
    bool isSecondDigit = false;
    
    // Iterate from right to left
    for (int i = cardNumber.length() - 1; i >= 0; i--) {
        int digit = cardNumber[i] - '0';
        
        // Double every second digit
        if (isSecondDigit) {
            digit *= 2;
            // If greater than 9, subtract 9
            if (digit > 9) {
                digit -= 9;
            }
        }
        
        sum += digit;
        isSecondDigit = !isSecondDigit;
    }
    
    // Valid if sum is divisible by 10
    return (sum % 10 == 0);
}

// Check if card number length is valid
bool isValidLength(const std::string& cardNumber) {
    int length = cardNumber.length();
    return (length >= 13 && length <= 19);
}

// Validate card number (all checks)
bool validateCard(const std::string& cardNumber) {
    // Empty check
    if (cardNumber.empty()) {
        return false;
    }
    
    // Digits only check
    if (!isAllDigits(cardNumber)) {
        return false;
    }
    
    // Length check
    if (!isValidLength(cardNumber)) {
        return false;
    }
    
    // Luhn algorithm check
    return validateLuhn(cardNumber);
}

// Print header
void printHeader() {
    std::cout << "\n╔════════════════════════════════════╗\n";
    std::cout << "║   CREDIT CARD VALIDATOR            ║\n";
    std::cout << "║   (Luhn Algorithm)                 ║\n";
    std::cout << "╚════════════════════════════════════╝\n\n";
}

// Print validation result
void printResult(const std::string& cardNumber, bool isValid) {
    std::cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    std::cout << "Card Number: " << cardNumber << "\n";
    std::cout << "Length: " << cardNumber.length() << " digits\n";
    
    if (isValid) {
        std::cout << "Status: ✅ VALID\n";
    } else {
        std::cout << "Status: ❌ INVALID\n";
    }
    
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n";
}

// Get card number from user
std::string getCardNumber() {
    std::string cardNumber;
    std::cout << "Enter credit card number (no spaces): ";
    std::cin >> cardNumber;
    return cardNumber;
}

// Ask if user wants to continue
bool askToContinue() {
    char choice;
    std::cout << "Do you want to check another card? (y/n): ";
    std::cin >> choice;
    std::cout << "\n";
    return (choice == 'y' || choice == 'Y');
}

// Clear input errors
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    printHeader();
    
    do {
        std::string cardNumber = getCardNumber();
        bool isValid = validateCard(cardNumber);
        printResult(cardNumber, isValid);
        
    } while (askToContinue());
    
    std::cout << "👋 Goodbye!\n\n";
    
    return 0;
}