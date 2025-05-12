#include <iostream>
#include <string>
#include <vector>

/*
 * C++ Template for the Witcher Inventory and Event Tracking System.
 *
 * This file serves as a starting point for students.
 * You are expected to implement the command handling logic (e.g., execute_line)
 * and the underlying system for managing Geralt's inventory, bestiary, and alchemy.
 *
 * Currently, this template simulates responses using a pre-defined output vector.
 * Replace the simulation with your own logic once implemented.
 */

std::vector<std::string> output = {
    "Alchemy ingredients obtained\n",                     // Geralt loots 5 Rebis
    "Alchemy ingredients obtained\n",                     // Geralt loots 4 Vitriol, 1 Quebrith
    "New alchemy formula obtained: Black Blood\n",        // Learns Black Blood formula
    "Alchemy item created: Black Blood\n",                // Brews Black Blood
    "New bestiary entry added: Harpy\n",                  // Learns Igni is effective against Harpy
    "Geralt defeats Harpy\n",                             // Defeats Harpy
    "3 Rebis, 1 Vitriol\n",                               // Total ingredient?
    "1\n",                                                // Total potion Black Blood?
    "1\n",                                                // Total trophy Harpy?
    "Trade successful\n",                                 // Trades Harpy trophy
    "6 Rebis, 9 Vitriol\n",                               // Total ingredient? (after trade)
    "3 Vitriol, 2 Rebis, 1 Quebrith\n",                   // What is in Black Blood?
    "Igni\n",                                             // What is effective against Harpy?
    "No formula for Swallow\n",                           // Brews Swallow (unknown formula)
    "Not enough trophies\n",                              // Trades Wyvern trophy (not owned)
    "New alchemy formula obtained: Swallow\n",            // Learns Swallow formula
    "Not enough ingredients\n",                           // Brews Swallow (first attempt)
    "Alchemy ingredients obtained\n",                     // Loots more ingredients
    "Alchemy item created: Swallow\n",                    // Brews Swallow (second attempt)
    "1\n",                                                 // Total potion Swallow?
    "Exit"
};

// Placeholder for student's command processor
// int execute_line(const std::string& line) { return 0; }

int main() {
    std::string line;
    size_t index = 0;


    while (true) {
        std::cout << ">> ";
        std::getline(std::cin, line);

        if (std::cin.eof() || line == "Exit")
            break;

        std::cerr << "Received: " << line << std::endl;

        // Uncomment and implement when ready:
        /*
        int result = execute_line(line);
        if (result == -1) {
            std::cout << "INVALID\n";
        }
        */

        // Simulated response output
        if (index < output.size()) {
            std::cout << output[index++];
        } else {
            std::cout << "NO MORE RESPONSES\n";
        }
    }

    return 0;
}
