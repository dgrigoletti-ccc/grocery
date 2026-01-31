#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cctype>
#include <vector>
#include <fstream>
#include <sstream>
// Grocery Menu Program
struct Item {
    std::string category;
    std::string name;
    double price{};
    int quantity{};
    double total() const { return price * quantity; }
};

std::string category_from_code(char c) {
    switch (c) {
        case 'M': return "Meat";
        case 'P': return "Produce";
        case 'C': return "Canned";
        case 'B': return "Bakery";
        case 'D': return "Dry";
        default:  return "Unknown";
    }
}

int main() {
    char choice;
    std::vector<Item> cart;

    std::cout << "Grocery Menu Program\n";

    while (true) {
        std::cout << "\nSelect a category (or F to finish):\n";
        std::cout << "  M - Meat\n  P - Produce\n  C - Canned\n  B - Bakery\n  D - Dry\n  F - Finish and show receipt\n";
        std::cout << "Choice: ";
        if (!(std::cin >> choice)) break;
        choice = static_cast<char>(std::toupper(choice));
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 'F') break;

        if (choice != 'M' && choice != 'P' && choice != 'C' && choice != 'B' && choice != 'D') {
            std::cout << "Invalid selection — please choose M, P, C, B, D, or F.\n";
            continue;
        }

        Item it;
        it.category = category_from_code(choice);

        std::cout << "Enter item name: ";
        std::getline(std::cin, it.name);
        if (it.name.empty()) {
            std::cout << "Empty name entered; using '(unnamed)'.\n";
            it.name = "(unnamed)";
        }

        while (true) {
            std::cout << "Enter price (e.g. 3.99): ";
            if (std::cin >> it.price && it.price >= 0.0) break;
            std::cout << "Invalid price. Please enter a non-negative number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        while (true) {
            std::cout << "Enter quantity (integer): ";
            if (std::cin >> it.quantity && it.quantity >= 0) break;
            std::cout << "Invalid quantity. Please enter a non-negative integer.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        cart.push_back(it);
        std::cout << "Added: " << it.name << " (" << it.category << ") x" << it.quantity << " @ $" << std::fixed << std::setprecision(2) << it.price << "\n";
    }

    if (cart.empty()) {
        std::cout << "No items added. Exiting.\n";
        return 0;
    }

    double grandTotal = 0.0;
    std::ostringstream receipt;
    receipt << "Receipt\n";
    receipt << "------------------------------\n";
    receipt << std::fixed << std::setprecision(2);

    for (const auto &it : cart) {
        double t = it.total();
        grandTotal += t;
        receipt << it.category << " - " << it.name << " x" << it.quantity << " @ $" << it.price << "  = $" << t << "\n";
    }
    receipt << "------------------------------\n";
    receipt << "Grand Total: $" << grandTotal << "\n";

    std::cout << "\n" << receipt.str();

    char saveChoice;
    while (true) {
        std::cout << "Save receipt to a file? (Y/N): ";
        if (!(std::cin >> saveChoice)) break;
        saveChoice = static_cast<char>(std::toupper(saveChoice));
        if (saveChoice == 'Y') {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::string filename;
            std::cout << "Enter filename (without extension, .txt will be added): ";
            std::getline(std::cin, filename);
            if (filename.empty()) {
                std::cout << "Empty filename entered; using 'receipt'.\n";
                filename = "receipt";
            }
            filename += ".txt";
            std::ofstream out(filename);
            if (out) {
                out << receipt.str();
                out.close();
                std::cout << "Saved to " << filename << "\n";
            } else {
                std::cout << "Failed to write " << filename << "\n";
            }
            break;
        } else if (saveChoice == 'N') {
            break;
        } else {
            std::cout << "Please answer Y or N.\n";
        }
    }

    std::cout << "Thank you — goodbye!\n";
    return 0;
}